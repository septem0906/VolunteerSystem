#define _CRT_SECURE_NO_WARNINGS
#include"tracking_service.h"
lpTrackingNode trackingList = NULL;

int startService(const char* pName,const char* pPwd,Start* pInfo)
{
	Account* pAccount = NULL;
	int nIndex = 0;
	Tracking tracking;

	pAccount= checkAccount(pName,pPwd, &nIndex);

	if(pAccount == NULL) {
		return FALSE;
	}

	if(pAccount->nStatus != 0) {
		return UNUSE;
	}

	pAccount->nStatus = 1;
	pAccount->tLast = time(NULL);
	pAccount->nUseCount ++;

	if (FALSE == updateAccount(pAccount, ACCOUNTPATH, nIndex)) 
	{ 
		return FALSE; 
	}

	strcpy(tracking.aAccountName, pName); 
	tracking.tStart = time(NULL);
	tracking.tEnd = time(NULL); 
	tracking.fAmount = 0; 
	tracking.nStatus = 0;
	tracking.nDel = 0;

	if (FALSE == saveTracking(&tracking, TRACKINGPATH)) 
	{ 
		return FALSE; 
	}

	strcpy(pInfo->aAccountName, pName); 
	pInfo->tLogon = time(NULL); 
	pInfo->fBalance = pAccount->fBalance;

	return TRUE;
}

//pinfo结束服务信息
int endService(const char* pName, const char* pPwd, End* pInfo)
{
	Account* pAccount = NULL;
	Tracking* pTracking = NULL;
	int nIndex = 0;
	int nPosition = 0;
	double dbPoints = 0.0;
	float fBalance = 0.0;
	double dbDuration = 0.0;

	pAccount = checkAccount(pName, pPwd, &nIndex);
	if (pAccount == NULL) {
		printf("endService: checkAccount failed\n");
		return FALSE;
	}
	if (pAccount->nStatus != 1) {
		printf("endService: account status not in service (status=%d)\n", pAccount->nStatus);
		return UNUSE;
	}
	pTracking = queryTracking(pName, &nPosition);
	if (pTracking == NULL) {
		printf("endService: queryTracking failed\n");
		return FALSE;
	}
	if (pAccount == NULL)
	{
		return FALSE;
	}

	if (pAccount->nStatus != 1)
	{
		return UNUSE;
	}

	pTracking = queryTracking(pName, &nPosition);

	if (pTracking == NULL)
	{
		return FALSE;
	}

	dbPoints = calculatePoints(pTracking->tStart, pAccount->tStart);

	fBalance = pAccount->fBalance + (float)dbPoints;

	dbDuration = (double)(time(NULL) - pTracking->tStart) / 3600.0;

	pAccount->fBalance = fBalance;
	pAccount->fTotalPoints += (float)dbPoints;
	pAccount->fTotalDuration += (float)dbDuration;
	pAccount->nStatus = 0;
	pAccount->tLast = time(NULL);

	if (FALSE == updateAccount(pAccount, ACCOUNTPATH, nIndex))
	{
		return FALSE;
	}

	pTracking->fAmount = (float)dbPoints;
	pTracking->nStatus = 1;
	pTracking->tEnd = time(NULL);

	if (FALSE == updateTrackingInfo(pTracking, nPosition))
	{
		return FALSE;
	}

	strcpy(pInfo->aAccountName, pName);
	pInfo->fAmount = (float)dbPoints;
	pInfo->fBalance = fBalance;
	pInfo->tStart = pTracking->tStart;
	pInfo->tEnd = time(NULL);

	return TRUE;
}

/*********************************************************************
[函数功能]：在服务追踪记录链表中，查询对应志愿者账号的记录，并获取该记录在链表中的索引号
[函数参数]：pName: 要查询的服务追踪记录的志愿者账号号
			pIndex: 查询到的服务追踪记录在链表中的索引号
[返回值]：Tracking*: 查询到的服务追踪记录指针
**********************************************************************/
Tracking* queryTracking(const char* pName, int* pIndex)
{
	lpTrackingNode node = NULL;
	int nIndex = 0;

	if (FALSE == loadTracking())
	{
		return NULL;
	}

	node = trackingList->next;
	while (node != NULL)
	{
		if (strcmp(node->data.aAccountName, pName) == 0 && node->data.nStatus == 0)
		{
			return &node->data;
		}

		node = node->next;
		nIndex++;
		*pIndex = nIndex;
	}

	return NULL;
}

/**********************************************************************
[函数名]: loadTracking
[函数功能]: 从服务追踪记录文件中，获取服务追踪记录保存到链表中
[函数参数]: void
[返回值]: int: 获取信息成功，获取信息失败
**********************************************************************/
int loadTracking()
{
	int nCount = 0;
	Tracking* pTracking = NULL;
	lpTrackingNode node = NULL;
	int i = 0;
	lpTrackingNode cur = NULL;

	if (trackingList != NULL)
	{
		releaseTrackingList();
	}

	initTrackingList();
	nCount = getTrackingCount(TRACKINGPATH);

	pTracking = (Tracking*)malloc(sizeof(Tracking) * nCount);
	if (pTracking != NULL)
	{
		if (FALSE == readTracking(pTracking, TRACKINGPATH))
		{
			free(pTracking);
			return FALSE;
		}

		for (i = 0, node = trackingList; i < nCount; i++)
		{
			cur = (lpTrackingNode)malloc(sizeof(TrackingNode));
			if (cur == NULL)
			{
				free(pTracking);
				return FALSE;
			}

			memset(cur, 0, sizeof(TrackingNode));

			cur->data = pTracking[i];
			cur->next = NULL;

			node->next = cur;
			node = cur;
		}
		free(pTracking);
		return TRUE;
	}
	return FALSE;
}

/**********************************************************************
[函数名]: initTrackingList
[函数功能]: 初始化服务追踪记录链表头文件，为头结点分配内存
[函数参数]: void
[返回值]: void
**********************************************************************/
void initTrackingList()
{
	lpTrackingNode head = NULL;
	if (trackingList == NULL)
	{
		head = (lpTrackingNode)malloc(sizeof(TrackingNode));

		head->next = NULL;
		trackingList = head;
	}
}

/**********************************************************************
[函数名]: releaseTrackingList
[函数功能]: 释放服务追踪记录链表
[函数参数]: void
[返回值]: void
**********************************************************************/
void releaseTrackingList()
{
	lpTrackingNode cur = trackingList;
	lpTrackingNode next = NULL;
	while (cur != NULL)
	{
		next = cur->next;
		free(cur);
		cur = next;
	}
	trackingList = NULL;
}

/**********************************************************************
[函数名]: calculatePoints
[函数功能]: 根据服务时间，计算获得的积分
[函数参数]: tStart:开始服务时间
			tReg: 注册时间
[返回值]: double:获得的积分
**********************************************************************/
double calculatePoints(time_t tStart, time_t tReg)
{
	double dbPoints = 0;
	int nCount = 0;
	int nSec = 0;
	int nMinutes = 0;
	time_t tEnd = time(NULL);
	double fRate = 1.0;

	nSec = (int)(tEnd - tStart);
	nMinutes = nSec / 60;

	if (nMinutes % UNIT == 0)
	{
		nCount = nMinutes / UNIT;
	}
	else
	{
		nCount = nMinutes / UNIT + 1;
	}

	if (tEnd - tReg < NEWCOMER_DAYS * 24 * 3600)
	{
		fRate *= NEWCOMER_RATE;
	}

	struct tm* pTime = localtime(&tEnd);
	if (pTime->tm_wday == 0 || pTime->tm_wday == 6)
	{
		fRate *= WEEKEND_RATE;
	}

	dbPoints = nCount * POINT_RATE * fRate;

	return dbPoints;
}

/**************************************************************
[函数名]：updateTrackingInfo
[函数功能]：更新服务追踪记录信息
[函数参数]：pTracking: 需要更新的服务追踪记录结构体指针
nIndex: 需要更新的记录索引
[返回值]：int: TRUE表示成功，FALSE表示失败
***************************************************************/
int updateTrackingInfo(const Tracking* pTracking, int nIndex) 
{ 
	return updateTracking(pTracking, TRACKINGPATH, nIndex); 
}


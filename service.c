#define _CRT_SECURE_NO_WARNINGS
#include"service.h"
#include"points_service.h"
#include"points_file.h"
#include"account_service.h"
#include"account_file.h"
#include"tracking_service.h"
#include"model.h"
/*以下原放于menu.c*/

//queryAccountInfo
// [功能]  查询账号信息
// [参数]  pName:需要查询的账号号
//		   pIndex:查询到的账号信息数量的指针
// [返回值] Account* : 查询到的账号信息指针 
Account* queryAccountInfo(const char* pName, int* pIndex)
{
    Account* pAccount = NULL;
    pAccount = queryAccounts(pName, pIndex);
    return pAccount;
}

/***addAccountInfo
[功能]  添加账号信息
[参数]  account:添加的账号信息结构体
[返回值] int型，TRUE表示添加成功，FALSE表示添加失败
***/
int addAccountInfo(Account account)
{
    if (addAccount(account) == TRUE)
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

int startServiceInfo(const char* pName, const char* pPwd, Start* pInfo) {
    int start = FALSE;
    start = startService(pName, pPwd, pInfo);
    return start;
}

int endServiceInfo(const char* pName, const char* pPwd, Start* pInfo) { 
    int end = FALSE;
    end = endService(pName, pPwd, pInfo); 
    return end;  
}

int doAddPointInfo(const char* pName, const char* pPwd, PointChangeRecord* pPointInfo) {
    int ap = FALSE;
    ap = doAddPoint(pName, pPwd, pPointInfo);
    return ap;
}

int doAddPoint(const char* pName, const char* pPwd, PointChangeRecord* pPointInfo) {
	Account* pAccount = NULL;
	int nIndex = 0;
    PointChange sPoint;
	pAccount = checkAccount(pName,pPwd ,&nIndex);

    if (pAccount == NULL) {
        return FALSE;
    }
    pAccount->fBalance += pPointInfo->fChange;
    pAccount->fTotalPoints += pPointInfo->fChange;

    if (FALSE == updateAccount(pAccount, ACCOUNTPATH, nIndex))
    {
        return FALSE;
    }

    strcpy(sPoint.aAccountName, pName);
    sPoint.fChange = pPointInfo->fChange;
    sPoint.tTime = time(NULL);
    sPoint.nStatus = 0;
    sPoint.nDel = 0;

    if (FALSE == savePoint(&sPoint, MONEYPATH))
    {
        return FALSE;
    }

    pPointInfo->fBalance = pAccount->fBalance;
    strcpy(pPointInfo->aAccountName, pName);

    return TRUE;
}

int doRefundPointInfo(const char* pName, const char* pPwd, PointChangeRecord* pPointInfo)
{
    int rp = FALSE;
    rp = doRefundPoint(pName, pPwd, pPointInfo);
    return rp;
}

/*************************************************
[函数名] annulAccount
[功能]  注销账号
[参数]  pAccount:账号信息结构体指针
[返回值] int
*************************************************/
int annulAccount(Account* pAccount)
{
    Account* pCurAccount = NULL;
    int nIndex = -1;

    if (pAccount == NULL)
    {
        return FALSE;
    }

    pCurAccount = checkAccount(pAccount->aName, pAccount->aPwd, &nIndex);

    if (pCurAccount == NULL)
    {
        return FALSE;
    }

    if (pCurAccount->nStatus != 0)
    {
        return FALSE;
    }

    pAccount->fBalance = pCurAccount->fBalance;

    pCurAccount->nStatus = 2;
    pCurAccount->nDel = 1;
    pCurAccount->fBalance = 0;
    pCurAccount->tLast = time(NULL);

    if (FALSE == updateAccount(pCurAccount, ACCOUNTPATH, nIndex))
    {
        return FALSE;
    }

    return TRUE;
}
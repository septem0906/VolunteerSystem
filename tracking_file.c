#define _CRT_SECURE_NO_WARNINGS
#include"tracking_file.h"
#include "tool.h"

/*
saveTracking 保存服务追踪记录到文件
pTracking: 需要保存的服务追踪记录结构体指针
pPath: 服务追踪记录文件路径
*/
int saveTracking(const Tracking* pTracking, const char* pPath) {
	FILE* fp = NULL;
	if (FALSE == ensureDataDir())
	{
		return FALSE;
	}

	if ((fp = fopen(pPath, "ab")) == NULL) { 
		if ((fp = fopen(pPath, "wb")) == NULL) 
		{ 
			return FALSE; 
		} 
	}
	fwrite(pTracking, sizeof(Tracking), 1, fp);
	fclose(fp);
	return TRUE;
}


/**********************************************************************
[函数名] updateTracking
[功能]  更新 服务追踪记录文件中的 指定 记录
[参数]  pTracking: 需要更新的服务追踪  记录结构体指针
        pPath: 服务追踪记录文件路径
        nIndex: 需要更新的记录索引
[返回值] int型，TRUE表示成功，FALSE表示失败
**********************************************************************/
int updateTracking(const Tracking* pTracking, const char* pPath, int nIndex)
{
    FILE* fp = NULL;
    int nCount = getTrackingCount(pPath);
    Tracking* pAllTracking = NULL;
    int i = 0;

	if (nCount == 0 || nIndex >= nCount)//文件中没有记录或者索引超范围，返回失败
    {
        return FALSE;
    }

	//pAllTracking保存文件中所有的服务追踪记录
    pAllTracking = (Tracking*)malloc(sizeof(Tracking) * nCount);
	if (pAllTracking == NULL)//内存申请失败
    {
        return FALSE;
    }

    if (readTracking(pAllTracking, pPath) == FALSE)//把文件记录读入数组
    {
        free(pAllTracking);
        return FALSE;
    }

    pAllTracking[nIndex] = *pTracking;

    if ((fp = fopen(pPath, "wb")) == NULL)
    {
        free(pAllTracking);
        return FALSE;
    }
    for (i = 0; i < nCount; i++)
    {
        if (fwrite(&pAllTracking[i], sizeof(Tracking), 1, fp) != 1)
        {
            fclose(fp);
            free(pAllTracking);
            return FALSE;
        }
    }

    fclose(fp);
    free(pAllTracking);
    return TRUE;
}


/**********************************************************************
[函数名] getTrackingCount
[功能]  获取服务追踪记录数量-----统计记录数量
[参数]  pPath: 服务追踪记录文件路径
[返回值] int型，服务追踪记录数量
**********************************************************************/
int getTrackingCount(const char* pPath)
{
    FILE* fp = NULL;
    int nCount = 0;
    Tracking tracking;

    if ((fp = fopen(pPath, "rb")) == NULL)
    {
        return 0;
    }

    while (fread(&tracking, sizeof(Tracking), 1, fp) == 1)
    {
        nCount++;
    }

    fclose(fp);
    return nCount;
}


/**********************************************************************
[函数名] readTracking
[功能]  从文件中读取服务追踪记录
[参数]  pTracking: 保存服务追踪记录的结构体指针
        pPath: 服务追踪记录文件路径
[返回值] int型，TRUE表示成功，FALSE表示失败
**********************************************************************/
int readTracking(Tracking* pTracking, const char* pPath)
{
    FILE* fp = NULL;
    int i = 0;
    int nCount = getTrackingCount(pPath);

    if (nCount == 0)
    {
        return FALSE;
    }

    if ((fp = fopen(pPath, "rb")) == NULL)
    {
        return FALSE;
    }

    for (i = 0; i < nCount; i++)
    {
        if (fread(&pTracking[i], sizeof(Tracking), 1, fp) != 1)
        {
            fclose(fp);
            return FALSE;
        }
    }

    fclose(fp);
    return TRUE;
}
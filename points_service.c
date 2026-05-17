#define _CRT_SECURE_NO_WARNINGS
#include"points_service.h"
#include"points_file.h"
#include"account_service.h"
#include"account_file.h"
#include"account_file.h"
/****************************************
[函数名] doRefundPoint
[功能] 进行积分使用操作
[参数] pName:志愿者账号号
       pPwd: 密码
       pPointInfo: 积分使用信息
[返回值] int:使用的结果
****************************************/
int doRefundPoint(const char* pName, const char* pPwd, PointChangeRecord* pPointInfo)
{
    Account* pAccount = NULL;
    int nIndex = 0;
    PointChange sPoint;
    float fBalance = 0;

    pAccount = checkAccount(pName, pPwd, &nIndex);

    if (pAccount == NULL)
    {
        return FALSE;
    }
    if (pAccount->nStatus != 0)
    {
        return UNUSE;
    }

    fBalance = pAccount->fBalance;
    if (fBalance < 0)
    {
        return ENOUGHMONEY;
    }

    pAccount->fBalance = 0;
    pAccount->fTotalPoints -= fBalance;

    if (FALSE == updateAccount(pAccount, ACCOUNTPATH, nIndex))
    {
        return FALSE;
    }

    strcpy(sPoint.aAccountName, pName);
    sPoint.fChange = fBalance;
    sPoint.tTime = time(NULL);
    sPoint.nStatus = 1;
    sPoint.nDel = 0;

    if (FALSE == savePoint(&sPoint, MONEYPATH))
    {
        return FALSE;
    }

    pPointInfo->fChange = fBalance;
    pPointInfo->fBalance = pAccount->fBalance;
    strcpy(pPointInfo->aAccountName, pName);

    return TRUE;
}
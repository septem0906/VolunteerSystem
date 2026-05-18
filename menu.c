#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<string.h>
#include <time.h>
#include <stdlib.h>
#include"menu.h"
#include"model.h"
#include "tool.h"
#include"account_service.h"
#include"account_file.h"
#include"points_file.h"
#include"global.h"

/***************************************************
[函数名] getSize
[功能]  获取字符串长度
****************************************************/
int getSize(const char* pInput)
{
    int nSize = 0;

    while (*(pInput + nSize) != '\0')
    {
        nSize++;
    }

    return nSize;
}


/***
菜单打印
***/
void outputmenu() {
    printf("---留守儿童关爱志愿服务积分系统---\n");
    printf("1.注册志愿者\n");
    printf("2.查询志愿者\n");
    printf("3.开始服务\n");
    printf("4.结束服务\n");
    printf("5.积分获取（管理员模式）\n");
    printf("6.积分捐赠\n");
    printf("7.注销志愿者\n");
    printf("8.修改昵称/密码\n");
	printf("9.服务记录历史查询\n");
    printf("10.清屏\n");
	printf("11.查看志愿时长排行榜\n");
    printf("12.管理者功能-显示全体状态\n");
    printf("0.退出系统\n");
    printf("~~~~~请选择编号~~~~~\n");
}



/**************************************************
志愿者注册
**************************************************/
void add() {
    char aName[20] = { 0 };
    char aPwd[20] = { 0 };
    Account account;
    struct tm* endTime;
    struct tm* startTime;
    Account* pAccount = NULL; 
    int nIndex = 0;
    
    printf("————————注册志愿者账号————————\n");
    while (1) 
    {
    printf("请输入账号名（1~18位）：\n");
    scanf("%19s", aName);
   
    if (isExistAccount(aName) == TRUE)
    {
        printf("账号名称已存在！换一个名字吧(ᐢᴖ ·̫ ᴖᐢ)\n\n");
        continue;
    }
    if (strcmp(aName, "admin") == 0)
    {
        printf("admin 为系统保留账号名，请更换账号名。\n");
        continue;
    }

    if (getSize(aName) > 18) {
        printf("输入账号长度不符要求\n");
        while (getchar() != '\n');
        printf("\n");
        continue;
    }
 
        strcpy(account.aName, aName);
        break;
     }

    while(1)
    {
        flag1:
        printf("请输入密码(1~18位）：\n");
        scanf("%19s", aPwd);

        if (getSize(aPwd) > 18) {
            printf("输入密码长度不符要求\n");
            while (getchar() != '\n');
            continue;
        }
        strcpy(account.aPwd, aPwd);

        printf("请再次输入密码(1~18位）：\n");
        char TempaPwd[20];
        scanf("%19s", TempaPwd);

        if ((strcmp(aPwd, TempaPwd)) != 0) {
            printf("两次输入的密码不同！\n");
            while (getchar() != '\n');
            printf("\n");
            goto flag1;
        }

        break;
    }


        pAccount = queryAccountInfo(aName, &nIndex);
        if(pAccount != NULL)
        {
            printf("账号已存在，请重新输入！\n");
            free(pAccount);
            pAccount = NULL;
            return;
		}
       
        

    account.fBalance = 0;
    account.fTotalPoints = 0;
    account.fTotalDuration = 0;
    account.nDel = 0;
    account.nStatus = 0;
    account.nUseCount = 0;
    account.tStart = account.tEnd = account.tLast = time(NULL);

    startTime = localtime(&account.tStart);
    endTime = localtime(&account.tEnd);
    endTime->tm_year = startTime->tm_year + 1;
    account.tEnd = mktime(endTime);

    if (TRUE == addAccountInfo(account))
    {
        printf("注册志愿者成功！\n");
    }
    else
    {
        printf("注册志愿者失败！\n");
    }
}


/*************************************************
[函数名] query
[功能]  查询志愿者
*************************************************/
void query()
{
    char aName[20] = { 0 };

    printf("-----------按账号查询志愿者-----------\n");
    printf("请输入要查询的志愿者账号：");
    scanf("%19s", aName);

    queryByName(aName);
}

void queryByName(const char* pName)
{
    Account* pAccount = NULL;
    char aLastTime[TIMELENGTH] = { 0 };
    int nIndex = 0;

    if (pName == NULL || pName[0] == '\0')
    {
        printf("账号不能为空！\n");
        return;
    }

    pAccount = queryAccountInfo(pName, &nIndex);
    if (pAccount == NULL || nIndex <= 0)
    {
        printf("未找到该志愿者！\n");
        return;
    }

    printf("账号\t\t状态\t积分\t累计积分\t累计时长\t上次使用时间\n");
    for (int i = 0; i < nIndex; i++) {
        timeToString(pAccount[i].tLast, aLastTime);
        printf("%s\t\t%d\t%0.1f\t%0.1f\t\t%0.1f\t\t%s\n",
            pAccount[i].aName, pAccount[i].nStatus, pAccount[i].fBalance, pAccount[i].fTotalPoints, pAccount[i].fTotalDuration, aLastTime);
        if (pAccount[i].nStatus == 2) {
            printf("!该账号已被注销！\n");
        }
        if (pAccount[i].nStatus == 3) {
            printf("!该账号已失效！\n");
        }
    }
    free(pAccount);
}

//开始服务
void start() {
    char aName[20] = { 0 };
    char aPwd[20] = { 0 };
    int nResult = 0;
    Start* pInfo = NULL;
    char aTime[TIMELENGTH] = { 0 };

    printf("-----------开始服务-----------\n");
    printf("请输入账号：");
    scanf("%19s", aName);
    printf("请输入密码：");
    scanf("%19s", aPwd);

    pInfo = (Start*)malloc(sizeof(Start));
    nResult = startServiceInfo(aName, aPwd, pInfo);
    switch (nResult)
    {
    case 0:
        printf("服务开始失败！\n");
        break;
        /*************************************************/
    case 1:
        printf("账号\t积分\t开始时间\n");
        timeToString(pInfo->tLogon, aTime);
        printf("%s\t%0.1f\t%s\n", pInfo->aAccountName, pInfo->fBalance, aTime);
        break;
    case 2:
        printf("账号已在服务中或账号已注销！\n");
        break;
    case 3:
        printf("账号积分不足！\n");
        break;

    default:
        break;
    }
   
	free(pInfo);
}

//结束服务
void end() {
    char aName[20] = { 0 };
    char aPwd[20] = { 0 }; 
    int nResult = -1;
    End* pInfo = NULL; 
    char aStartTime[TIMELENGTH] = { 0 }; 
    char aEndTime[TIMELENGTH] = { 0 };

    pInfo = (End*)malloc(sizeof(End));

	printf("-----------结束服务-----------\n");
    printf("请输入账号：");
    scanf("%19s", aName);
    printf("请输入密码：");
    scanf("%19s", aPwd);
    nResult = endService(aName, aPwd, pInfo);
    switch (nResult)
    {
    case 0:
        printf("服务结束失败！\n");
        break;
    case 1:
        printf("账号\t本次积分\t当前积分\t开始时间\t\t结束时间\n");
        timeToString(pInfo->tStart, aStartTime);
        timeToString(pInfo->tEnd, aEndTime);
        printf("%s\t%0.1f\t\t%0.1f\t\t%s\t%s\n", pInfo->aAccountName, pInfo->fAmount, pInfo->fBalance,aStartTime, aEndTime);
        break;
    case 2:
        printf("账号未在服务中\n");
        break;
    case 3:
			printf("账号积分不足\n");
            break;
    default:
        break;
	}
	free(pInfo);
}

//积分获取
//积分获取（管理员模式）
void addPoint() {
    char aName[20] = { 0 };
    char adminPwd[20] = { 0 };
    float fAmount = 0;
    FILE* fp = NULL;
    Account* pAccounts = NULL;
    int nCount = 0;
    int nIndex = -1;
    int i = 0;

    printf("-----------积分获取（管理员模式）-----------\n");
    printf("请输入要增加积分的志愿者账号：");
    scanf("%19s", aName);
    printf("请输入管理员密码：");
    scanf("%19s", adminPwd);

    // 1. 管理员密码验证
    if (strcmp(adminPwd, "admin123") != 0) {
        printf("管理员密码错误，操作失败！\n");
        return;
    }

    printf("请输入要更变的积分数量：");
    scanf("%f", &fAmount);
    

    // 2. 读取所有账户
    nCount = getAccountCount(ACCOUNTPATH);
    if (nCount == 0) {
        printf("暂无账户数据！\n");
        return;
    }

    pAccounts = (Account*)malloc(sizeof(Account) * nCount);
    if (pAccounts == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    fp = fopen(ACCOUNTPATH, "rb");
    if (fp == NULL) {
        printf("无法打开账户文件！\n");
        free(pAccounts);
        return;
    }
    fread(pAccounts, sizeof(Account), nCount, fp);
    fclose(fp);

    // 3. 查找目标账号
    for (i = 0; i < nCount; i++) {
        if (strcmp(pAccounts[i].aName, aName) == 0 && pAccounts[i].nDel == 0) {
            nIndex = i;
            break;
        }
    }

    if (nIndex == -1) {
        printf("未找到有效账号：%s\n", aName);
        free(pAccounts);
        return;
    }

    // 4. 修改积分
    pAccounts[nIndex].fBalance += fAmount;
    pAccounts[nIndex].fTotalPoints += fAmount;
    pAccounts[nIndex].tLast = time(NULL);

    // 5. 写回文件（覆盖原文件）
    fp = fopen(ACCOUNTPATH, "wb");
    if (fp == NULL) {
        printf("无法写入账户文件！\n");
        free(pAccounts);
        return;
    }
    fwrite(pAccounts, sizeof(Account), nCount, fp);
    fclose(fp);
    float newBalance = pAccounts[nIndex].fBalance;
    // 6. 记录积分变动（可选）
    PointChange pointLog;
    strcpy(pointLog.aAccountName, aName);
    pointLog.fChange = fAmount;
    pointLog.tTime = time(NULL);
    pointLog.nStatus = 0;   // 0-管理员增加
    pointLog.nDel = 0;
    savePoint(&pointLog, MONEYPATH);   
    printf("操作成功！\n");
    printf("账号\t增加积分\t当前积分\n");
    printf("%s\t%0.1f\t\t%0.1f\n", aName, fAmount, newBalance);
}

//积分使用
void usePoint() {
        char aName[20] = { 0 };
        char aPwd[20] = { 0 };
        int nResult = -1;
        PointChangeRecord sPointInfo;

        printf("----------积分使用----------\n");
        printf("请输入志愿者账号(长度为1~18):");
        scanf("%19s", aName);

        printf("请输入密码(长度为1~18):");
        scanf("%19s", aPwd);

        nResult = doRefundPointInfo(aName, aPwd, &sPointInfo);

        printf("----------使用信息如下----------\n");
        switch (nResult)
        {
        case 0:
        {
            printf("使用失败！\n");
            break;
        }
        case 1:
        {
            printf("账号\t使用积分\n");
            printf("%s\t%0.1f\n", sPointInfo.aAccountName, sPointInfo.fChange);
            printf("积分转换为%0.2f元，已捐赠\n", sPointInfo.fChange / 10.0);
            break;
        }

        case 2:
        {
            printf("该账号正在服务或者已注销\n");
            break;
        }

        case 3:
        {
            printf("账号积分不足\n");
            break;
        }

        default:
        {
            break;
        }
      }
}

//注销志愿者
    void annul() {
        char aName[20] = { 0 };
        char aPwd[20] = { 0 };
        Account* pAccount = NULL;
        int nIndex = 0;

        printf("------注销志愿者------\n");
        printf("请输入账号：");
        scanf("%19s", aName);
        printf("请输入密码：");
        scanf("%19s", aPwd);

        pAccount = checkAccount(aName, aPwd, &nIndex);
        if (pAccount == NULL) {
            printf("账号或密码错误！\n");
            return;
        }

        if (pAccount->nStatus != 0) {
            printf("账号正在服务中或已注销，无法注销！\n");
            return;
        }

        // 记录要退还的积分
        float fRefund = pAccount->fBalance;

        // 修改账号状态为已注销
        pAccount->nStatus = 2;
        pAccount->nDel = 1;
        pAccount->fBalance = 0;
        pAccount->tLast = time(NULL);

        if (updateAccount(pAccount, ACCOUNTPATH, nIndex) == TRUE) {
            printf("账号\t退还积分\n");
            printf("%s\t%0.1f\n", aName, fRefund);
            printf("注销志愿者成功！\n");
        }
        else {
            printf("注销志愿者失败！\n");
        }
    }

//修改密码名称
void reset() {
    char aPwd[20] = { 0 };
    char aOldname[20] = { 0 };
    char aNewname[20] = { 0 };
    char aName[20] = { 0 };
    char aOldPwd[20] = { 0 };
    char aNewPwd[20] = { 0 };

    Account* pAccount = NULL;
    int nIndex = 0;
	int nSelection = 0;
	printf("请选择要修改的内容（1.昵称/2.密码）：");
	scanf("%d", &nSelection);
    switch (nSelection)
    {
    case 1:

        flag5:
        printf("---------修改昵称---------\n");
   
        printf("（按m/r返回主菜单）\n");

        printf("请输入账号：");
        scanf("%19s", aOldname);

        if (aOldname[0] == 'm' || aOldname[0] == 'r') {
            clearscreen();
            return;
        }

        // 查询账号
        pAccount = queryAccountInfo(aOldname, &nIndex);

        if (pAccount == NULL)
        {
            printf("账号不存在！\n");
            goto flag5;
        }

    flag6:
        printf("请输入密码：");
        scanf("%19s", aPwd);

        // 比较旧密码
        pAccount = checkAccount(aOldname, aPwd, &nIndex);
        if (pAccount == NULL)
        {
            printf("密码错误！\n\n");
            goto flag6;
        }

    flag7:
        printf("请输入新昵称（1~18位）：");
        scanf("%19s", aNewname);

        if (getSize(aNewname) > 18 || getSize(aNewname) < 1)
        {
            printf("输入昵称长度不符要求\n");
            while (getchar() != '\n');
            goto flag7;
        }

        // 新旧名字不能一样
        if (strcmp(aOldname, aNewname) == 0)
        {
            printf("新昵称不能和旧昵称相同！\n");
            goto flag7;
        }

        // 修改名称
        if (isExistAccount(aNewname) == TRUE)
        {
            printf("该昵称已存在！\n");
            goto flag7;
        }
        strcpy(pAccount->aName, aNewname);

        if (updateAccount(pAccount, ACCOUNTPATH, nIndex) == TRUE) {
            printf("修改昵称成功！\n");
        }
        else {
            printf("修改昵称失败！文件更新错误。\n");
        }

        pAccount = NULL;

        break;

		//修改密码
    case 2:
    flag3:
        printf("---------修改密码---------\n");
        printf("（按m/r返回主菜单）\n");

        printf("请输入账号：");
        scanf("%19s", aName);

        if (aName[0] == 'm' || aName[0] == 'r') {
            clearscreen();
            return;
        }

        // 查询账号
        pAccount = queryAccountInfo(aName, &nIndex);

        if (pAccount == NULL)
        {
            printf("账号不存在！\n");
            goto flag3;
        }

    flag2:
        printf("请输入旧密码：");
        scanf("%19s", aOldPwd);

        // 比较旧密码
        pAccount = checkAccount(aName, aOldPwd, &nIndex);
        if (pAccount == NULL)
        {
            printf("旧密码错误！\n\n");
            goto flag2;
        }

    flag4:
        printf("请输入新密码（1~18位）：");
        scanf("%19s", aNewPwd);

        if (getSize(aNewPwd) > 18 || getSize(aNewPwd) < 1)
        {
            printf("输入密码长度不符要求\n");
            while (getchar() != '\n');
            goto flag4;
        }

        // 新旧密码不能一样
        if (strcmp(aOldPwd, aNewPwd) == 0)
        {
            printf("新密码不能和旧密码相同！\n");
            goto flag4;
        }

        // 修改密码
        strcpy(pAccount->aPwd, aNewPwd);

        if (updateAccount(pAccount, ACCOUNTPATH, nIndex) == TRUE) {
            printf("修改密码成功！\n");
        }
        else {
            printf("修改密码失败！文件更新错误。\n");
        }

        pAccount = NULL;
        break;
    }
}

//服务记录历史查询
void history() {
    {
        printf("输入需要查询的用户名：");
        char temp[20];
        scanf("%19s", temp);

        historyByName(temp);
    }
}

void historyByName(const char* pName)
{
    if (pName == NULL || pName[0] == '\0') {
        printf("账号不能为空！\n");
        return;
    }
    if (isExistAccount(pName) != FALSE) {
        showTrackingHistory(pName);
    }
    else {
        printf("账号不存在\n");
    }
}

// 清屏函数
void clearscreen() {
    system("cls");
}

// 在 menu.c 末尾添加实现

/**
 * 管理者功能：显示全体账户状态
 * 需验证管理者密码，然后从文件中读取所有账户并打印
 */
void showAllAccountsStatus()
{
    FILE* fp = NULL;
    Account account;
    int nCount = 0;
    char aLastTime[TIMELENGTH] = { 0 };
    const char* statusDesc[] = { "正常", "服务中", "已注销", "失效" };

    printf("\n========== 管理者功能：显示全体账户状态 ==========\n");

    fp = fopen(ACCOUNTPATH, "rb");
    if (fp == NULL) {
        printf("暂无账户数据文件！\n");
        return;
    }

    printf("\n");
    printf("+-------------------------------------------------------------------------------------------+\n");
    printf("| 序号 | 账号              | 状态   | 积分余额  | 累计积分  | 累计时长(小时) | 最后使用时间      |\n");
    printf("+-------------------------------------------------------------------------------------------+\n");

    while (fread(&account, sizeof(Account), 1, fp) == 1) {
        // 跳过已删除的账户（可根据需要显示，这里选择跳过）
        if (account.nDel == 1)
            continue;

        nCount++;
        timeToString(account.tLast, aLastTime);
        printf("| %-4d | %-18s | %-6s | %-9.1f | %-9.1f | %-15.1f | %-18s |\n",
            nCount,
            account.aName,
            statusDesc[account.nStatus],
            account.fBalance,
            account.fTotalPoints,
            account.fTotalDuration,
            aLastTime);
    }

    printf("+-------------------------------------------------------------------------------------------+\n");
    if (nCount == 0) {
        printf("当前没有有效的账户记录。\n");
    }
    else {
        printf("总计账户数（有效）：%d\n", nCount);
    }

    fclose(fp);
}
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#if defined(_WIN32)
#include <windows.h>
#endif
#include<string.h>
#include <time.h>
#include"menu.h"
#include"model.h"
#include"service.h"
#include"tool.h"
#include"tracking_service.h"
#include"account_service.h"
#include"global.h"

#define ADMIN_NAME "admin"
#define ADMIN_PWD  "admin123"

static int readMenuSelection()
{
    int nSelection = -1;
    if (scanf("%d", &nSelection) != 1)
    {
        while (getchar() != '\n');
        return -1;
    }
    return nSelection;
}

static void showGuestMenu()
{
    printf("\n========== 志愿服务系统 ==========\n");
    printf("1. 注册志愿者\n");
    printf("2. 登录系统\n");
    printf("0. 退出\n");
    printf("请选择：");
}

static void showAdminMenu()
{
    printf("\n========== 管理员后台 ==========\n");
    printf("1. 显示全体账户状态\n");
    printf("2. 按账号查询志愿者\n");
    printf("3. 管理员加积分\n");
    printf("4. 查看时长排行榜\n");
    printf("5. 清屏\n");
    printf("0. 退出登录\n");
    printf("请选择：");
}

static void showVolunteerMenu(const char* pName)
{
    printf("\n========== 志愿者中心(%s) ==========\n", pName);
    printf("1. 查看我的信息\n");
    printf("2. 结束服务\n");
    printf("3. 积分捐赠\n");
    printf("4. 查看我的服务记录\n");
    printf("5. 清屏\n");
    printf("0. 直接退出登录（自动结束服务）\n");
    printf("请选择：");
}

static void runAdminCenter()
{
    while (1)
    {
        int nSelection = -1;
        char aName[20] = { 0 };
        showAdminMenu();
        nSelection = readMenuSelection();
        if (nSelection < 0)
        {
            printf("输入无效，请输入数字！\n");
            continue;
        }

        switch (nSelection)
        {
        case 1:
            showAllAccountsStatus();
            break;
        case 2:
            printf("请输入要查询的志愿者账号：");
            scanf("%19s", aName);
            queryByName(aName);
            break;
        case 3:
            addPoint();
            break;
        case 4:
            showRankList();
            break;
        case 5:
            clearscreen();
            break;
        case 0:
            return;
        default:
            printf("菜单编号错误，请重新输入。\n");
            break;
        }
    }
}

static void runVolunteerCenter(const char* pName, const char* pPwd)
{
    while (1)
    {
        int nSelection = -1;
        End sEndInfo;
        PointChangeRecord sPointInfo;
        char aStartTime[TIMELENGTH] = { 0 };
        char aEndTime[TIMELENGTH] = { 0 };
        memset(&sEndInfo, 0, sizeof(sEndInfo));
        memset(&sPointInfo, 0, sizeof(sPointInfo));

        showVolunteerMenu(pName);
        nSelection = readMenuSelection();
        if (nSelection < 0)
        {
            printf("输入无效，请输入数字！\n");
            continue;
        }

        switch (nSelection)
        {
        case 1:
            queryByName(pName);
            break;
        case 2:
            switch (endService(pName, pPwd, &sEndInfo))
            {
            case TRUE:
                timeToString(sEndInfo.tStart, aStartTime);
                timeToString(sEndInfo.tEnd, aEndTime);
                printf("账号\t本次积分\t当前积分\t开始时间\t\t结束时间\n");
                printf("%s\t%0.1f\t\t%0.1f\t\t%s\t%s\n",
                    sEndInfo.aAccountName, sEndInfo.fAmount, sEndInfo.fBalance, aStartTime, aEndTime);
                return;
            case UNUSE:
                printf("该账号当前不在服务中。\n");
                break;
            default:
                printf("结束服务失败，请稍后重试。\n");
                break;
            }
            break;
        case 3:
            switch (doRefundPointInfo(pName, pPwd, &sPointInfo))
            {
            case TRUE:
                printf("账号\t使用积分\n");
                printf("%s\t%0.1f\n", sPointInfo.aAccountName, sPointInfo.fChange);
                printf("积分转换为%0.2f元，已完成捐赠。\n", sPointInfo.fChange / 10.0);
                break;
            case UNUSE:
                printf("该账号正在服务或者已注销，无法捐赠。\n");
                break;
            case ENOUGHMONEY:
                printf("账号积分不足，无法捐赠。\n");
                break;
            default:
                printf("积分捐赠失败，请稍后重试。\n");
                break;
            }
            break;
        case 4:
            historyByName(pName);
            break;
        case 5:
            clearscreen();
            break;
        case 0:
            if (endService(pName, pPwd, &sEndInfo) == TRUE)
            {
                printf("已自动结束服务并退出登录。\n");
            }
            else
            {
                printf("退出登录完成，但自动结束服务失败，请稍后手动结束服务。\n");
            }
            return;
        default:
            printf("菜单编号错误，请重新输入。\n");
            break;
        }
    }
}

int main()
{
#if defined(_WIN32)
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    if (FALSE == ensureDataDir())
    {
        printf("初始化数据目录失败，请检查程序运行权限。\n");
        return 1;
    }

    while (1)
    {
        int nSelection = -1;
        char aName[20] = { 0 };
        char aPwd[20] = { 0 };
        Start sStartInfo;
        memset(&sStartInfo, 0, sizeof(sStartInfo));

        showGuestMenu();
        nSelection = readMenuSelection();
        if (nSelection < 0)
        {
            printf("输入无效，请输入数字！\n");
            continue;
        }

        switch (nSelection)
        {
        case 1:
            add();
            break;
        case 2:
            printf("请输入账号：");
            scanf("%19s", aName);
            printf("请输入密码：");
            scanf("%19s", aPwd);

            if (strcmp(aName, ADMIN_NAME) == 0 && strcmp(aPwd, ADMIN_PWD) == 0)
            {
                printf("管理员登录成功！\n");
                runAdminCenter();
                break;
            }

            switch (startServiceInfo(aName, aPwd, &sStartInfo))
            {
            case TRUE:
                printf("登录成功，已开始服务。\n");
                runVolunteerCenter(aName, aPwd);
                break;
            case UNUSE:
            {
                int nIndex = 0;
                Account* pAccount = checkAccount(aName, aPwd, &nIndex);
                if (pAccount == NULL)
                {
                    printf("账号或密码错误，登录失败。\n");
                    break;
                }
                if (pAccount->nStatus == 1)
                {
                    printf("检测到账号已在服务中，已恢复会话。\n");
                    runVolunteerCenter(aName, aPwd);
                    break;
                }
                if (pAccount->nStatus == 2 || pAccount->nDel == 1)
                {
                    printf("该账号已注销，无法登录。\n");
                    break;
                }
                printf("账号状态异常，登录失败。\n");
                break;
            }
            default:
                printf("账号或密码错误，登录失败。\n");
                break;
            }
            break;
        case 0:
            return 0;
        default:
            printf("菜单编号错误，请重新输入。\n");
            break;
        }
    }
}
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#if defined(_WIN32)
#include <windows.h>
#endif
#include<string.h>
#include <time.h>
#include"menu.h"
#include"model.h"
#include"points_file.h"
#include"points_service.h"
#include"service.h"
#include"tool.h"
#include"tracking_file.h"
#include"tracking_service.h"
#include"account_service.h"
#include"account_file.h"
#include"global.h"



//实现集体循环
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
    int nSelection = -1;
    printf("\n");

    do
    {
        outputmenu();

        if (scanf("%d", &nSelection) != 1)
        {
            while (getchar() != '\n');
            printf("输入无效，请输入数字！\n");
            continue;
        }

        switch (nSelection)
        {
        case 1: add(); break;
        case 2: query(); break;
        case 3: start(); break;
        case 4: end(); break;
        case 5: addPoint(); break;
        case 6: usePoint(); break;
        case 7: annul(); break;
        case 8: reset(); break;
        case 9: history(); break;
		case 10: clearscreen(); break;
		case 11: showRankList(); break;
        case 12: showAllAccountsStatus(); break;
        case 0: return 0;
        default: printf("输入的菜单编号错误！请输入正确的数字。\n"); break;
        }
        printf("\n");
    } while (nSelection != 0);

    return 0;
}
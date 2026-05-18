#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<string.h>
#include <time.h>
#include <direct.h>
#include"menu.h"
#include"model.h"
#include "tool.h"
#include"account_service.h"
#include"account_file.h"
#include"global.h"

/*将时间转为字符串，time为转前，buf为转后*/
void timeToString(time_t t, char* pBuf)
{
	struct tm* timeinfo;

	timeinfo = localtime(&t);
	strftime(pBuf, 20, "%Y-%m-%d %H:%M", timeinfo);
}

/*
[函数名] stringToTime
[功能]  将格式为"年-月-日 时：分"的字符串转换为time_t类型时间
[参数]  char* pTime："年-月-日 时：分"格式的字符串
[返回值] time_t：转换后的时间类型，从1970年到该时间的秒数
*/
time_t stringToTime(char* pTime)
{
	struct tm tm1;
	time_t time1;

	sscanf(pTime, "%d-%d-%d %d:%d", &tm1.tm_year, &tm1.tm_mon, &tm1.tm_mday, &tm1.tm_hour, &tm1.tm_min);

	tm1.tm_year -= 1900;  // 年份为从1900年开始
	tm1.tm_mon -= 1;      // 月份为0~11
	tm1.tm_sec = 0;
	tm1.tm_isdst = -1;

	time1 = mktime(&tm1);

	return time1;
}

/*
[函数名] ensureDataDir
[功能]  确保运行目录下 data 文件夹存在
[返回值] TRUE/FALSE
*/
int ensureDataDir()
{
    if (_mkdir("data") == 0) {
        return TRUE;
    }

    // _mkdir 失败时，可能是目录已存在；此时尝试访问验证
    {
        FILE* fp = fopen("data/.dir_check", "ab");
        if (fp == NULL) {
            return FALSE;
        }
        fclose(fp);
        remove("data/.dir_check");
    }

    return TRUE;
}

#define _CRT_SECURE_NO_WARNINGS
#include "global.h"
#include"points_file.h"
#include "tool.h"
#include<stdio.h>
/*
savepoint--积分变量存储至文件
pPoint：需要保存的积分变动信息结构体指针
pPath：保存积分变动信息的文件路径
[返回值] int型，TRUE表示成功，FALSE表示失败
*/
int savePoint(const PointChange* pPoint, const char* pPath)
{
    FILE* fp = NULL;
    if (FALSE == ensureDataDir())
    {
        return FALSE;
    }

    if ((fp = fopen(pPath, "ab")) == NULL)
    {
        if ((fp = fopen(pPath, "wb")) == NULL)
        {
            return FALSE;
        }
    }

    fwrite(pPoint, sizeof(PointChange), 1, fp);

    fclose(fp);
    return TRUE;
}
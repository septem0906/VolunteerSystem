#define _CRT_SECURE_NO_WARNINGS
#define ACCOUNTPATH "data/account.ams"
#include <stdio.h>
#include<string.h>
#include <time.h>
#include <direct.h>
#include"menu.h"
#include"model.h"
#include "tool.h"
#include"account_service.h"
#include"global.h"
#include"account_file.h"


/*************************************************
[函数名] isExsit
[功能]  根据账号查找账户
[参数]  pNum: 账号名，pPath: 文件路径
[返回值] int: 存在返回1，不存在返回0
*************************************************/
int isExsit(const char* pNum, const char* pPath) 
{
    FILE* pFile = NULL;
    Account  account;
    if (pNum == NULL || pPath == NULL) {
        return 0;
    }

    pFile = fopen(pPath, "rb");
    if (pFile == NULL) {
        return 0;
    }
    while (fread(&account, sizeof(Account), 1, pFile) == 1)
    {
        if(strcmp(account.aName,pNum)== 0 && account.nDel == 0)
        {
            fclose(pFile);
            return 1; // 存在
		}
    }
	fclose(pFile);
	return 0; // 不存在
}

/*************************************************
[函数名] saveAccount
[功能]  保存单个账户信息到文件
[参数]  pAccount: 要保存的账户指针，pPath: 文件路径
[返回值] int : TRUE - 成功，FALSE - 失败
* ************************************************/ 
int saveAccount(const Account* pAccount, const char* pPath)
{
    FILE* pFile = NULL;
    if (pAccount == NULL || pPath == NULL) {
        return 0;  // 失败返回0
    }
    //二进制打开文件
    pFile = fopen(pPath, "ab");
    if (pFile == NULL) {
        // 相对路径 data/account.ams 可能因 data 目录不存在而打开失败
        _mkdir("data");
        pFile = fopen(pPath, "ab");
        if (pFile == NULL) {
            return 0;
        }
    }
    //写账户数据
    if (fwrite(pAccount, sizeof(Account), 1, pFile) != 1) {
        fclose(pFile);
        return 0;
    }
    fclose(pFile);
    return 1;
}


/******************************************
[函数名] getAccountCount
[功能] 获取文件中的账户数量
[参数] pPath: 文件路径
[返回值] int: 账户数量
******************************************/
int getAccountCount(const char* pPath)
{
    FILE* pFile = NULL;
    Account account;
    int count = 0;

    if (pPath == NULL)
    {
        return 0;
    }

    // 以读取二进制方式打开文件
    pFile = fopen(pPath, "rb");
    if (pFile == NULL)
    {
        return 0;  // 文件不存在，返回0
    }

    // 统计账户数量
    while (fread(&account, sizeof(Account), 1, pFile) == 1)
    {
        count++;
    }

    fclose(pFile);
    return count;
}


/************************************************
[函数名] readAccount
[功能] 从文件中读取指定位置的账户信息
[参数] pAccount: 用于存储读取的账户，pPath: 文件路径
[返回值] int: 成功读取的账户数量
************************************************/
int readAccount(Account* pAccount, const char* pPath)
{
    FILE* pFile = NULL;
    //int count = 0;
    int i = 0;

    if (pAccount == NULL || pPath == NULL)
    {
        return 0;
    }

    // 以读取二进制方式打开文件
    pFile = fopen(pPath, "rb");
    if (pFile == NULL)
    {
        return 0;  // 文件不存在
    }

    // 读取所有账户数据到传入的数组
    while (
        (fread(pAccount+i, sizeof(Account), 1, pFile) == 1))
    {
        i++;
    }

    fclose(pFile);
    return i;  // 返回实际读取的账户数量
}

/************************************************
[函数名] updateAccount
[功能] 更新文件中指定位置的账户信息
[参数] pAccount: 要更新的账户信息，pPath: 文件路径，nIndex: 账户索引（从0开始）
[返回值] int: 1-成功，0-失败
************************************************/
int updateAccount(const Account* pAccount, const char* pPath, int nIndex)
{
    FILE* fp = NULL;
    int nLine = 0;
    long lPosition = 0;
    Account bBuf;

    if ((fp=fopen(pPath,"rb+")) == NULL)
    {
        return 0;
    }

   while((!feof(fp))&&(nLine < nIndex))
    {
        if(fread(&bBuf,sizeof(Account),1,fp) != 0)
        {
			lPosition = ftell(fp);
            nLine++;
        } 
   }

   // 移到文件标识位置
   fseek(fp, lPosition, 0);

   fwrite(pAccount, sizeof(Account), 1, fp);
  
    fclose(fp);
    return 1;
}
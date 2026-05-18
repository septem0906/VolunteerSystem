#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#include <time.h>
#include"menu.h"
#include"model.h"
#include "tool.h"
#include"account_service.h"
#include"account_file.h"
#include"tracking_service.h"
#include"global.h"

lpAccountNode accountList = NULL;

/* 添加账户到全局数组*/
int addAccount(Account account) {
    // 先检查文件（或内存）中是否已存在
    if (isExsit(account.aName, ACCOUNTPATH)) {
        return FALSE;
    }
    
    //保存至文件
    if(TRUE == saveAccount(&account, ACCOUNTPATH)){
        return TRUE;
        }
        return FALSE;
}


  //根据姓名查询账户
  //返回匹配的第一个账户指针，如果未找到返回NULL
//pIndex是查询到志愿者数量的指针
Account* queryAccounts(const char* pName,int* pIndex) 
{
	Account* pAccount = NULL;
    lpAccountNode node = NULL;

    if(getAccount()==FALSE) {
        //文件不存在
        return NULL;
	}

    if (accountList == NULL || accountList->next == NULL) {
        return NULL;
    }
	
    pAccount = (Account*)malloc(sizeof(Account));

    if (pAccount == NULL) {
        return NULL;
    }

    *pIndex = 0;

    node = accountList->next;

    //遍历
    while (node != NULL) {
        // 判断遍历到的结点的账号号中，查找是否等于pName字符串
        if (strcmp(node->data.aName, pName) == 0 && node->data.nDel == 0) {
            // 如果有，则保存结点中的数据
            pAccount[*pIndex] = node->data;
            (*pIndex)++;

            //重新给指针分配内存
            Account* temp = (Account*)realloc(pAccount, ((*pIndex) + 1) * sizeof(Account));
            if (temp == NULL) {
                free(pAccount); // 释放动态分配的内存
                return NULL; // 未找到匹配的账户
            }
            pAccount = temp;

        }
        node = node->next;
    }
        if (*pIndex == 0) {
            free(pAccount);
            return NULL;
        }
        return pAccount;
}

//getaccount从文件获取到链表
int getAccount() {
    int nCount = 0;
    int i = 0;
    Account* pAccount = NULL;  //  账号信息
    lpAccountNode node = NULL;  // 结点信息
    lpAccountNode cur = NULL;   // 添加到链表中的结点

    //清除链表中已有数据
    if (accountList != NULL) {
        releaseAccountList();
    }
    if (initAccountList() == FALSE) {
        return FALSE;
    }

        // 获取账号信息个数
    nCount = getAccountCount(ACCOUNTPATH);

    if(nCount == 0)
    {
        // 如果文件不存在或为空，getAccountCount返回0，此时链表已初始化为空链表，应返回TRUE以便程序继续运行
        return TRUE;
    }

    // 动态分配内存保存账号信息
    pAccount = (Account*)malloc(sizeof(Account)*nCount);
    if (pAccount != NULL) {
        // 如果返回FALSE，表示读取账号信息失败
        if (0 == readAccount(pAccount, ACCOUNTPATH))
        {
            free(pAccount);
            return FALSE;
        }

        // 将读取的账号信息，保存到链表中
        for (i = 0, node = accountList; i < nCount; i++)
        {
            // 为结点分配内存
            cur = (lpAccountNode)malloc(sizeof(AccountNode));

            // 如果分配内存失败，则返回
            if (cur == NULL)
            {
                free(pAccount);
                return FALSE;
            }

            // 初始化新的空间，全部赋值为0
            memset(cur, 0, sizeof(AccountNode));

            // 将账号信息保存到结点中
            cur->data = pAccount[i];
            cur->next = NULL;
			node->next = cur;// 将新结点添加到链表中
            node = cur;
        }
        free(pAccount);
        return TRUE;
    }
    return FALSE;
}

//inittaccountlist初始化链表
int initAccountList() {
    lpAccountNode head = NULL;
    if (accountList == NULL) {
        // 为链表头结点分配内存
        head = (lpAccountNode)malloc(sizeof(AccountNode));
        // 如果分配成功，则将链表指向
        if (head != NULL) {
            head->next = NULL;
            accountList = head;
            return TRUE;
        }
        return FALSE; // 分配失败
    }
    return TRUE; // 如果链表已经初始化，直接返回TRUE
}

//releaseAccountList释放账号信息链表
void releaseAccountList(){
    lpAccountNode cur = accountList;   
    lpAccountNode next = NULL;
    while (cur != NULL) {
        next = cur->next;  // 释放cur结点前，用next保存它的后继结点
        free(cur);         // 释放cur结点
        cur = next;
    }accountList = NULL;
}

/*******checkAccountaccount
[功能]  根据账号号和密码，在链表中查询账号信息，并获取查询到的账号信息在链表中的位置
[参数]  pName:志愿者账号号
pPwd: 密码
pIndex: 志愿者信息在链表中的索引的指针
[返回值] Account*: 符合条件的志愿者信息结构体指针*/
Account* checkAccount(const char* pName, const char* pPwd, int* pIndex) {
    lpAccountNode accountNode = NULL;
    int nIndex = 0;  // 志愿者信息在链表中的索引号

    // 如果从文件中获取志愿者信息失败，则返回NULL
    if (FALSE == getAccount()) {
        return FALSE;
    }

    // 获取链表的第一个结点
    accountNode = accountList->next;
    // 遍历链表，查找符合条件的志愿者信息
    while (accountNode != NULL) {
        // 如果账号号和密码都匹配，则返回该志愿者信息的指针，并通过pIndex返回索引号
        if (strcmp(accountNode->data.aName, pName) == 0 && strcmp(accountNode->data.aPwd, pPwd) == 0) {
            *pIndex = nIndex;
            return &(accountNode->data);
        }
        accountNode = accountNode->next; // 继续遍历下一个结点
        nIndex++;
    }
    return NULL; // 如果没有找到符合条件的志愿者信息，返回NULL
}


/*
【函数】检查账号是否已存在
      存在返回TRUE,不存在返回FALSE
*/
int isExistAccount(const char* pName)
{
    FILE* fp = NULL;
    Account account;

    fp = fopen(ACCOUNTPATH, "rb");

    if (fp == NULL)
    {
        return FALSE;
    }

    //循环读取文件中的账号
    while (fread(&account, sizeof(Account), 1, fp) == 1)
    {
        //账号相同
        if (strcmp(account.aName, pName) == 0 && account.nDel == 0)
        {
            fclose(fp);
            return TRUE;
        }
    }

    fclose(fp);

    return FALSE;
}


//打印历史服务表
void showTrackingHistory(const char* pName)
{
    lpTrackingNode node = NULL;

    struct tm* pStart = NULL;
    struct tm* pEnd = NULL;

    char aStart[50] = "";
    char aEnd[50] = "";

    int nCount = 0;

    if (FALSE == loadTracking())
    {
        printf("暂无服务记录！\n");
        return;
    }

    //
    node = trackingList->next;

    printf("\n");
    printf("============ 服务历史记录 ============\n");
    printf("账号：%s\n\n", pName);

    while (node != NULL)
    {
        if (strcmp(node->data.aAccountName, pName) == 0
            && node->data.nStatus == 1)
        {
            nCount++;

            pStart = localtime(&node->data.tStart);
            pEnd = localtime(&node->data.tEnd);

            strftime(aStart, sizeof(aStart),
                "%Y-%m-%d %H:%M:%S", pStart);

            strftime(aEnd, sizeof(aEnd),
                "%Y-%m-%d %H:%M:%S", pEnd);

            printf("第%d次服务\n", nCount);

            printf("开始时间：%s\n", aStart);

            printf("结束时间：%s\n", aEnd);

            printf("获得积分：%.2f\n",
                node->data.fAmount);

            printf("------------------------------------\n");
        }

        node = node->next;
    }

    if (nCount == 0)
    {
        printf("暂无历史服务记录！\n");
    }

    printf("====================================\n");
}

// 显示志愿者积分天梯榜
void showRankList()
{
    FILE* fp = NULL;

    Account temp[100];
    Account t;

    int nCount = 0;
    int i = 0;
    int j = 0;

    fp = fopen(ACCOUNTPATH, "rb");

    if (fp == NULL)
    {
        printf("暂无账号信息！\n");
        return;
    }

    // 读取所有账号
    while (fread(&temp[nCount],sizeof(Account),1,fp) == 1)
    {
        nCount++;
    }

    fclose(fp);

    // 没有数据
    if (nCount == 0)
    {
        printf("暂无排行数据！\n");
        return;
    }

    // 按积分从高到低排序（冒泡排序）
    for (i = 0; i < nCount - 1; i++)
    {
		// 每次冒泡后，最大的积分会被放到最后
        for (j = 0; j < nCount - i - 1; j++)
        {
            if (temp[j].fBalance
                < temp[j + 1].fBalance)
            {
                t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    // 输出排行榜
    printf("\n");
    printf("============= 志愿者积分天梯榜 =============\n");
    printf("%-6s %-20s %-10s\n",
        "排名",
        "   账号",
        "  志愿所得积分");

    printf("-------------------------------------------\n");

    for (i = 0; i < nCount; i++)
    {
        printf("%-6d %-20s %-10.2f\n",
            i + 1,
            temp[i].aName,
            temp[i].fBalance);
    }

    printf("===========================================\n");
}


#pragma once
#ifndef ACCOUNTFILE_H
#define ACCOUNTFILE_H
#define _CRT_SECURE_NO_WARNINGS
#define ACCOUNTPATH "D:\\data\\account.ams"



int isExsit(const char* pNum, const char* pPath);
int saveAccount(const Account* pAccount, const char* pPath);
int getAccountCount(const char* pPath);
int readAccount(Account* pAccount, const char* pPath);
int updateAccount(const Account* pAccount, const char* pPath, int nIndex);
void query();

#endif
#pragma once
#include "model.h"
#ifndef ACCOUNT_SERVICE_H
#define ACCOUNT_SERVICE_H


int addAccount(Account account);
Account* queryAccounts(const char* pName, int* pIndex);
int getAccount();
int initAccountList();
void releaseAccountList();
Account* checkAccount(const char* pName, const char* pPwd, int* pIndex);
int isExistAccount(const char* pName);
void showTrackingHistory(const char* pName);

#endif
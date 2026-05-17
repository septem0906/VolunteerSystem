#pragma once
#include"model.h"

int startServiceInfo(const char* pName, const char* pPwd, Start* pInfo);
int endServiceInfo(const char* pName, const char* pPwd, Start* pInfo);
int doAddPoint(const char* pName, const char* pPwd, PointChangeRecord* pPointInfo);
int doAddPointInfo(const char* pName, const char* pPwd, PointChangeRecord* pPointInfo);
int doRefundPointInfo(const char* pName, const char* pPwd, PointChangeRecord* pPointInfo);
int annulAccount(Account* pAccount);

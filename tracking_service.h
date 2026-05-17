#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "tracking_service.h"
#include "tracking_file.h"
#include "account_service.h"
#include "account_file.h"
#include"model.h"
#include"tool.h"
#include"global.h"

void releaseTrackingList();
Tracking* queryTracking(const char* pName, int* pIndex);
int updateTrackingInfo(const Tracking* pTracking, int nIndex);
double calculatePoints(time_t tStart,time_t tReg);
int startService(const char* pName,const char* pPwd,Start* pInfo);
int endService(const char* pName,const char* pPwd, End* pInfo);
void initTrackingList();
int loadTracking();
int isExistAccount(const char* pName);
void showRankList();

extern lpTrackingNode trackingList ;
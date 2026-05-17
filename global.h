#pragma once
#define ACCOUNTPATH "D:\\data\\account.ams"  
#define POINTSPATH "D:\\data\\points.ams"          // 积分记录保存路径
#define MONEYPATH "D:\\data\\money.ams"           // 积分变动记录保存路径
#define TRACKINGPATH "D:\\data\\tracking.ams"    // 服务追踪记录保存路径

#ifndef GLOBAL_H
#define GLOBAL_H

#define FALSE 0
#define TRUE  1

#define TIMELENGTH 20
#define UNUSE 2         // 志愿者已注销
#define ENOUGHMONEY 3   // 积分不足

#define MAX_ACCOUNTS 100

#include "model.h"

extern Account g_accounts[MAX_ACCOUNTS];
extern int g_accountCount;

#define UNIT 5    // 最小积分累积单元(分钟)
#define POINT_RATE 1.0 // 每个单元累积积分
#define NEWCOMER_RATE 1.2 // 新人礼遇增长倍率
#define WEEKEND_RATE 2.0 // 周末爱心加倍倍率
#define NEWCOMER_DAYS 30 // 新人礼遇天数

#endif
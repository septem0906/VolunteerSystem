#pragma once

#include <time.h>

// 账号结构体定义
typedef struct Account
{
	char aName[20];
	char aPwd[20];
	int  nStatus;           // 状态(0-正常；1-服务中；2-已注销；3-失效)
	time_t tStart;          // 注册时间
	time_t tEnd;            // 截止时间 
	float fBalance;         // 积分余额
	float fTotalPoints;     // 累计积分
	float fTotalDuration;   // 累计时长(小时)
	time_t tLast;           // 最后使用时间
	int nUseCount;          // 使用次数
	int nDel;               // 删除标识 0-未删除,1-删除
	
}Account;
// 链表节点定义
typedef struct AccountNode
{
	Account data;
	struct AccountNode* next;
}AccountNode, * lpAccountNode;


// 积分记录结构体定义
typedef struct Point
{
	char aAccountName[20];
	time_t tStart;
	time_t tEnd;
	float fAmount;
}Point;

typedef struct PointNode
{
	Point data;
	struct PointNode* next;
}PointNode, * lpPointNode;

typedef struct Start
{
	char aAccountName[20];
	time_t tLogon;
	float fBalance;
}Start;

typedef struct End
{
	char aAccountName[20];   
	time_t tStart;        
	time_t tEnd;          
	float fAmount;        
	float fBalance;
}End;


/******************服务追踪记录*******************/
typedef struct Tracking
{
	char aAccountName[20];
	time_t tStart;
	time_t tEnd;
	float fAmount;
	int nStatus;           // 状态(0-正常；1-服务中；2-已注销；3-失效)
	int nDel;               // 删除标识 0-未删除,1-删除
	struct TrackingNode* next;
}Tracking;

typedef struct TrackingNode
{
	Tracking data;
	struct TrackingNode* next;
}TrackingNode, * lpTrackingNode;

// 积分变动记录结构体定义
typedef struct PointChange
{
	char aAccountName[20];
	time_t tTime;
	int nStatus;
	float fChange;
	int nDel;
}PointChange;

// 积分变动信息
typedef struct PointChangeRecord
{
	char aAccountName[20];       
	float fChange;            
	float fBalance;          
}PointChangeRecord;
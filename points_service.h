#pragma once
#include <stdio.h>
#include<string.h>
#include <time.h>
#include"model.h"
#include"global.h"

#ifndef POINTS_SERVICE_H
#define POINTS_SERVICE_H
int doRefundPoint(const char* pName, const char* pPwd, PointChangeRecord* pPointInfo);
#endif
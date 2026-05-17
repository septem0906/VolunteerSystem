#pragma once

#ifndef TRACKING_FILE_H
#define TRACKING_FILE_H
#include<stdio.h>
#include<stdlib.h>
#include"model.h"
#include"global.h"

int saveTracking(const Tracking * pTracking, const char * pPath); 
int getTrackingCount(const char * pPath); 
int readTracking(Tracking * pTracking, const char * pPath); 
int updateTracking(const Tracking * pTracking, const char * pPath, int nIndex); 

#endif


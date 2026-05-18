#pragma once
#ifndef MENU_H
#define MENU_H


void add();
void query();
void start();
void end();
void addPoint();
void usePoint();
void annul();
void history();
void clearscreen();
void outputmenu();
void reset();
void showAllAccountsStatus();   // 管理者功能：显示全体账户状态
void queryByName(const char* pName);
void historyByName(const char* pName);


#include "model.h"
#include"tracking_service.h"
#include"service.h"
#include"global.h"

int addAccountInfo(Account account);    // 声明addAccountInfo()函数
Account* queryAccountInfo(const char* pName, int* pIndex);  // 声明queryAccountInfo()函数
#endif
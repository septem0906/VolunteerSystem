#pragma once
#ifndef TOOL_H
#define TOOL_H

void timeToString(time_t, char* pBuf);
time_t stringToTime(char* pTime);
int ensureDataDir();

#endif


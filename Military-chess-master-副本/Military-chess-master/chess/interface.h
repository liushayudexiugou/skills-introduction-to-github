#pragma once
//平台接口 接入
#include"refreshBoard.h"
#include <stdio.h>
#include <Windows.h>
#include <iostream>
#include <string.h>
using namespace std;
#define _CRT_SECURE_NO_DEPRECATE；
#define _CRT_SECURE_NO_WARNINGS；
#pragma warning(disable:4996)；
void CulInfo(char* cInMessage, char* cVer, char* cOutMessage);
void FreshMap(char cMap[12][5], char* cInMessage, char* cOutMessage, int probabilityTable[25][14]);
void CulArray(char* cInMessage, int* iFirst, int* iTime, int* iStep, char* cOutMessage);
int IsMyChess(char cMap[12][5], int i, int j);
int IsMyMovingChess(char cMap[12][5], int i, int j);
int IsAfterHill(int i, int j);
int IsMoveCamp(int i, int j);
int MyMovingChess(char cMap[12][5]);
int IsOppChess(char cMap[12][5], int i, int j);
int IsBehindHill(int i, int j);
int IsRailway(int i, int j);
int SapperRail(int iSaMove[40][2], char cTryMap[12][5], int x, int y, int iNum);
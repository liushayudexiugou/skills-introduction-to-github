#pragma once
//ÆåÅÌË¢ÐÂ
#include "chess.h"
#include "interface.h"
#include <stdio.h>
#include <Windows.h>
#include <iostream>
#include <string.h>
using namespace std;
#define _CRT_SECURE_NO_DEPRECATE£»
#define _CRT_SECURE_NO_WARNINGS£»
#pragma warning(disable:4996)£»
extern int huang1;
extern int huang2;
extern int z1, z2, z3, z4;
extern int Ina_step[2];
extern int tra;
extern int track[100];
extern int jq;
extern int x11, y11, x21, y21;
void refreshEnemy0(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2);
void refreshEnemy1(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2);
void refreshEnemy2(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2);
void refreshEnemy3(int i1, int j1, int i2, int j2, int probabilityTable[25][14]);
void refreshMy0(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2);
void refreshMy1(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2);
void refreshMy2(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2);
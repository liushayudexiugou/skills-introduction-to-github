#pragma once
#include <stdio.h>
#include <Windows.h>
#include <iostream>
#include <string.h>
#include"interface.h"
#include"prepare.h"
using namespace std;
//kc：下面三行均用于屏蔽安全警告，通常只需要保留其中一项
#define _CRT_SECURE_NO_DEPRECATE
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)

int ThreatScore(int x, int y, int x1, int y1, int probabilityTable[25][14], char cMap[12][5]);
int SolveThreatScore(int i, int j, int probabilityTable[25][14], char cMap[12][5]);
int Oppnextmove(int i, int j, char cMap[12][5], int allmove[200][2]);
int Mynextmove(int i, int j, char cMap[12][5], int allmove[200][2]);
void SituationEvaluation(char cMap[12][5], int probabilityTable[25][14]);
int FindDiLei(char cMap[12][5], int probabilityTable[25][14]);
int DefendFlag(char cMap[12][5], int i0, int j0, int i1, int j1, int probabilityTable[25][14]);
int AttackFor31(char cMap[12][5], int i0, int j0, int i1, int j1);
int EvaluateAll(int i, int j, int i1, int j1, int probabilityTable[25][14], char cMap[12][5]);
void CulBestmove(char cMap[12][5], char* cInMessage, char* cOutMessage, int probabilityTable[25][14]);
int DefendSide(int side, int i0, int j0, int i1, int j1, char cMap[12][5],int probabilityTable[25][14]);
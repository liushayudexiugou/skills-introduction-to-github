//开始行棋前的准备工作
#pragma once
#include"interface.h"
int Judge(int i, int j, int k, int probabilityTable[25][14]);
int IsBaseCamp(int i, int j);
int IsFilledCamp(char cMap[12][5], int i, int j);
int Iszuoqian(int i, int j);
int Isyouqian(int i, int j);
int Iszuohou(int i, int j);
int Isyouhou(int i, int j);
void InitMap(char cMap[12][5], char* cOutMessage);
int NumChess(char cMap[12][5]);
int NumOppChess(char cMap[12][5]);
void souhui(int n, int i, int sfen, int probabilityTable[25][14]);
void MychessSort(char cMap[12][5], char mc[25]);

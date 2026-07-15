#include"prepare.h"

//函数功能：判断敌方是某个棋子的概率   
// kc:i,j表示坐标，k表示军种（从0到11依次是：司令、军长、……、工兵、地雷、炸弹、军旗）                                
int Judge(int i, int j, int k, int probabilityTable[25][14])
{
	if (i < 0 || i >= 12 || j < 0 || j >= 5) {
		return -1; // 返回错误值，表示坐标无效
	}
	for (int n = 0; n < 25; n++)
	{
		if (probabilityTable[n][12] == i && probabilityTable[n][13] == j)
			return probabilityTable[n][k];
	}
	return 0;
}
// 函数功能：i,j位置是否大本营									
int IsBaseCamp(int i, int j)
{
	if (i * 5 + j == 1 || i * 5 + j == 3 || i * 5 + j == 56 || i * 5 + j == 58)
		return 1;
	else
		return 0;
}
//将我方棋子按照棋力的大小排序  
void MychessSort(char cMap[12][5], char mc[25])
{												//找到我方棋子除了司令最大的两个
	int i = 0, l;
	for (int i2 = 0; i2 < 12; i2++)  // 找己方炸弹的数目
	{
		for (int j2 = 0; j2 < 5; j2++)
			if (cMap[i2][j2] >= 'a' && cMap[i2][j2] <= 'l')
			{
				mc[i] = cMap[i2][j2];
				i++;
				l = i;
			}
	}
	//kc:冒泡排序（从小到大）
	for (i = 0; i < l; i++)
	{
		for (int j = 0; j + i < l - 1; j++)
		{
			if (mc[j] > mc[j + 1])
			{
				char flag = mc[j];
				mc[j] = mc[j + 1];
				mc[j + 1] = flag;
			}
		}
	}
}
// 函数功能：i,j位置是否有棋子占位的行营										
int IsFilledCamp(char cMap[12][5], int i, int j)
{
	if (IsMoveCamp(i, j) && cMap[i][j] != '0')
		return 1;
	else
		return 0;
}
//(i，j)为不在行营且可以向左前方移动的棋
//kc:只有6个兵站允许左前移动
int Iszuoqian(int i, int j)
{
	if (i * 5 + j == 19 || i * 5 + j == 29 || i * 5 + j == 27 || i * 5 + j == 44 || i * 5 + j == 52 || i * 5 + j == 54)
		return 1;
	else
		return 0;
}
//(i，j)为不在行营且可以向右前方移动的棋
int Isyouqian(int i, int j)
{
	//kc:只有6个兵站允许右前移动
	if (i * 5 + j == 15 || i * 5 + j == 25 || i * 5 + j == 27 || i * 5 + j == 40 || i * 5 + j == 50 || i * 5 + j == 52)
		return 1;
	else
		return 0;
}
//(i，j)为不在行营且可以向左后方移动的棋
int Iszuohou(int i, int j)
{
	if (i * 5 + j == 7 || i * 5 + j == 9 || i * 5 + j == 19 || i * 5 + j == 32 || i * 5 + j == 34 || i * 5 + j == 44)
		return 1;
	else
		return 0;
}
//(i，j)为不在行营且可以向右后方移动的棋
int Isyouhou(int i, int j)
{
	if (i * 5 + j == 5 || i * 5 + j == 7 || i * 5 + j == 15 || i * 5 + j == 30 || i * 5 + j == 32 || i * 5 + j == 40)
		return 1;
	else
		return 0;
}
//函数功能：双方布局后棋局初始化											
void InitMap(char cMap[12][5], char* cOutMessage)
{
	int i, j, k;
	for (i = 0; i < 6; i++)	//标记对方棋子
		for (j = 0; j < 5; j++)
			if (IsMoveCamp(i, j))
				cMap[i][j] = '0';
			else
				cMap[i][j] = 'X';
	k = 6;
	for (i = 6; i < 12; i++)	//标记己方棋子
		for (j = 0; j < 5; j++)
			if (IsMoveCamp(i, j))
				cMap[i][j] = '0';
			else
				cMap[i][j] = cOutMessage[k++];

}
//我方棋子的数量
int NumChess(char cMap[12][5])
{
	int n = 0; //我方棋子数
	int i, j;

	for (i = 0; i < 12; i++)
		for (j = 0; j < 5; j++)
			if (cMap[i][j] >= 'a' && cMap[i][j] <= 'l')
				n++;
	return n;
}
//敌方棋子的数量
int NumOppChess(char cMap[12][5])
{
	int n = 0; //我敌棋子数
	int i, j;

	for (i = 0; i < 12; i++)
		for (j = 0; j < 5; j++)
			if (cMap[i][j] >= 'A' && cMap[i][j] <= 'X')
				n++;
	return n;
}
//回收的分数   n为旗子位置   i为旗子大小
void souhui(int n, int i, int sfen, int probabilityTable[25][14])         
{
	int zong = 0;
	int n1;
	if (sfen == 0)
		return;
	if (i == 0 || i == 1 || i == 11)
		zong = 10000;
	else if (i > 5 && i < 10)
		zong = 30000;
	else
		zong = 20000;
	for (n1 = 0; n1 < 25; n1++)
	{
		if (n1 != n && (zong - probabilityTable[n][i]) != 0 && probabilityTable[n1][i] < 9500)
			probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 - 1.0 * sfen / (zong - probabilityTable[n][i]));
	}
}
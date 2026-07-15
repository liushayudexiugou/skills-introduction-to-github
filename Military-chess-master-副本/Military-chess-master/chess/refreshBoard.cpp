//刷新概率猜测表
#include"refreshBoard.h"
extern int attackRecord[12][5];
/*0：司令 1：军长 2：师长 3-7：旅长-排长 8：工兵 9：地雷 10：炸弹 11：军旗*/
/*我方主动出棋三种情况*/
//1、我方棋子被对方吃掉
void refreshMy0(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2)
{
	int i, n, n1;
	int zong = 1, sfen = 0;
	//旅长以及以下的
	if (cMap[i1][j1] <= 'd')
	{
		for (n = 0; n < 25; n++)
			if (probabilityTable[n][12] == i2 && probabilityTable[n][13] == j2)
			{
				track[tra] = n;
				tra++;
			}
	}
	//己方棋子为工兵
	if (m == 8)
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i2 && probabilityTable[n][13] == j2)
			{
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && (i == 8 || i == 9 || i == 10) && probabilityTable[n][i] != 10000)    //不是,工兵,炸弹，地雷
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));    //增加棋盘上其他位置比己方棋子小的分值，
						probabilityTable[n][i] = 0;            //己方棋子死掉，所以此位置地雷炸弹分值为0
					}
				}
				zong = 1;    //没有地雷
				for (i = 0; i < m; i++)
					zong = zong + probabilityTable[n][i];
				for (i = 0; i < m; i++) //将棋盘上其他地方比该棋子大的分值减少
				{
					sfen = 1.0 * 10000 * probabilityTable[n][i] / zong - probabilityTable[n][i];
					souhui(n, i, sfen, probabilityTable);
					probabilityTable[n][i] = 1.0 * 10000 * probabilityTable[n][i] / zong;
				}

			}
		}
	}
	if (m < 8 && m>0)//己方棋子为军长至排长
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i2 && probabilityTable[n][13] == j2)
			{
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && (i >= m && i < 9) && probabilityTable[n][i] != 10000)    //不是团长到工兵
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));    //增加棋盘上其他位置比己方棋子小的分值，
						probabilityTable[n][i] = 0;            //己方棋子死掉，所以此位置为比己方棋子小的分值为0(不可能的棋子)
					}
				}
				zong = 1;    //没有地雷
				for (i = 0; i < m; i++)
					zong = zong + probabilityTable[n][i];
				for (i = 0; i < m; i++) //将棋盘上其他地方比该棋子大的分值减少
				{
					sfen = 1.0 * 10000 * probabilityTable[n][i] / zong - probabilityTable[n][i];
					souhui(n, i, sfen, probabilityTable);
					probabilityTable[n][i] = 1.0 * 10000 * probabilityTable[n][i] / zong;
				}

			}
		}
	}
	if (m == 0)// 己方棋子为司令，敌方为地雷
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i2 && probabilityTable[n][13] == j2)
			{
				souhui(n, 9, 10000 - probabilityTable[n][9], probabilityTable);
				probabilityTable[n][9] = 10000;
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && i != 9 && probabilityTable[n][i] != 10000)
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9500)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
						probabilityTable[n][i] = 0;
					}
				}
			}
		}
	}
	if (i2 == 0 && j2 == 1)
	{
		probabilityTable[3][11] = 10000;
		probabilityTable[1][11] = 0;
		probabilityTable[3][7] = 0;  //另一个地方为军旗，为排长和地雷的分值为0
		probabilityTable[3][9] = 0;
		probabilityTable[1][7] = 6000;
		probabilityTable[1][9] = 4000;
	}
	if (i2 == 0 && j2 == 3)
	{
		probabilityTable[1][11] = 10000;
		probabilityTable[3][11] = 0;
		probabilityTable[1][7] = 0;
		probabilityTable[1][9] = 0;
		probabilityTable[3][7] = 6000;
		probabilityTable[3][9] = 4000;
	}
}
//2、我方吃掉对方棋子
void refreshMy1(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2)
{   //m=6
	int i, n, n1;
	int zong = 1, sfen = 0;
	if (m < 8 && m >= 0)//己方棋子为司令至排长
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i2 && probabilityTable[n][13] == j2)
			{
				probabilityTable[n][12] = 14;
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && (i <= m || i > 8) && probabilityTable[n][i] != 10000)    //不是排长或者工兵
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));    //增加棋盘上其他位置比己方棋子大的分值，     被吃掉的旗子只能为排长和工兵，所以其他地方相应其他子的分值增加
						probabilityTable[n][i] = 0;            //敌方棋子死掉，所以此位置为比己方棋子大的分值为0
					}
				}
				zong = 1;
				for (i = m + 1; i <= 8; i++)
					zong = zong + probabilityTable[n][i];
				for (i = m + 1; i <= 8; i++) //将棋盘上其他地方比该棋子小的分值减少
				{
					sfen = 1.0 * 10000 * probabilityTable[n][i] / zong - probabilityTable[n][i];
					souhui(n, i, sfen, probabilityTable);                                                        //这个位置为排长，相应其他地方为排长的的概率减少
					probabilityTable[n][i] = 1.0 * 10000 * probabilityTable[n][i] / zong;
				}
			}
		}
	}
	if (m == 8)//己方为工兵，敌方为地雷
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i2 && probabilityTable[n][13] == j2)
			{
				probabilityTable[n][12] = 14;
				souhui(n, 9, 10000 - probabilityTable[n][9], probabilityTable);
				probabilityTable[n][9] = 10000;
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && i != 9)
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
						probabilityTable[n][i] = 0;
					}
				}
			}
		}

	}
	if (i2 == 0 && j2 == 1)
	{
		probabilityTable[3][11] = 10000;
		probabilityTable[1][11] = 0;
		probabilityTable[3][7] = 0;  //另一个地方为军旗，为排长和地雷的分值为0
		probabilityTable[3][9] = 0;
		probabilityTable[1][7] = 6000;
		probabilityTable[1][9] = 4000;
	}
	if (i2 == 0 && j2 == 3)
	{
		probabilityTable[1][11] = 10000;
		probabilityTable[3][11] = 0;
		probabilityTable[1][7] = 0;
		probabilityTable[1][9] = 0;
		probabilityTable[3][7] = 6000;
		probabilityTable[3][9] = 4000;
	}
}
//3、我方移动，双方棋子对死
void refreshMy2(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2)
{
	int i, n, n1;
	int zong = 1, sfen = 0;
	if (m < 9 && m >= 0)//己方棋子为司令至工兵
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i2 && probabilityTable[n][13] == j2)
			{
				probabilityTable[n][12] = 14;
				if (m == 0)  //己方棋子为司令
				{
					if (jq == 1)//对方棋子为司令
					{
						for (i = 0; i < 12; i++)
						{
							if (probabilityTable[n][i] != 0 && i != 0 && probabilityTable[n][i] != 10000)
							{
								if (i == 0 || i == 1 || i == 11)
									zong = 10000;
								else if (i > 5 && i < 10)
									zong = 30000;
								else
									zong = 20000;
								for (n1 = 0; n1 < 25; n1++)
									if (n1 != n && probabilityTable[n1][i] < 9500)
										probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
								probabilityTable[n][i] = 0;
							}
						}
						// 新增：补全全局守恒补偿
						sfen = 10000 - probabilityTable[n][0];
						souhui(n, 0, sfen, probabilityTable);
						//改！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！
						probabilityTable[n][0] = 10000;
					}
					else      //对方棋子为炸弹
					{
						for (i = 0; i < 12; i++)
						{
							if (probabilityTable[n][i] != 0 && i != 10 && probabilityTable[n][i] != 10000)
							{
								if (i == 0 || i == 1 || i == 11)
									zong = 10000;
								else if (i > 5 && i < 10)
									zong = 30000;
								else
									zong = 20000;
								for (n1 = 0; n1 < 25; n1++)
									if (n1 != n && probabilityTable[n1][i] < 9500)
										probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
								probabilityTable[n][i] = 0;
							}
						}
						sfen = 10000 - probabilityTable[n][10];
						souhui(n, 10, sfen, probabilityTable);
						probabilityTable[n][10] = 10000;
					}
				}
				else   //己方棋子为军长到工兵
				{
					if (m < 2)//如果己方棋子为师长以上，那么敌方棋子可能为炸弹
					{
						for (i = 0; i < 12; i++)
						{
							if (probabilityTable[n][i] != 0 && i != m && i != 10 && probabilityTable[n][i] != 10000)
							{
								if (i == 0 || i == 1 || i == 11)
									zong = 10000;
								else if (i > 5 && i < 10)
									zong = 30000;
								else
									zong = 20000;
								for (n1 = 0; n1 < 25; n1++)
									if (n1 != n && probabilityTable[n1][i] < 9000)
										probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
								probabilityTable[n][i] = 0;
							}
						}

						zong = probabilityTable[n][m] + probabilityTable[n][10] + 1;  //防止分母为0，出错。

						sfen = 1.0 * 10000 * probabilityTable[n][m] / zong - probabilityTable[n][m];
						souhui(n, m, sfen, probabilityTable);
						probabilityTable[n][m] = 1.0 * 10000 * probabilityTable[n][m] / zong;

						sfen = 1.0 * 10000 * probabilityTable[n][10] / zong - probabilityTable[n][10];
						souhui(n, 10, sfen, probabilityTable);
						probabilityTable[n][10] = 1.0 * 10000 * probabilityTable[n][10] / zong;
					}
					else//敌方棋子为师长以下，则不考虑炸弹的概率
					{
						for (i = 0; i < 12; i++)
						{
							if (probabilityTable[n][i] != 0 && i != m && i != 10 && probabilityTable[n][i] != 10000)
							{
								if (i == 0 || i == 1 || i == 11)
									zong = 10000;
								else if (i > 5 && i < 10)
									zong = 30000;
								else
									zong = 20000;
								for (n1 = 0; n1 < 25; n1++)
									if (n1 != n && probabilityTable[n1][i] < 9000)
										probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
								probabilityTable[n][i] = 0;
							}
						}

						sfen = 10000 - probabilityTable[n][m];
						souhui(n, m, sfen, probabilityTable);
						probabilityTable[n][m] = 10000;
					}
				}
			}
		}
	}
	if (m == 10)
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i2 && probabilityTable[n][13] == j2)
			{
				probabilityTable[n][12] = 14;
			}
		}
	}
	if (i2 == 0 && j2 == 1)
	{
		probabilityTable[3][11] = 10000;
		probabilityTable[1][11] = 0;
		probabilityTable[3][7] = 0;  //另一个地方为军旗，为排长和地雷的分值为0
		probabilityTable[3][9] = 0;
		probabilityTable[1][7] = 6000;
		probabilityTable[1][9] = 4000;
	}
	if (i2 == 0 && j2 == 3)
	{
		probabilityTable[1][11] = 10000;
		probabilityTable[3][11] = 0;
		probabilityTable[1][7] = 0;
		probabilityTable[1][9] = 0;
		probabilityTable[3][7] = 6000;
		probabilityTable[3][9] = 4000;
	}
}
//对方主动出棋三种情况
//1、对方棋子被我方吃掉
void refreshEnemy0(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2)
{
	int i, n, n1;
	int zong = 1, sfen = 0;
	if (i2 == 6 && j2 == 4)
		huang1 = 1;
	//敌方棋子为工兵
	if (i1 != i2 && j1 != j2 && (IsRailway(i1, j1) && IsRailway(i2, j2)))
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
			{
				probabilityTable[n][12] = 14;
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && i != 8 && probabilityTable[n][i] != 10000)
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
						probabilityTable[n][i] = 0;
					}
				}
				souhui(n, 8, 10000 - probabilityTable[n][8], probabilityTable);
				probabilityTable[n][8] = 10000;		//工兵分值变10000
			}
		}
		return;
	}
	if (m < 8 && m >= 0)//己方棋子为司令至排长
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
			{
				probabilityTable[n][12] = 14;
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && (i <= m || i > 8) && probabilityTable[n][i] != 10000)    //不是排长或者工兵
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));    //增加棋盘上其他位置比己方棋子大的分值，     被吃掉的旗子只能为排长和工兵，所以其他地方相应其他子的分值增加
						probabilityTable[n][i] = 0;   
					}
				}
				zong = 1;
				for (i = m + 1; i <= 8; i++)
					zong = zong + probabilityTable[n][i];
				for (i = m + 1; i <= 8; i++) //将棋盘上其他地方比该棋子小的分值减少
				{
					sfen = 1.0 * 10000 * probabilityTable[n][i] / zong - probabilityTable[n][i];
					souhui(n, i, sfen, probabilityTable);                                                        //这个位置为排长，相应其他地方为排长的的概率减少
					probabilityTable[n][i] = 1.0 * 10000 * probabilityTable[n][i] / zong;
				}
			}
		}
	}
	if (m == 9)//己方棋子为地雷
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
			{
				probabilityTable[n][12] = 14;
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && (i == 8 || i == 10) && probabilityTable[n][i] != 10000)    //不是炸弹或者工兵
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
						probabilityTable[n][i] = 0;
					}
				}
				zong = 1;
				for (i = 0; i < 8; i++)
					zong = zong + probabilityTable[n][i];
				for (i = 0; i < 8; i++) //将棋盘上其他地方为司令至排长的分值增加
				{
					sfen = 1.0 * 10000 * probabilityTable[n][i] / zong - probabilityTable[n][i];
					souhui(n, i, sfen, probabilityTable);
					probabilityTable[n][i] = 1.0 * 10000 * probabilityTable[n][i] / zong;
				}
			}
		}
	}
}
//2、对方吃掉我方棋子
void refreshEnemy1(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2)
{
	int i, n, n1;
	int zong = 1, sfen = 0;
	if (cMap[i2][j2] <= 'd')
	{
		for (n = 0; n < 25; n++)
			if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
			{
				track[tra] = n;
				tra++;
			}
	}
	//敌方棋子为工兵
	if ((i1 != i2 && j1 != j2 && IsRailway(i1, j1) && IsRailway(i2, j2)) || (m == 9))
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
			{
				probabilityTable[n][12] = i2;
				probabilityTable[n][13] = j2;
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && i != 8 && probabilityTable[n][i] != 10000)
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
						probabilityTable[n][i] = 0;
					}
				}
				souhui(n, 8, 10000 - probabilityTable[n][8], probabilityTable);
				probabilityTable[n][8] = 10000;
			}
		}
		return;
	}
	if (m < 9 && m >= 0)//己方棋子为军长至工兵	
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
			{
				probabilityTable[n][12] = i2;
				probabilityTable[n][13] = j2;

				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && ((i >= m && i < 9) || (i == 10)) && probabilityTable[n][i] != 10000)
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));    //增加棋盘上其他位置比己方棋子小的分值，
						probabilityTable[n][i] = 0;            //己方棋子死掉，所以此位置为比己方棋子小的分值为0
					}
				}
				zong = 1;
				for (i = 0; i < m; i++)
					zong = zong + probabilityTable[n][i];
				for (i = 0; i < m; i++) //将棋盘上其他地方比该棋子大的分值减少
				{
					sfen = 1.0 * 10000 * probabilityTable[n][i] / zong - probabilityTable[n][i];
					souhui(n, i, sfen, probabilityTable);
					probabilityTable[n][i] = 1.0 * 10000 * probabilityTable[n][i] / zong;
				}
			}
		}
	}
}
//3、敌方棋子与我方棋子对死
void refreshEnemy2(int m, char cMap[12][5], int probabilityTable[25][14], int i1, int j1, int i2, int j2)
{
	int i, n, n1;
	int zong = 0, sfen = 0;
	if (i1 != i2 && j1 != j2 && IsRailway(i1, j1) && IsRailway(i2, j2))//敌方棋子为工兵.......10    50     54     14
	{

		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
			{
				probabilityTable[n][12] = 14;
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && i != 8 && probabilityTable[n][i] != 10000)
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
						probabilityTable[n][i] = 0;
					}
				}
				souhui(n, 8, 10000 - probabilityTable[n][8], probabilityTable);
				probabilityTable[n][8] = 10000;
			}
		}
		return;
	}
	if (m < 9 && m >= 0)//己方棋子为司令至工兵
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
			{
				probabilityTable[n][12] = 14;
				if (m == 0)  //己方棋子为司令
				{
					if (jq == 1)//对方棋子为司令
					{
						for (i = 0; i < 12; i++)
						{
							if (probabilityTable[n][i] != 0 && i != 0 && probabilityTable[n][i] != 10000)
							{
								if (i == 0 || i == 1 || i == 11)
									zong = 10000;
								else if (i > 5 && i < 10)
									zong = 30000;
								else
									zong = 20000;
								for (n1 = 0; n1 < 25; n1++)
									if (n1 != n && probabilityTable[n1][i] < 9500)
										probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
								probabilityTable[n][i] = 0;
							}
						}
						probabilityTable[n][0] = 10000;
					}
					else      //对方棋子为炸弹
					{
						for (i = 0; i < 12; i++)
						{
							if (probabilityTable[n][i] != 0 && i != 10 && probabilityTable[n][i] != 10000)
							{
								if (i == 0 || i == 1 || i == 11)
									zong = 10000;
								else if (i > 5 && i < 10)
									zong = 30000;
								else
									zong = 20000;
								for (n1 = 0; n1 < 25; n1++)
									if (n1 != n && probabilityTable[n1][i] < 9500)
										probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
								probabilityTable[n][i] = 0;
							}
						}
						sfen = 10000 - probabilityTable[n][10];
						souhui(n, 10, sfen, probabilityTable);
						probabilityTable[n][10] = 10000;
					}
				}
				else   //己方棋子为军长到工兵
				{
					if (m < 2)
					{
						for (i = 0; i < 12; i++)
						{
							if (probabilityTable[n][i] != 0 && (i != m && i != 10) && probabilityTable[n][i] != 10000)
							{
								if (i == 0 || i == 1 || i == 11)
									zong = 10000;
								else if (i > 5 && i < 10)
									zong = 30000;
								else
									zong = 20000;
								for (n1 = 0; n1 < 25; n1++)
									if (n1 != n && probabilityTable[n1][i] < 9000)
										probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
								probabilityTable[n][i] = 0;
							}
						}
						zong = probabilityTable[n][m] + probabilityTable[n][10] + 1;

						sfen = 1.0 * 10000 * probabilityTable[n][10] / zong - probabilityTable[n][10];
						souhui(n, 10, sfen, probabilityTable);
						probabilityTable[n][10] = 10000 * (1.0 * probabilityTable[n][10] / zong);

						sfen = 1.0 * 10000 * probabilityTable[n][m] / zong - probabilityTable[n][m];
						souhui(n, m, sfen, probabilityTable);
						probabilityTable[n][m] = 10000 * (1.0 * probabilityTable[n][m] / zong);
					}
					else
					{
						for (i = 0; i < 12; i++)
						{
							if (probabilityTable[n][i] != 0 && i != m && probabilityTable[n][i] != 10000)
							{
								if (i == 0 || i == 1 || i == 11)
									zong = 10000;
								else if (i > 5 && i < 10)
									zong = 30000;
								else
									zong = 20000;
								for (n1 = 0; n1 < 25; n1++)
									if (n1 != n && probabilityTable[n1][i] < 9000)
										probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
								probabilityTable[n][i] = 0;
							}
						}

						sfen = 10000 - probabilityTable[n][m];
						souhui(n, m, sfen, probabilityTable);
						probabilityTable[n][m] = 10000;
					}

				}
			}
		}
	}
	if (m == 9)   //己方棋子为地雷
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
			{
				probabilityTable[n][12] = 14;
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && i != 10 && probabilityTable[n][i] != 10000)
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
						probabilityTable[n][i] = 0;
					}
				}
				sfen = 10000 - probabilityTable[n][10];
				souhui(n, 10, sfen, probabilityTable);
				probabilityTable[n][10] = 10000;
			}
		}
	}
	if (m == 10)
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
			{
				probabilityTable[n][12] = 14;
			}
		}
	}
}
//4、敌方仅移动棋子step
void refreshEnemy3(int i1, int j1, int i2, int j2, int probabilityTable[25][14]) //仅移动棋子
{
	int n, n1, i;
	int sfen, zong = 0;
	if (i1 != i2 && j1 != j2 && IsRailway(i1, j1) && IsRailway(i2, j2))//敌方棋子为工兵
	{
		for (n = 0; n < 25; n++)
		{
			if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
			{
				probabilityTable[n][12] = i2;
				probabilityTable[n][13] = j2;
				for (i = 0; i < 12; i++)
				{
					if (probabilityTable[n][i] != 0 && i != 8 && probabilityTable[n][i] != 10000)
					{
						if (i == 0 || i == 1 || i == 11)
							zong = 10000;
						else if (i > 5 && i < 10)
							zong = 30000;
						else
							zong = 20000;
						for (n1 = 0; n1 < 25; n1++)
							if (n1 != n && probabilityTable[n1][i] < 9000)
								probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (zong - probabilityTable[n][i]));
						probabilityTable[n][i] = 0;
					}
				}
				souhui(n, 8, 10000 - probabilityTable[n][8], probabilityTable);
				probabilityTable[n][8] = 10000;
			}
		}

	}
	for (n = 0; n < 25; n++)
	{
		if (probabilityTable[n][12] == i1 && probabilityTable[n][13] == j1)
		{
			probabilityTable[n][12] = i2;
			probabilityTable[n][13] = j2;
			if (z1 == 1 && y21 == 2 && x21 == 1)
				probabilityTable[n][10] = 4000;
			if (z2 == 1 && y21 == 2 && x21 == 3)
				probabilityTable[n][10] = 4000;
			if (z3 == 1 && y21 == 4 && x21 == 1)
				probabilityTable[n][10] = 4000;
			if (z4 == 1 && y21 == 4 && x21 == 3)
				probabilityTable[n][10] = 4000;
		}
	}
}
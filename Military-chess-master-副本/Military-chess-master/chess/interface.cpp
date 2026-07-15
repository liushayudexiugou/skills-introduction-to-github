#include "interface.h"

int step = 0;
int attackRecord[12][5]; // 攻击行为记录
//函数功能：i,j位置是否本方棋子										
int IsMyChess(char cMap[12][5], int i, int j)
{
	if (cMap[i][j] >= 'a' && cMap[i][j] <= 'l')//我方的棋子
		return 1;
	else
		return 0;
}
//函数功能：i,j位置是否本方可移动的棋子  a-k中间有一个地雷，地雷无法移动
int IsMyMovingChess(char cMap[12][5], int i, int j)
{
	if (cMap[i][j] >= 'a' && cMap[i][j] <= 'i' || cMap[i][j] == 'k')
		return 1;
	else
		return 0;
}
//计算我方可移动棋子总数
int MyMovingChess(char cMap[12][5])
{
	int i, j;
	int n = 0;
	int N = 0;
	for (i = 0; i < 12; i++)
		for (j = 0; j < 5; j++)
			if (cMap[i][j] >= 'a' && cMap[i][j] <= 'i' || cMap[i][j] == 'k')
			{
				if (i == 11 && j == 1)
					;
				else if (i == 11 && j == 3)
					;
				else
					n++;
			}
	return n;
}
//函数功能：i,j位置是否山界后的兵站									
int IsAfterHill(int i, int j)
{
	if (i * 5 + j == 31 || i * 5 + j == 33)
		return 1;
	else
		return 0;
}
//函数功能：i,j位置是否行营											
int IsMoveCamp(int i, int j)
{
	if (i * 5 + j == 11 || i * 5 + j == 13 || i * 5 + j == 17 || i * 5 + j == 21 || i * 5 + j == 23 || i * 5 + j == 36 || i * 5 + j == 38 || i * 5 + j == 42 || i * 5 + j == 46 || i * 5 + j == 48)
		return 1;
	else
		return 0;
}
//函数功能：判断旗子是否在铁轨上
int IsRailway(int i, int j)
{
	if (i == 1 || i == 5 || i == 6 || i == 10 || ((j == 0 || j == 4) && i > 0 && i < 11))
		return 1;
	else
		return 0;
}
//函数功能：i,j位置是否是对手棋子						
int IsOppChess(char cMap[12][5], int i, int j)
{
	//kc：这个范围取决于prepare.cpp中的initmap函数中对敌方棋子的初始化定义（依据协议决定），有三种情况：无棋为O，未知子棋为X，已知棋子为大写的对应字母
	if (cMap[i][j] >= 'A' && cMap[i][j] <= 'X')
		return 1;
	else
		return 0;
}
//函数功能：i,j位置是否山界前的兵站
int IsBehindHill(int i, int j)
{
	if (i * 5 + j == 26 || i * 5 + j == 28)
		return 1;
	else
		return 0;
}
//函数功能：工兵拐弯的搜索                                          	
int SapperRail(int iSaMove[40][2], char cTryMap[12][5], int x, int y, int iNum)
{
	int i, t;
	//可以前移:不在第一行,不在山界后,前方是空,落在铁道线上
	// kc：iSaMove记录移动路径的数组，每行存储坐标[x,y],最多40步
	// kc：iNum表示当前已记录的移动步数（初始值为0）
	// kc：x,y表示当前工兵的位置
	// kc：可能有问题
	if (x > 0 && !IsAfterHill(x, y) && (cTryMap[x - 1][y] == '0' || IsOppChess(cTryMap, x - 1, y)) && IsRailway(x - 1, y))
	{
		t = 0;
		for (i = 0; i <= iNum; i++)
		{
			if ((x - 1) == iSaMove[i][0] && y == iSaMove[i][1])//查出重复走法，跳出循环
				t = 1;
		}

		if (t == 0)
		{
			iNum++;
			iSaMove[iNum][0] = x - 1;
			iSaMove[iNum][1] = y;
			//kc:如果是空地：清除当前位置并占领新位置
			if (cTryMap[x - 1][y] == '0')
			{
				cTryMap[x][y] = '0';
				cTryMap[x - 1][y] = 'i';
				iNum = SapperRail(iSaMove, cTryMap, x - 1, y, iNum);	//kc:递归移动
				cTryMap[x][y] = 'i';				//kc:回溯，回复地图状态
				cTryMap[x - 1][y] = '0';
			}
		}
	}
	//可以左移:不在最左列,左侧是空,落在铁道线上
	if (y > 0 && (cTryMap[x][y - 1] == '0' || IsOppChess(cTryMap, x, y - 1)) && IsRailway(x, y - 1))
	{
		t = 0;
		for (i = 0; i <= iNum; i++)
		{
			if (x == iSaMove[i][0] && (y - 1) == iSaMove[i][1])
				t = 1;
		}
		if (t == 0)
		{
			iNum++;
			iSaMove[iNum][0] = x;
			iSaMove[iNum][1] = y - 1;
			if (cTryMap[x][y - 1] == '0')
			{
				cTryMap[x][y] = '0';
				cTryMap[x][y - 1] = 'i';
				iNum = SapperRail(iSaMove, cTryMap, x, y - 1, iNum);
				cTryMap[x][y] = 'i';
				cTryMap[x][y - 1] = '0';
			}
		}
	}
	//可以右移:不在最右列,右侧不是己方棋子,落在铁道线上
	if (y < 4 && (cTryMap[x][y + 1] == '0' || IsOppChess(cTryMap, x, y + 1)) && IsRailway(x, y + 1))
	{
		t = 0;
		for (i = 0; i <= iNum; i++)
		{
			if (x == iSaMove[i][0] && (y + 1) == iSaMove[i][1])
				t = 1;
		}

		if (t == 0)
		{
			iNum++;
			iSaMove[iNum][0] = x;
			iSaMove[iNum][1] = y + 1;
			if (cTryMap[x][y + 1] == '0')
			{
				cTryMap[x][y] = '0';
				cTryMap[x][y + 1] = 'i';
				iNum = SapperRail(iSaMove, cTryMap, x, y + 1, iNum);
				cTryMap[x][y] = 'i';
				cTryMap[x][y + 1] = '0';
			}
		}
	}

	//可以后移:不在最后一行,不在山界前,后方不是己方棋子,落在铁道线上
	if (x < 11 && !IsBehindHill(x, y) && (cTryMap[x + 1][y] == '0' || IsOppChess(cTryMap, x + 1, y)) && IsRailway(x + 1, y))
	{
		t = 0;
		for (i = 0; i <= iNum; i++)
		{
			if ((x + 1) == iSaMove[i][0] && y == iSaMove[i][1])
				t = 1;
		}

		if (t == 0)
		{
			iNum++;
			iSaMove[iNum][0] = (x + 1);
			iSaMove[iNum][1] = y;
			if (cTryMap[x + 1][y] == '0')
			{
				cTryMap[x][y] = '0';
				cTryMap[x + 1][y] = 'i';
				iNum = SapperRail(iSaMove, cTryMap, x + 1, y, iNum);
				cTryMap[x][y] = 'i';
				cTryMap[x + 1][y] = '0';
			}
		}
	}
	return iNum;
}
/* ************************************************************************ */
/* 函数功能：根据裁判反馈刷新棋盘											*/
/* 接口参数：																*/
/*     char cMap[12][5] 棋盘局面											*/
/*     char *cInMessage 来自裁判的GO YXYX R YX命令							*/
/*     char *cOutMessage 发给裁判的BESTMOVE YXYX命令						*/
/* ************************************************************************ */
void FreshMap(char cMap[12][5], char* cInMessage, char* cOutMessage, int probabilityTable[25][14])
{
	int x1, y1;				//起点		
	int x2, y2;				//落点
	int result = -1, k;			//碰子结果
	int n, i, n1, zong = 1;
	//判断横排是否就一个地方有概率
	for (n = 0; n < 25; n++)
	{
		k = 0;
		for (i = 0; i < 12; i++)
		{
			if (probabilityTable[n][i] <= 50)
				k++;
		}
		if (k >= 11)
		{
			for (i = 0; i < 12; i++)
			{
				if (probabilityTable[n][i] > 50 && probabilityTable[n][i] < 10000)
				{
					if (i == 0 || i == 1 || i == 11)
						zong = 10000;           //司令，军长和军旗都只有一个
					else if (i > 5 && i < 10)
						zong = 10000 * 3;         //每个棋子共有3个
					else
						zong = 10000 * 2;         //每个棋子有两个
					for (n1 = 0; n1 < 25; n1++)
						if (n1 != n)
							probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 - 1.0 * (10000 - probabilityTable[n][i]) / (zong - probabilityTable[n][i]));    //确定某个地方是什么旗子
					souhui(n, i, 10000 - probabilityTable[n][i], probabilityTable);
					probabilityTable[n][i] = 10000;
				}

			}
		}

	}
	//判断竖排
	for (i = 0; i < 12; i++)
	{
		k = 0;
		for (n = 0; n < 25; n++)
			if (probabilityTable[n][i] >= 8000)
				k++;
		if (i == 0 || i == 1 || i == 11)
			zong = 1;
		else if (i > 5 && i < 10)
			zong = 3;
		else
			zong = 2;
		if (k == zong)            //确定棋子在什么地方(比如两个旅长的位置都知道以后)
		{
			for (n = 0; n < 25; n++)
			{
				if (probabilityTable[n][i] < 8000)
				{
					for (k = 0; k < 12; k++)
						if (k != i)
						{
							probabilityTable[n][k] = 1.0 * probabilityTable[n][k] * (1 + 1.0 * probabilityTable[n][i] / (10000 - probabilityTable[n][i]));      //竖排每个不是旅长的位置增加相应的分数
						}

					probabilityTable[n][i] = 0;        //将不是(旅长)的位置进行能够清0
				}
			}
		}
	}
	if (cInMessage[0] == 'G')	// GO 指令
	{
		if (cInMessage[3] >= 'A' && cInMessage[3] <= 'L')																					//x,y坐标发生对换，因为不习惯
		{
			y1 = cInMessage[3] - 'A';
			x1 = cInMessage[4] - '0';
			y2 = cInMessage[5] - 'A';
			x2 = cInMessage[6] - '0';
			result = cInMessage[8] - '0';		//碰子结果
			y11 = y1;
			x11 = x1;
			y21 = y2;
			x21 = x2;
			if (y21 == 2 && x21 == 1 && y11 < 5)
				z1++;
			if (y21 == 2 && x21 == 3 && y11 < 5)
				z2++;
			if (y21 == 4 && x21 == 1 && y11 < 5)
				z3++;
			if (y21 == 4 && x21 == 3 && y11 < 5)
				z4++;
			if (cInMessage[10] >= 'A' && cInMessage[10] <= 'L') //对方司令战死后显示军旗位置
			{
				cMap[(cInMessage[10] - 'A')][cInMessage[11] - '0'] = 'L';
				jq++;
				if (cInMessage[11] - '0' == 1)
				{
					probabilityTable[1][11] = 10000;
					probabilityTable[1][7] = 0;//此地为军旗，为排长和地雷的分值为0
					probabilityTable[1][9] = 0;
					probabilityTable[3][11] = 0;
					probabilityTable[3][7] = 6000;
					probabilityTable[3][9] = 4000;
				}
				if (cInMessage[11] - '0' == 3)
				{
					probabilityTable[3][11] = 10000;
					probabilityTable[1][11] = 0;
					probabilityTable[3][7] = 0;
					probabilityTable[3][9] = 0;
					probabilityTable[1][7] = 6000;
					probabilityTable[1][9] = 4000;
				}
			}
			//判断地雷的概率
			if (y1 < 2)
			{
				for (n = 0; n < 25; n++)
				{
					if (probabilityTable[n][12] == y1 && probabilityTable[n][13] == x1)
					{
						probabilityTable[n][12] = y2;
						probabilityTable[n][13] = x2;
						for (i = 0; i < 12; i++)
						{
							if (probabilityTable[n][i] != 0 && i == 9 && probabilityTable[n][i] != 10000)
							{
								for (n1 = 0; n1 < 25; n1++)
								{
									if (n1 != n && probabilityTable[n1][i] < 9000)
										probabilityTable[n1][i] = 1.0 * probabilityTable[n1][i] * (1 + 1.0 * probabilityTable[n][i] / (30000 - probabilityTable[n][i]));
								}
								probabilityTable[n][i] = 0;
							}
						}
						zong = 1;
						for (i = 0; i < 9; i++)
							zong = zong + probabilityTable[n][i];
						for (i = 0; i < 9; i++)
						{
							souhui(n, i, 1.0 * 10000 * probabilityTable[n][i] / (zong + 1) - probabilityTable[n][i], probabilityTable);
							probabilityTable[n][i] = 10000 * probabilityTable[n][i] / (zong + 1);
						}

					}
				}
			}
			//根据不同结果修改棋盘概率表
			switch (result)
			{
				//对方棋子被己方吃掉
			case 0:
				Ina_step[0] = 2;
				Ina_step[1] = 0;
				k = cMap[y2][x2] - 'a';
				refreshEnemy0(k, cMap, probabilityTable, y1, x1, y2, x2);
				cMap[y1][x1] = '0';
				break;
				//对方吃掉己方棋子
			case 1:
				Ina_step[0] = 2;
				Ina_step[1] = 0;
				k = cMap[y2][x2] - 'a';
				refreshEnemy1(k, cMap, probabilityTable, y1, x1, y2, x2);
				cMap[y2][x2] = cMap[y1][x1];
				cMap[y1][x1] = '0';
				break;
				//双方棋子对死
			case 2:
				Ina_step[0] = 2;
				Ina_step[1] = 0;
				k = cMap[y2][x2] - 'a';
				refreshEnemy2(k, cMap, probabilityTable, y1, x1, y2, x2);
				cMap[y1][x1] = '0';
				cMap[y2][x2] = '0';
				break;
				//对方移动棋子
			case 3:
				Ina_step[1]++;
				refreshEnemy3(y1, x1, y2, x2, probabilityTable);
				cMap[y2][x2] = cMap[y1][x1];
				cMap[y1][x1] = '0';
				break;
			}
		}
	}
	if (cInMessage[0] == 'R')	// RESULT 指令
	{
		y1 = cOutMessage[9] - 'A';
		x1 = cOutMessage[10] - '0';
		y2 = cOutMessage[11] - 'A';
		x2 = cOutMessage[12] - '0';
		result = cInMessage[7] - '0';
		if (cInMessage[8] == ' ' && cInMessage[9] >= 'A' && cInMessage[9] <= 'L') //对方司令战死后显示军旗位置
		{
			cMap[(cInMessage[10] - 'A')][cInMessage[11] - '0'] = 'L';
			jq++;
			if (cInMessage[11] - '0' == 1)
			{
				probabilityTable[1][11] = 10000;
				probabilityTable[3][11] = 0;
				probabilityTable[1][7] = 0;//此地为军旗，为排长和地雷的分值为0
				probabilityTable[1][9] = 0;
			}
			if (cInMessage[11] - '0' == 3)
			{
				probabilityTable[3][11] = 10000;
				probabilityTable[1][11] = 0;
				probabilityTable[3][7] = 0;
				probabilityTable[3][9] = 0;
			}
		}
		switch (result)
		{
			//己方棋子被对方吃掉
		case 0:
			Ina_step[0] = 1;
			Ina_step[1] = 0;
			k = cMap[y1][x1] - 'a';
			refreshMy0(k, cMap, probabilityTable, y1, x1, y2, x2);
			cMap[y1][x1] = '0';
			for (int n = 0; n < 25; n++) {    //// 更新对方棋子的攻击记录
				if (probabilityTable[n][12] == x2 && probabilityTable[n][13] == y2) {
					attackRecord[x2][y2] += 1000; // 增加攻击权重
				}
			}
			break;
			//己方吃掉对方棋子
		case 1:
			Ina_step[0] = 1;
			Ina_step[1] = 0;
			k = cMap[y1][x1] - 'a';
			refreshMy1(k, cMap, probabilityTable, y1, x1, y2, x2);
			cMap[y2][x2] = cMap[y1][x1];
			cMap[y1][x1] = '0';
			break;
			//双方棋子对死
		case 2:
			Ina_step[0] = 1;
			Ina_step[1] = 0;
			k = cMap[y1][x1] - 'a';
			refreshMy2(k, cMap, probabilityTable, y1, x1, y2, x2);
			cMap[y1][x1] = '0';
			cMap[y2][x2] = '0';
			break;
			//己方移动棋子
		case 3:
			Ina_step[1]++;
			cMap[y2][x2] = cMap[y1][x1];
			cMap[y1][x1] = '0';
			break;
		}
	}
	FILE* fp;
	fp = fopen("chess.txt", "a");
	fprintf(fp, "\n第%d步:\n", step + 1);
	for (int i = 0; i != 12; i++)
	{
		for (int j = 0; j != 5; j++)
		{
			if (cMap[i][j] == 'X')
				fprintf(fp, "未知");
			if (cMap[i][j] == 'L')
				fprintf(fp, "军旗");
			if (cMap[i][j] == '0')
				fprintf(fp, "    ");
			if (cMap[i][j] == 'a')
				fprintf(fp, "司令");
			if (cMap[i][j] == 'b')
				fprintf(fp, "军长");
			if (cMap[i][j] == 'c')
				fprintf(fp, "师长");
			if (cMap[i][j] == 'd')
				fprintf(fp, "旅长");
			if (cMap[i][j] == 'e')
				fprintf(fp, "团长");
			if (cMap[i][j] == 'f')
				fprintf(fp, "营长");
			if (cMap[i][j] == 'g')
				fprintf(fp, "连长");
			if (cMap[i][j] == 'h')
				fprintf(fp, "排长");
			if (cMap[i][j] == 'i')
				fprintf(fp, "兵长");
			if (cMap[i][j] == 'j')
				fprintf(fp, "地雷");
			if (cMap[i][j] == 'k')
				fprintf(fp, "炸弹");
			if (cMap[i][j] == 'l')
				fprintf(fp, "军旗");
		}
		fprintf(fp, "\n");
	}
	fclose(fp);
}
//函数功能：根据INFO指令,返回参赛队名		
void CulInfo(char* cInMessage, char* cVer, char* cOutMessage)
{
	strcpy(cVer, cInMessage + 5);
	strcpy(cOutMessage, "NAME Burr of Singularity!");
}
/* 函数功能：根据START指令,返回布局*/
void CulArray(char* cInMessage, int* iFirst, int* iTime, int* iStep, char* cOutMessage)
{
	*iFirst = cInMessage[6] - '0';
	*iTime = cInMessage[8] - '0';
	*iTime = *iTime * 10 + (cInMessage[9] - '0');
	*iTime = *iTime * 10 + (cInMessage[10] - '0');
	*iTime = *iTime * 10 + (cInMessage[11] - '0');
	*iStep = cInMessage[13] - '0';
	*iStep = *iStep * 10 + (cInMessage[14] - '0');
	if (*iFirst == 0)	//	a司令,b军长,c师长,d旅长,e团长,f营长,g连长,h排长,i工兵,j地雷k炸弹,l军旗
		strcpy(cOutMessage, "ARRAY fhgicdiegbkachkejgjfihjld"); //先手 地雷包围军旗cighfeidakbgkhcfjgjedljhi
	else
	{
		strcpy(cOutMessage, "ARRAY fhgicdiegbkachkejgjfihjld"); //后手  cehiakbcdikegfgjjdifhhglj:强攻击
		Ina_step[0] = 1;
	}
}
//cighcdhkkfedbigaifjhehjlj 保守进攻 一直输/行棋错误 
//gabidcgcekkefhfdiihjjljhg  飞花逐月，还是输
//cihgcdgkkfidbegaifjhehjlj   双喜阵，对A8和成都理工可以坚持更久，但现有算法不能够很好利用这个布局，这个布局目前打不过旧布局
//镜像布局 cighf  eid	akbg	khc		fjgje	dljhi
//			fhgicdiegbkachkejgjfihjld
//          afcgb	gkk	dfhc	igh	ejeid	jljhi
//			bgcfakkgchfdhgidiejeihjlj
//			eghccbikaddgkghefiijfhjlj
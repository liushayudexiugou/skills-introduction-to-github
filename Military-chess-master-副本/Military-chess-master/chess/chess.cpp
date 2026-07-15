/* ************************************************************************ */
/* 己方棋子编码约定:														*/
/*	a司令,b军长,c师长,d旅长,e团长,f营长,g连长,h排长,i工兵,j地雷k炸弹,l军旗	*/
/* 对方方棋子编码约定:														*/
/*	A司令,B军长,C师长,D旅长,E团长,F营长,G连长,H排长,I工兵,J地雷K炸弹,L军旗	*/
/*	X未知对方棋子,0空棋位													*/
/* ************************************************************************ */

#include<vector>
#include<queue>
using std::queue;
#include"chess.h"
extern int step;
int huang1 = 0;
int huang2 = 0;
int z1 = 0, z2 = 0, z3 = 0, z4 = 0;//判断己方棋子，是否为第一次进行营
int Ina_step[2] = { 2,0 };  //第一位代表谁先碰子的,1为我先碰子的，2为敌方先碰子的。第二位表示未碰子次数。
int tra = 0;
int track[100];
int jq = 0;//表示对方司令死后裁判发给我方对方军棋位置信息，1代表第一次发送，非1代表不是第一次发送
int x11, y11, x21, y21;//记录敌方上一步的行旗
int moveCount[12][5]; // 统计每个棋子的移动次数
//kc：MyScore有什么用，每个位置的分值的依据是什么？？
int MyScore[12][5] = {
	500 ,1000,600 ,1000,800,  //我方棋盘分值
	200 ,600 ,500 ,600 ,200,
	250 ,800 ,20  ,800 ,250,
	140 ,20  ,700 ,20  ,140,
	130 ,400 ,20  ,400 ,130,
	120 ,80  ,150 ,80  ,120,
	110 ,100 ,50 ,100 ,110,
	100 ,500 ,150  ,500 ,100,
	100 ,20  ,400 ,20  ,100,
	100 ,600 ,20  ,600 ,100,
	500 ,100 ,100 ,100 ,500,
	200 ,-1000 ,200 ,-1000 ,200 };
//评估敌方棋子的分布密度
//kc：分布密度一定程度上决定了棋子的重要性（如军旗所在位置）
static int evaluateEnemyDensity(int x, int y, char cMap[12][5])
{
	int density = 0;
	// 检查周围8个格子
	for (int dx = -1; dx <= 1; dx++) {
		for (int dy = -1; dy <= 1; dy++) {
			int nx = x + dx, ny = y + dy;
			if (nx >= 0 && nx < 12 && ny >= 0 && ny < 5) {
				if (cMap[nx][ny] >= 'A' && cMap[nx][ny] <= 'X') {//kc：A-X代表的是敌方的棋子
					density++;
				}
			}
		}
	}
	return density;
}

//靠近敌方司令部的位置 战略位置威胁
static int isStrategicPosition(int x, int y, char cMap[12][5]) {
	if ((x == 0 || x == 1||x==2) && (y == 0 || y == 4||y==2||y==1||y==3)) {
		return 1; 
	}
	return 0; 
}

//棋子的协同效应
static int isLineFormation(int x, int y, int x1, int y1, char cMap[12][5]) {
	// 判断是否形成横线
	if (x == x1 && y != y1 && (y1 == y + 1 || y1 == y - 1)) {
		return 10;
	}
	// 判断是否形成竖线
	if (y == y1 && x != x1 && (x1 == x + 1 || x1 == x - 1)) {
		return 10;
	}
	// 判断是否形成斜线
	if (abs(x - x1) == abs(y - y1) && ((x1 == x + 1 && y1 == y + 1) || (x1 == x - 1 && y1 == y - 1))) {
		return 10;
	}
	return 0;
}
static int isEncirclement(int x, int y, int x1, int y1, char cMap[12][5]) {
	// 判断是否形成包围
	int dx = abs(x - x1), dy = abs(y - y1);
	if (dx == 1 && dy == 1 && (cMap[x1][y] != '0' || cMap[x][y1] != '0')) {
		return 15;
	}
	return 0;
}

// 检查铁轨上是否可以移动
//kc:此函数只是检查哪些敌方可以移动并记录，并不代表就要这样走
//kc:此处的k在chess.cpp中的OppnextMove中有定义，看了便可以理解此函数的用法
void processRailMove(int i, int j, char cMap[12][5], int allmove[200][2], int* k, char player) {
	
	if ((i == 1 || i == 5 || i == 6 || i == 10) && (j == 0 || j == 4)) {
		//kc：只考虑了上下移动，没有考虑水平移动？？
		int direction = (j == 0) ? 1 : -1; // 确定移动方向 kc：左侧第0列的向下移，右侧第4列的向上移
		for (int i1 = i + direction; (j == 0 && i1 < 12) || (j == 4 && i1 >= 0); i1 += direction) {
			if (cMap[i1][j] == '0') {
				allmove[*k][0] = i1;
				allmove[*k][1] = j;
				(*k)++;
			}

			else if ((cMap[i1][j] >= 'A' && cMap[i1][j] <= 'X')) { // 敌方棋子
				if (player == 'M')//我方棋子遇到敌方棋子
				{
					allmove[*k][0] = i1;
					allmove[*k][1] = j;
					(*k)++;
				}
				break;
			}
			//kc：此位置有我方棋子时不能移动到此位置吧，这里算法是不是有问题？？
			else if ((cMap[i1][j] >= 'a' && cMap[i1][j] <= 'l')) { // 己方棋子
				if (player == 'E')
				{
					allmove[*k][0] = i1;
					allmove[*k][1] = j;
					(*k)++;
				}
				break;
			}
			else {
				break;
			}
		}
	}
}

//所要行走的位置对我方造成的威胁分值 
//score 的值越大，表示当前棋子面临的威胁越大
int ThreatScore(int x, int y, int x1, int y1, int probabilityTable[25][14], char cMap[12][5])
{
	int n, score = 0, k, i, j, t, t1 = 0;
	if (cMap[x1][y1] == '0')
		return 0;
	for (n = 0; n < 25; n++)//在猜测概率表中找到想要行走的位置
	{
		if (probabilityTable[n][12] == x1 && probabilityTable[n][13] == y1)//越界
			break;
	}
	k = cMap[x][y] - 'a';//a:司令
	
	if (k >= 0 && k != 10)  //k-a=10 排除炸弹
	{
		for (i = 0; i < 9; i++)//可以行走的棋的分值
		{
			//由于棋力越到后面越大，所以减出来的值越小越有利于我方
			if (i < k)
				score = score - probabilityTable[n][i];
			else if (i > k)
				score = score + probabilityTable[n][i];
			else
				continue;
		}
		//如果当前位置为工兵，修改地雷的整个概率表，利于工兵去排雷
		score += (cMap[x][y] == 'i') ? probabilityTable[n][9] : -probabilityTable[n][9];
	}
	//统计该棋子是否为现有棋子中最大的两个
	for (i = 0; i < 12; i++)
	{
		for (j = 0; j < 5; j++)
		{
			if (cMap[i][j] >= 'a' && cMap[i][j] <= 'i')
			{
				if (i == x && j == y)//是最大的棋子
					continue;
				else
				{
					t = cMap[i][j] - 'a';
					if (t <= k)   //比较两个棋子的大小  k = cMap[x][y] - 'a'
						t1++;  //计数
				}
			}
		}
	}
	//当前棋子是两个中最大的，要小心炸弹 修改炸弹概率表
	if (t1 < 3)
	{
		score = score - probabilityTable[n][10];
	}
	//敌方分布密度增加威胁值  敌方密度每增加1，威胁分数增加5
	int enemyDensity = evaluateEnemyDensity(x, y, cMap);
	score += enemyDensity * 5;

	return score;
}
//解威胁函数 考虑棋子是需要走棋还是攻击 
//己方棋子移动到新位置时面临的威胁
int SolveThreatScore(int i, int j, int dz[25][14], char cMap[12][5])
{
	int i1, j1;//目的位置
	int score = 0, score1 = 0;
	if (IsMoveCamp(i, j) == 1 || IsRailway(i, j) == 1)//为行营 为铁道 棋子具有更高的战略意义
		score = 0;
	else//分数取最小值，因为行棋分数为行走最大分数
	{
		//向前搜索找到对己方棋子的威胁概率
		//不在第一排，不在山界后，前方不是己方棋子
		if (i > 0 && !IsAfterHill(i, j) && !IsMyChess(cMap, i - 1, j))
		{
			score1 = ThreatScore(i, j, i - 1, j, dz, cMap);
			if (score1 < 0)//score1为负
				score = score1;
			if (IsRailway(i, j))//在铁轨上 int IsRailway(int i, int j)
			{
				for (i1 = i - 1; i1 > 0; i1--)//搜索当前棋子正前方
				{
					if (cMap[i1][j] == '0')//正前方位置没有棋子
						continue;
					//前方棋子有对手的棋子
					else if (cMap[i1][j] >= 'A' && cMap[i1][j] <= 'X')
					{
						score1 = ThreatScore(i, j, i1, j, dz, cMap);
						if (score1 < score)
							score = score1;
						break;
					}
				}
			}
		}
		//向后搜索 不在山界前 不是我方棋子
		if (i < 11 && !IsBehindHill(i, j) && !IsMyChess(cMap, i + 1, j))
		{
			score1 = ThreatScore(i, j, i + 1, j, dz, cMap);
			if (score1 < score)
				score = score1;
			if (IsRailway(i, j))
			{
				for (i1 = i + 1; i1 < 11; i1++)
				{
					if (cMap[i1][j] == '0')
						continue;
					else if (cMap[i1][j] >= 'A' && cMap[i1][j] <= 'X')
					{
						score1 = ThreatScore(i, j, i1, j, dz, cMap);
						if (score1 < score)
							score = score1;
						break;
					}
				}
			}
		}
		//向左搜索
		if (j > 0 && !IsMyChess(cMap, i, j - 1))
		{
			score1 = ThreatScore(i, j, i, j - 1, dz, cMap);
			if (score1 < score)
				score = score1;
			if (IsRailway(i, j))
			{
				for (j1 = j - 1; j1 >= 0; j1--)
				{
					if (cMap[i][j1] == '0')
						continue;
					else if (cMap[i][j1] >= 'A' && cMap[i][j1] <= 'X')
					{
						score1 = ThreatScore(i, j, i, j1, dz, cMap);
						if (score1 < score)
							score = score1;
						break;
					}
				}
			}
		}
		//向右搜索
		if (j < 4 && !IsMyChess(cMap, i, j + 1))
		{
			score1 = ThreatScore(i, j, i, j + 1, dz, cMap);
			if (score1 < score)
				score = score1;
			if (IsRailway(i, j))
			{
				for (j1 = j + 1; j1 < 5; j1++)
				{
					if (cMap[i][j1] == '0')
						continue;
					else if (cMap[i][j1] >= 'A' && cMap[i][j1] <= 'X')
					{
						score1 = ThreatScore(i, j, i, j1, dz, cMap);
						if (score1 < score)
							score = score1;
						break;
					}
				}
			}
		}
	}
	//棋子战术价值 靠近敌方司令部
	if (isStrategicPosition(i, j, cMap)) {
		score += 10;
	}
	//棋子活跃程度：需要获取敌方棋子动的次数

	return score;
}

//敌方工兵在铁轨的下一步情况
int OppSapperMove(int i, int j, char cMap[12][5], int allmove[200][2], int probabilityTable[25][14])
{
	int k = 0, i1, j1, num = 0, num1, iSaMove[40][2];
	char cmap[12][5];
	memset(moveCount, 0, sizeof(moveCount)); // 初始化移动次数统计
	if (IsOppChess(cMap, i, j) && !IsBaseCamp(i, j))//对方的棋子 不在行营
	{
		moveCount[i][j]++;
		//敌方在轨道的工兵
		if (Judge(i, j, 8, probabilityTable) > 5000 && IsRailway(i, j))
		{
			iSaMove[0][0] = i;
			iSaMove[0][1] = j;
			for (i1 = 0; i1 < 12; i1++)      //存储工兵可移动的所有位置
			{
				for (j1 = 0; j1 < 5; j1++)
					cmap[i1][j1] = cMap[i1][j1];
			}
			num = SapperRail(iSaMove, cmap, i, j, 0);
			for (num1 = 1; num1 < num; num1++)
			{
				allmove[k][0] = iSaMove[num1][0];
				allmove[k][1] = iSaMove[num1][1];
				k++;
			}
		}
	}
	return k;
}

//判断敌方的下一步 
//kc:i,j表示当前棋子的位置
//kc:allmove[200][2]记录所有敌方可能的移动情况
//kc:k记录敌方所有可移动情况的总数量，返回k
//kc:疑问：i1,j1,iSaMove,num1,camp的作用是？？貌似没有用到
int Oppnextmove(int i, int j, char cMap[12][5], int allmove[200][2])
{
	int k = 0, i1, j1, num = 0, num1, iSaMove[40][2];
	char cmap[12][5];
	memset(moveCount, 0, sizeof(moveCount)); // 初始化移动次数统计
	if (IsOppChess(cMap, i, j) && !IsBaseCamp(i, j))//对方的棋子 不在行营
	{
		moveCount[i][j]++;
		//可以前移:不在第一行,不在山界后,前方不是己方棋子,前方不是有棋子占领的行营
		//kc:!IsOppChess代表是我方的棋
		if (i > 0 && !IsAfterHill(i, j) && !IsOppChess(cMap, i - 1, j) && !IsFilledCamp(cMap, i - 1, j))
		{
			allmove[k][0] = i - 1;
			allmove[k][1] = j;
			k++;
			//kc:在铁轨上
			if ((j == 0 || j == 4) && i > 0 && i < 11)
			{
				processRailMove(i, j, cMap, allmove, &k, 'E');
			}
		}
		//可以左移:不在最左列,左侧不是己方棋子,左侧不是被占用的行营
		if (j > 0 && !IsOppChess(cMap, i, j - 1) && !IsFilledCamp(cMap, i, j - 1))
		{
			allmove[k][0] = i;
			allmove[k][1] = j - 1;
			k++;
			if (i == 1 || i == 5 || i == 6 || i == 10)
			{
				//kc:疑问：processRailMove这个函数能实现左右移动的功能吗？？
				processRailMove(i, j, cMap, allmove, &k, 'E');
			}
		}
		//可以右移:不在最右列,右侧不是己方棋子,右侧不是被占用的行营
		if (j < 4 && !IsOppChess(cMap, i, j + 1) && !IsFilledCamp(cMap, i, j + 1))
		{
			allmove[k][0] = i;
			allmove[k][1] = j + 1;
			k++;
			if (i == 1 || i == 5 || i == 6 || i == 10)
			{
				//kc:疑问：processRailMove这个函数能实现左右移动的功能吗？？
				processRailMove(i, j, cMap, allmove, &k, 'E');
			}
		}
		//可以后移：不在最后一列，后方不是己方旗子，后面不是已占有的行营
		if (i < 11 && !IsBehindHill(i, j) && !IsOppChess(cMap, i + 1, j) && !IsFilledCamp(cMap, i + 1, j))
		{
			allmove[k][0] = i + 1;
			allmove[k][1] = j;

			k++;
			if ((j == 0 || j == 4) && i > 0 && i < 11)
			{
				processRailMove(i, j, cMap, allmove, &k, 'E');

			}
		}
		//可以左前移：左前方不是已占有的行营，不是己方旗子
		if ((Iszuoqian(i, j) || IsMoveCamp(i, j)) && !IsOppChess(cMap, i - 1, j - 1) && !IsFilledCamp(cMap, i - 1, j - 1))
		{
			allmove[k][0] = i - 1;
			allmove[k][1] = j - 1;

			k++;
		}
		//可以左后移：左后方不是己方旗子，不是已占有的行营
		if ((Iszuohou(i, j) || IsMoveCamp(i, j)) && !IsOppChess(cMap, i + 1, j - 1) && !IsFilledCamp(cMap, i + 1, j - 1))
		{
			allmove[k][0] = i + 1;
			allmove[k][1] = j - 1;

			k++;
		}
		//可以右前移：右前方不是己方旗子，不是已占有的行营
		if ((Isyouqian(i, j) || IsMoveCamp(i, j)) && !IsOppChess(cMap, i - 1, j + 1) && !IsFilledCamp(cMap, i - 1, j + 1))
		{
			allmove[k][0] = i - 1;
			allmove[k][1] = j + 1;

			k++;
		}
		//可以右后移：右后方不是己方旗子，不是已占有的行营
		if ((Isyouhou(i, j) || IsMoveCamp(i, j)) && !IsOppChess(cMap, i + 1, j + 1) && !IsFilledCamp(cMap, i + 1, j + 1))
		{
			allmove[k][0] = i + 1;
			allmove[k][1] = j + 1;
			k++;
		}
	}

	return k;
}
//己方某个位置的棋子的下一步行棋的所有位置  工兵行棋特殊需要单独考虑
//kc：i,j为当前位置，i1,j1为下一步的位置
//kc：allmove[200][2]记录所有允许移动到的位置的坐标
//kc：k记录允许的下一步行棋的情况总数

int Mynextmove(int i, int j, char cMap[12][5], int allmove[200][2])
{
	int k = 0, i1, j1, num = 0, num1, gongbingAllMove[40][2];
	char cmap[12][5];
	if (IsMyMovingChess(cMap, i, j) && !IsBaseCamp(i, j))  //己方不在大本营的可移动棋子
	{
		//在轨道的工兵
		if (cMap[i][j] == 'i' && IsRailway(i, j))
		{
			gongbingAllMove[0][0] = i;
			gongbingAllMove[0][1] = j;
			for (i1 = 0; i1 < 12; i1++)      //存储工兵可移动的所有位置
			{
				for (j1 = 0; j1 < 5; j1++)
					cmap[i1][j1] = cMap[i1][j1];
			}
			num = SapperRail(gongbingAllMove, cmap, i, j, 0);
			for (num1 = 1; num1 < num; num1++)
			{
				allmove[k][0] = gongbingAllMove[num1][0];
				allmove[k][1] = gongbingAllMove[num1][1];
				k++;
			}
		}
		//可以前移:不在第一行,不在山界后,前方不是己方棋子,前方不是有棋子占领的行营
		if (i > 0 && !IsAfterHill(i, j) && !IsMyChess(cMap, i - 1, j) && !IsFilledCamp(cMap, i - 1, j))
		{
			allmove[k][0] = i - 1;
			allmove[k][1] = j;
			k++;
			if ((j == 0 || j == 4) && i > 0 && i < 11)
			{
				processRailMove(i, j, cMap, allmove, &k, 'M');
			}
		}
		//可以左移:不在最左列,左侧不是己方棋子,左侧不是被占用的行营
		if (j > 0 && !IsMyChess(cMap, i, j - 1) && !IsFilledCamp(cMap, i, j - 1))
		{
			allmove[k][0] = i;
			allmove[k][1] = j - 1;
			k++;
			//是否在1,5,6,10铁道上
			if (i == 1 || i == 5 || i == 6 || i == 10)
			{
				processRailMove(i, j, cMap, allmove, &k, 'M');
			}
		}
		//可以右移:不在最右列,右侧不是己方棋子,右侧不是被占用的行营
		if (j < 4 && !IsMyChess(cMap, i, j + 1) && !IsFilledCamp(cMap, i, j + 1))
		{
			allmove[k][0] = i;
			allmove[k][1] = j + 1;
			k++;
			//是否在1,5,6,10铁道上
			if (i == 1 || i == 5 || i == 6 || i == 10)
			{
				processRailMove(i, j, cMap, allmove, &k, 'M');
			}
		}
		//可以后移：不在最后一列，后方不是己方旗子，后面不是已占有的行营
		if (i < 11 && !IsBehindHill(i, j) && !IsMyChess(cMap, i + 1, j) && !IsFilledCamp(cMap, i + 1, j))
		{
			allmove[k][0] = i + 1;
			allmove[k][1] = j;

			k++;
			if ((j == 0 || j == 4) && i > 0 && i < 11)
			{
				processRailMove(i, j, cMap, allmove, &k, 'M');
			}
		}
		//可以左前移：左前方不是已占有的行营，不是己方旗子
		if ((Iszuoqian(i, j) || IsMoveCamp(i, j)) && !IsMyChess(cMap, i - 1, j - 1) && !IsFilledCamp(cMap, i - 1, j - 1))
		{
			allmove[k][0] = i - 1;
			allmove[k][1] = j - 1;

			k++;
		}
		//可以左后移：左后方不是己方旗子，不是已占有的行营
		if ((Iszuohou(i, j) || IsMoveCamp(i, j)) && !IsMyChess(cMap, i + 1, j - 1) && !IsFilledCamp(cMap, i + 1, j - 1))
		{
			allmove[k][0] = i + 1;
			allmove[k][1] = j - 1;

			k++;
		}
		//可以右前移：右前方不是己方旗子，不是已占有的行营
		if ((Isyouqian(i, j) || IsMoveCamp(i, j)) && !IsMyChess(cMap, i - 1, j + 1) && !IsFilledCamp(cMap, i - 1, j + 1))
		{
			allmove[k][0] = i - 1;
			allmove[k][1] = j + 1;

			k++;
		}
		//可以右后移：右后方不是己方旗子，不是已占有的行营
		if ((Isyouhou(i, j) || IsMoveCamp(i, j)) && !IsMyChess(cMap, i + 1, j + 1) && !IsFilledCamp(cMap, i + 1, j + 1))
		{
			allmove[k][0] = i + 1;
			allmove[k][1] = j + 1;
			k++;
		}
	}
	return k;
}
/*对于正值，更高的分值意味着更大的正面价值；对于负值，更高的分值意味着更大的威胁*/
//局势评估
void SituationEvaluation(char cMap[12][5], int probabilityTable[25][14])
{
	if (cMap[11][1] == 'l')    ///己方军旗的位置
	{
		MyScore[6][0] = 130;
		MyScore[7][0] = 120;
		MyScore[7][1] = 600;
		MyScore[8][0] = 120;
		MyScore[8][1] = 80;
		MyScore[9][0] = 120;
		MyScore[9][1] = 700;
		MyScore[10][0] = 600;
		MyScore[10][1] = 200;
	}
	if (cMap[11][3] == 'l')
	{
		MyScore[6][4] = 130;
		MyScore[7][4] = 120;
		MyScore[7][3] = 600;
		MyScore[8][4] = 120;
		MyScore[8][3] = 80;
		MyScore[9][4] = 120;
		MyScore[9][3] = 700;
		MyScore[10][4] = 600;
		MyScore[10][3] = 200;
	}
	if (probabilityTable[1][11] == 10000)  //敌方军旗的位置
	{
		MyScore[0][3] = -10000;
		MyScore[0][4] = -10000;
		MyScore[0][1] = 10000;
		MyScore[0][0] = 600;
		MyScore[1][0] = 400;
		MyScore[1][1] = 700;
		MyScore[2][0] = 300;
		MyScore[2][1] = 900;
		MyScore[3][0] = 240;
		MyScore[3][1] = 100;
		MyScore[4][0] = 230;
		MyScore[4][1] = 500;
		MyScore[5][0] = 220;
	}
	if (probabilityTable[3][11] == 10000)
	{
		MyScore[0][1] = -10000;
		MyScore[0][0] = -10000;
		MyScore[0][3] = 10000;
		MyScore[0][4] = 600;
		MyScore[1][4] = 400;
		MyScore[1][3] = 700;
		MyScore[2][4] = 300;
		MyScore[2][3] = 900;
		MyScore[3][4] = 240;
		MyScore[3][3] = 100;
		MyScore[4][4] = 230;
		MyScore[4][3] = 500;
		MyScore[5][4] = 220;
	}
}

//判断敌方军旗附近是否有地雷
int FindDiLei(char cMap[12][5], int probabilityTable[25][14])
{
	int k = 0;
	if (probabilityTable[1][11] > 9000)//敌方军旗坐标为（0，1）
	{
		if (cMap[1][0] == '0' || (cMap[1][0] == 'X' && Judge(1, 0, 9, probabilityTable) > 5000))
		{
			if (cMap[1][1] == '0' || (cMap[1][1] == 'X' && Judge(1, 1, 9, probabilityTable) > 5000))
				k = 1;
			if (cMap[0][0] == '0' || (cMap[0][0] == 'X' && Judge(0, 0, 9, probabilityTable) > 5000))
				k = 1;
		}
		if ((cMap[1][4] == '0' || (cMap[1][4] == 'X' && Judge(1, 4, 9, probabilityTable) > 5000)) && (cMap[1][3] == '0' || (cMap[1][3] == 'X' && Judge(1, 3, 9, probabilityTable) > 5000)) && (cMap[1][2] == '0' || (cMap[1][2] == 'X' && Judge(1, 2, 9, probabilityTable) > 5000)) && (cMap[1][1] == '0' || (cMap[1][1] == 'X' && Judge(1, 1, 9, probabilityTable) > 5000)))
			k = 1;
	}
	else if (probabilityTable[3][11] > 9000)//敌方军旗坐标为（0，3）
	{
		if (cMap[1][4] == '0' || (cMap[1][4] == 'X' && Judge(1, 4, 9, probabilityTable) > 5000))
		{
			if (cMap[1][3] == '0' || (cMap[1][3] == 'X' && Judge(1, 3, 9, probabilityTable) > 5000))
				k = 1;
			if (cMap[0][4] == '0' || (cMap[0][4] == 'X' && Judge(0, 4, 9, probabilityTable) > 5000))
				k = 1;
		}
		if ((cMap[1][0] == '0' || (cMap[1][0] == 'X' && Judge(1, 0, 9, probabilityTable) > 5000)) && (cMap[1][1] == '0' || (cMap[1][1] == 'X' && Judge(1, 1, 9, probabilityTable) > 5000)) && (cMap[1][2] == '0' || (cMap[1][2] == 'X' && Judge(1, 2, 9, probabilityTable) > 5000)) && (cMap[1][3] == '0' || (cMap[1][3] == 'X' && Judge(1, 3, 9, probabilityTable) > 5000)))
			k = 1;
	}
	return k;
}
//守护军旗
int DefendFlag(char cMap[12][5], int i0, int j0, int i1, int j1,int probabilityTable[25][14])
{
	int i = 10, j,k, Score = 10000000;
	char ChessRank[25];
	//修改于2025.7.21
	if (cMap[11][1] == 'l')
	{
		j = 1;
		k = 0;
	}
	else
	{
		j = 3;
		k = 4;
	}
	//判断敌方棋子在(10,0)(10,1)(10,3)(10,4)
	if ((IsOppChess(cMap, i, j)) && i == i1 && j == j1 || (IsOppChess(cMap, i, 2) && i1 == i && j1 == 2)||(IsOppChess(cMap, i, k) && i1 == i && j1 == k))
	{
		MychessSort(cMap, ChessRank);
		
		int prob = -1;
		int index = -1;
		for (int pos= 0;pos < 11;++pos)
		{
			int tmp=Judge(i, j, pos, probabilityTable);
			if (tmp > prob)
			{
				prob = tmp;
				index = pos;
			}
		}

		char enemy = 'a' + index;
		//让我方第一时间能够到达并且棋力比敌方棋子大的棋子上
		for (int k = 0; k < NumChess(cMap); k++)
		{
			if (cMap[i0][j0] == ChessRank[k])
			{
				if (cMap[i0][j0]>=enemy)
				return Score - k;
			}
			//加入了对于炸弹防守旗帜的特判
			if (k == NumChess(cMap) - 1 && cMap[i0][j0] == 'k')
			{
				return Score*10;
			}
		}
	}
	return 0;
}
//守护两边
int DefendSide(int side, int i0, int j0, int i1, int j1, char cMap[12][5],int probabilityTable[25][14]) {
	int i = 6, j, Score = 0;
	char ChessRanking[25];
	int allmove[200][2];

	if (side == 'L') { // 守护左侧
		j = 0;
		Score = 20000;
	}
	else if (side == 'R') { // 守护右侧
		j = 4;
		Score = 50000;
	}
	else {
		return 0; // 无效的侧翼
	}

	if (cMap[7][1] == 'k' || (side == 'L' && cMap[7][0] == 'k') || (side == 'R' && cMap[7][3] == 'k')) {
		if (i0 == i && j0 == j) {
			return -50000;
		}
		if (cMap[i][j] == '0' && i1 == i && j1 == j) {
			MychessSort(cMap, ChessRanking);
			for (int k = 0; k < NumChess(cMap); k++) {
				if (cMap[i0][j0] == ChessRanking[k]) {
					return Score - k;
				}
			}
		}
	}
	else {
		//动态改变棋盘分
		SituationEvaluation(cMap, probabilityTable);
		//对关键位置进行棋力判断，看是否需要进行回防
		MychessSort(cMap, ChessRanking);
		//军旗在右边
		int Rsum = 0;
		if (cMap[11][3] == 'l')
		{
			//add by kc:防止敌方工兵飞雷神
			for (int u = 0; u < 12; u++) {
				for (int v = 0; v < 5; v++) {
					if (Judge(i, j, 8, probabilityTable) > 5000 && IsRailway(u, v)) {
						int k = OppSapperMove(u, v, cMap, allmove, probabilityTable);
						for (int w = 0; w < k; w++) {
							if (allmove[w][0] == 10 && allmove[w][1] == 3) {

								if (i1 == 10 && j1 == 4)
								{
									Score += 7500;
								}

								if ((i1 == 8 || i1 == 9) && j1 == 4)
								{
									Score += 5000;
								}

								if (i1 == 10 && j1 == 2)
								{
									Score += 4500;
								}
							}
						}
					}
				}
			}

			// 添加敌方密度评估（动态调整阈值）
			int enemyDensity = evaluateEnemyDensity(9, 3, cMap);  // 假设调用现有函数，评估右侧中心密度
			int dynamicThreshold = 4000 + enemyDensity * 300;  // 动态阈值：敌方威胁越大，越易触发回防

			for (int u = 6; u < 11; u++)  // 扩展到u=6~10，包括前线
			{
				for (int v = 2; v < 5; v++)
				{
					if (cMap[u][v] >= 'a' && cMap[u][v] < 'k')
						Rsum += (13 - (cMap[u][v] - 'a')) * MyScore[u][v];  // 修复：用cMap[u][v]计算价值
					if (cMap[u][v] == 'k')
					{
						if (u == 8 && (v == 0 || v == 2))
						{
							Rsum += (13 - (cMap[u][v] - 'a')) * MyScore[u][v] * 3;  // 修复：用cMap[u][v]
						}
						else {
							Rsum += (13 - (cMap[u][v] - 'a')) * MyScore[u][v] * 2;  // 修复：用cMap[u][v]
						}
					}
				}
			}
			//需要回防
			if (Rsum <= dynamicThreshold)  // 使用动态阈值
			{
				if (i1 == 9 && j1 == 3)
				{
					Score += 6000;
				}
				if (i1 == 10 && (j1 == 2 || j1 == 4))
				{
					Score += 7500;
				}
				if (i1 == 10 && j1 == 3)
				{
					Score += 10000;
				}
				if ((i1 == 8 || i1 == 9) && j1 == 4)
				{
					Score += 5000;
				}
			}
		}
		//军旗在左边
		if (cMap[11][1] == 'l')
		{

			//add by kc:防止敌方工兵飞雷神
			for (int u = 0; u < 12; u++) {
				for (int v = 0; v < 5; v++) {
					if (Judge(i, j, 8, probabilityTable) > 5000 && IsRailway(u, v)) {
						int k = OppSapperMove(u, v, cMap, allmove, probabilityTable);
						for (int w = 0; w < k; w++) {
							if (allmove[w][0] == 10 && allmove[w][1] == 1) {

								if (i1 == 10 && j1 == 0)
								{
									Score += 7500;
								}

								if ((i1 == 8 || i1 == 9) && j1 == 0)
								{
									Score += 5000;
								}

								if (i1 == 10 && j1 == 2)
								{
									Score += 4500;
								}
							}
						}
					}
				}
			}


			// 类似右侧，添加动态阈值
			int enemyDensity = evaluateEnemyDensity(9, 1, cMap);  // 评估左侧中心密度
			int dynamicThreshold = 4000 + enemyDensity * 300;

			for (int u = 6; u < 11; u++)  // 扩展遍历
			{
				for (int v = 0; v < 3; v++)
				{
					if (cMap[u][v] >= 'a' && cMap[u][v] < 'k')
						Rsum += (13 - (cMap[u][v] - 'a')) * MyScore[u][v];  // 修复价值计算
					if (cMap[u][v] == 'k')
					{
						if (u == 8 && (v == 4 || v == 2))
						{
							Rsum += (13 - (cMap[u][v] - 'a')) * MyScore[u][v] * 3;  // 修复
						}
						else {
							Rsum += (13 - (cMap[u][v] - 'a')) * MyScore[u][v] * 2;  // 修复
						}
					}
				}
			}
			if (Rsum <= dynamicThreshold)
			{
				if (i1 == 9 && j1 == 1)
				{
					Score += 6000;
				}
				if (i1 == 10 && (j1 == 0 || j1 == 2))
				{
					Score += 7500;
				}
				if (i1 == 10 && j1 == 1)
				{
					Score += 10000;
				}
				if ((i1 == 8 || i1 == 9) && j1 == 0)
				{
					Score += 5000;
				}

			}
		}
	}
	return Score;  // 修复：返回计算后的Score
}
//31步判负 迫于31步的主动攻击
int AttackFor31(char cMap[12][5], int i0, int j0, int i1, int j1)
{
	// 检查是否在特定步数内
	if (Ina_step[0] == 2 && Ina_step[1] > 15)
	{
		if (i0 == 7 && j0 == 0 && cMap[i0][j0] != 'k' && i1 > 7 && j1 == 0)
			return 50000;
		if (IsMyChess(cMap, 6, 0))
			if (cMap[i0][j0] == 'k' && j1 == 0 && i1 == 7 && cMap[7][0] != 'X')
				return 50000;
		if (i0 == 6 && j0 == 0)
		{
			bool Flag = 0;
			for (int i = 8; i > 6; i--)
				if (cMap[i][0] == 'k')
				{
					Flag = 1;
					break;
				}
			if (Flag)
			{
				if (IsOppChess(cMap, i1, j1) && j1 == 0)
					return 80000;
			}
		}
	}
	return 0;
}
// 评估中路铁轨攻击
//kc：下面的算法讨论了在轨道中左中测的情况，没有考虑右中测的情况，这两边应该一样吧？？
//kc：核心策略：当（4,1）(4,3)行营都为空的时候，奖励我方棋子从(6,2)到(5,2)；奖励从(5,2)到(5,1)；奖励从(5,1)到(5,0)
int evaluateMiddleRailAttack(char cMap[12][5], int i1, int j1, int& teshu) {
	int step0 = 0;
	//kc：疑问：step0的作用是什么？？
	int score = 0;
	//kc：下面的算法讨论了在轨道中左中测的情况，没有考虑右中测的情况，这两边应该一样吧？？
	int remain_enemy = 0;
	int remain = 0;
	
	for (int e1 = 0;e1 < 12;++e1)
	{
		for (int e2 = 0;e2 < 5;++e2)
		{
			if (cMap[e1][e2] >='a'&&cMap[e1][e2]<='l')
			{
				remain++;
			}
			if (cMap[e1][e2] == 'X'||cMap[e1][e2]=='L')
			{
				remain_enemy++;
			}
		}
	}
	
	//避免后期还试图发动铁道进攻策略，影响军旗保护的情况（司令死守一营）
	if (remain + remain_enemy < 20)
	{
		if (IsFilledCamp(cMap, 4, 1) == 0 && IsFilledCamp(cMap, 4, 3) == 0) {
			if (IsMyChess(cMap, 6, 2) == 1 && i1 == 5 && j1 == 2) {
				score += 100000;
				step0++;
			}
		}
		if (IsMyChess(cMap, 5, 2) == 1) {
			if (IsOppChess(cMap, 5, 1) == 1 && i1 == 5 && j1 == 1) {
				score += 50000;
			}
		}

		if (IsMyChess(cMap, 5, 1) == 1) {
			if (IsOppChess(cMap, 5, 0) == 1 && i1 == 5 && j1 == 0) {
				score += 50000;
			}
		}
	}
	teshu += score;
	return score;
}
//炸弹评估主动进攻策略
// kc：主要策略如下：
// 1.主动进攻策略：在优势局（我方领先>=6子）时，强制双弹离开安全区（行营），高额奖励（5000）攻击敌方司令/军长；鼓励非行营炸弹主动拦截高价值目标（5000）
// 2.动态威胁响应：持续跟踪敌方司令/军长位置，奖励炸弹靠近（3000）或紧急拦截（3500）
// 3.军旗防护：检测敌方对我方军旗的直接威胁（9,1位置），触发全局惩罚（-3000），迫使AI优先防守。
// 4.策略终止条件：当敌方可能一步威胁军旗时，函数提前返回 1，终止当前策略（确保防御优先）。
//kc:oppnum1用来保存炸弹强制出行营时敌方的棋子位置
//kc:oppnum2用来保存处理左侧炸弹出行营时敌方棋子的位置
//kc:m是辅助记录敌方棋子的一个变量
//kc：疑问：关于军旗保护的策略，只针对（9，1）这一步的进行保护的逻辑是什么？？有点不理解？？相关修改建议见元宝
int evaluateBombStrategy(char cMap[12][5], int i1, int j1, int probabilityTable[25][14], int& teshu)
{
	int i, j, k, k1;
	int boom = 0; // 炸弹数量
	int oppnum = 0; // 判断炸弹前进的路线的敌方数量
	int oppnum1[10][2], oppnum2[10][2], m = 0;
	int allmove1[200][2], allmove2[200][2];

	// 计算炸弹数量
	for (i = 0; i < 12; i++) {
		for (j = 0; j < 5; j++) {
			if (cMap[i][j] == 'k') {
				boom++;
			}
		}
	}
	// 检查我方是否具有较大优势
	if (NumChess(cMap) - NumOppChess(cMap) >= 6) {
		// 强制炸弹出行营（我方两个炸弹都存在）
		if (cMap[7][3] == 'k' && cMap[7][1] == 'k') {
			for (j = 0; j < 4; j++) {
				if (IsOppChess(cMap, 6, j) == 1) {
					oppnum++;
					oppnum1[m][0] = 6;
					oppnum1[m][1] = j;
					m++;
				}
			}
			//kc:如果敌方仅一个棋子并且是司令或军长时，移动炸弹到该棋子位置
			if (oppnum == 1) {
				//kc:如果对手棋是司令，炸弹主动出击，炸死司令
				if (Judge(oppnum1[0][0], oppnum1[0][1], 0, probabilityTable) >= 6000) {
					if (oppnum1[0][1] <= 2) {
						if (IsMyChess(cMap, 7, 1) == 1 && i1 == oppnum1[0][0] && j1 == oppnum1[0][1]) {
							teshu += 5000;
						}
					}
					else {
						if (IsMyChess(cMap, 7, 3) == 1 && i1 == oppnum1[0][0] && j1 == oppnum1[0][1]) {
							teshu += 5000;
						}
					}
				}

				//kc:如果对手棋是军长，炸弹主动出击，炸死军长
				if (Judge(oppnum1[0][0], oppnum1[0][1], 1, probabilityTable) >= 6000) {
					if (oppnum1[0][1] <= 2) {
						if (IsMyChess(cMap, 7, 1) == 1 && i1 == oppnum1[0][0] && j1 == oppnum1[0][1]) {
							teshu += 5000;
						}
					}
					else {
						if (IsMyChess(cMap, 7, 3) == 1 && i1 == oppnum1[0][0] && j1 == oppnum1[0][1]) {
							teshu += 5000;
						}
					}
				}
			}
			// 处理左侧炸弹出行营逻辑
			m = 0;
			oppnum = 0;
			for (i = 9; i >= 1; i--) {
				if (IsOppChess(cMap, i, 0) == 1) {
					oppnum++;
					oppnum2[m][0] = i;
					oppnum2[m][1] = 0;
					m++;
				}
			}
			k = Oppnextmove(oppnum2[0][0], oppnum2[0][1], cMap, allmove2);
			for (k1 = 0; k1 < k; k1++) {
				//kc:敌方下一步可能会移动到我方军旗的位置，此时return1终止策略，避免军旗暴露
				//kc:疑问：敌方棋子下一步可能移动到我方军旗位置时，直接结束此函数，草率否？？
				if (cMap[allmove2[k1][0]][allmove2[k1][1]] == 'l') {
					return 1;  // 判断对方左侧棋子对我方军旗是否存在着威胁
				}
			}
			if (IsMyChess(cMap, 9, 1) == 1) {
				//kc：当6/7/8行为对方司令的时候，奖励我方棋子向（7,0）移动
				if (Judge(oppnum2[0][0], oppnum2[0][1], 0, probabilityTable) >= 6000) {
					if (oppnum2[0][0] == 6 || oppnum2[0][0] == 7 || oppnum2[0][0] == 8) {
						if (IsMyChess(cMap, 7, 1) == 1 && i1 == oppnum2[0][0] && j1 == 0) {
							teshu += 5000;
						}
					}
					else {
						if (IsMyChess(cMap, 7, 1) == 1 && i1 == 7 && j1 == 0) {
							teshu += 4000;
						}
					}
				}
				//kc：当6/7/8行为对方军长的时候，奖励我方棋子向（7,0）移动
				if (Judge(oppnum2[0][0], oppnum2[0][1], 1, probabilityTable) >= 6000) {
					if (oppnum2[0][0] == 6 || oppnum2[0][0] == 7 || oppnum2[0][0] == 8) {
						if (IsMyChess(cMap, 7, 1) == 1 && i1 == oppnum2[0][0] && j1 == 0) {
							teshu += 5000;
						}
					}
					else {
						if (IsMyChess(cMap, 7, 1) == 1 && i1 == 7 && j1 == 0) {
							teshu += 4000;
						}
					}
				}
			}
			// 处理右侧炸弹出行营逻辑
			m = 0;
			oppnum = 0;
			for (i = 9; i >= 1; i--) {
				if (IsOppChess(cMap, i, 4) == 1) {
					oppnum++;
					oppnum2[m][0] = i;
					oppnum2[m][1] = 4;
					m++;
				}
			}
			k = Oppnextmove(oppnum2[0][0], oppnum2[0][1], cMap, allmove2);
			for (k1 = 0; k1 < k; k1++) {
				if (cMap[allmove2[k1][0]][allmove2[k1][1]] == 'l') {
					return 1;  // 判断对方右侧棋子对我方军旗是否存在着威胁
				}
			}
			if (IsMyChess(cMap, 9, 3) == 1) {
				if (Judge(oppnum2[0][0], oppnum2[0][1], 0, probabilityTable) >= 6000) {
					if (oppnum2[0][0] == 6 || oppnum2[0][0] == 7 || oppnum2[0][0] == 8) {
						if (IsMyChess(cMap, 7, 3) == 1 && i1 == oppnum2[0][0] && j1 == 4) {
							teshu += 5000;
						}
					}
					else {
						if (IsMyChess(cMap, 7, 3) == 1 && i1 == 7 && j1 == 4) {
							teshu += 4000;
						}
					}
				}
				if (Judge(oppnum2[0][0], oppnum2[0][1], 1, probabilityTable) >= 6000) {
					if (oppnum2[0][0] == 6 || oppnum2[0][0] == 7 || oppnum2[0][0] == 8) {
						if (IsMyChess(cMap, 7, 3) == 1 && i1 == oppnum2[0][0] && j1 == 4) {
							teshu += 5000;
						}
					}
					else {
						if (IsMyChess(cMap, 7, 3) == 1 && i1 == 7 && j1 == 4) {
							teshu += 4000;
						}
					}
				}
			}
		}
		// 炸弹主动出击
		//kc:目标：奖励非行营炸弹拦截敌方司令/军长
		if (boom != 0) {  
			for (i = 0; i < 12; i++) {
				for (j = 0; j < 5; j++) {
					if (cMap[i][j] == 'k') { 
						if ((i != 7 && j != 1) && (i != 7 && j != 3) && (i != 8 && j != 2) && (i != 9 && j != 1) && (i != 9 && j != 3)) {
							for (int k = 0; k < 12; k++) {
								for (int l = 0; l < 5; l++) {
									if (IsOppChess(cMap, k, l) == 1) {
										int k1 = Oppnextmove(k, l, cMap, allmove2);
										for (int k2 = 0; k2 < k1; k2++) {
											//kc:敌方的下一步可能撞上炸弹
											if (cMap[allmove2[k2][0]][allmove2[k2][1]] == 'k') {
												if (Judge(k, l, 0, probabilityTable) >= 5000 && i1 == 1 && j1 == l) {
													teshu += 5000;
												}
												if (Judge(k, l, 1, probabilityTable) >= 5000 && i1 == 1 && j1 == l) {
													teshu += 5000;
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
    }
	// 敌方军长司令出现在左右两侧的炸弹跟踪
	//kc:左侧跟踪：炸弹在（7,1）,左侧0列有敌方司令/军长时
	if (IsMyChess(cMap, 7, 1) && cMap[7][1] == 'k' && j1 == 0) {
		for (i = 1; i < 11; i++) {
			if (IsOppChess(cMap, i, 0) == 1 && Judge(i, 0, 0, probabilityTable) > 6000) {
				teshu += 3000;
			}
			if (IsOppChess(cMap, i, 0) == 1 && Judge(i, 0, 1, probabilityTable) > 6000) {
				teshu += 3000;
			}
		}
	}
	//kc:右侧跟踪：炸弹在（7,3）,右侧4列有敌方司令/军长时
	if (IsMyChess(cMap, 7, 3) && cMap[7][3] == 'k' && j1 == 4) {
		for (i = 1; i < 11; i++) {
			if (IsOppChess(cMap, i, 4) == 1 && Judge(i, 4, 0, probabilityTable) > 6000) {
				teshu += 3000;
			}
			if (IsOppChess(cMap, i, 4) == 1 && Judge(i, 4, 1, probabilityTable) > 6000) {
				teshu += 3000;
			}
		}
	}
	//kc:特殊拦截：炸弹在（7,1），第6行有司令/军长，奖励炸弹移动到第六行
	if (IsMyChess(cMap, 7, 1) == 1 && cMap[7][1] == 'k' && i1 == 6) {
		for (j = 0; j < 4; j++) {
			if (IsOppChess(cMap, 6, j) == 1 && Judge(6, 4, 0, probabilityTable) > 6000) {
				teshu += 3500;
			}
			if (IsOppChess(cMap, 6, j) == 1 && Judge(6, 4, 1, probabilityTable) > 6000) {
				teshu += 3500;
			}
		}
	}

	//暂定无用

	//for (i = 0; i < 11; i++) {
	//	for (j = 0; j < 4; j++) {
	//		k = Oppnextmove(i, j, cMap, allmove2);
	//		for (k1 = 0; k1 < k; k1++) {
	//			if (allmove2[k1][0] == 9 && allmove2[k1][1] == 1 && i == 8 && j == 1) {
	//				if (IsMyChess(cMap, 9, 1) == 1) {
	//					for (int i1 = 0; i1 < 11; i1++) {
	//						for (int j1 = 0; j1 < 5; j1++) {
	//							teshu -= 3000;
	//						}
	//					}
	//				}
	//			}
	//		}
	//	}
	//}

	return 0;
}
// 评估司令的战术价值并调整得分
int evaluateCommanderStrategy(char cMap[12][5], int i, int j, int i1, int j1, int& teshu, int probabilityTable[25][14]) {
	char mchess[25];
	MychessSort(cMap, mchess);
	// 1. 司令碰子回营
	// 扩展位置数组，包括(8,4)
	bool isLeftFlag = (cMap[11][1] == 'l');
	int camps[][2] = {
		{7, isLeftFlag ? 1 : 3},  // 1营
		{8, 2},                    // 2营
		{9, isLeftFlag ? 1 : 3},  // 3营
		{8, isLeftFlag ? 0 : 4},  // 新：(8,4)试探起点
		{10, isLeftFlag ? 1 : 3}, // 护旗
		{6, isLeftFlag ? 0 : 4},  // 侧翼
		{5, 2}                     // 中路
	};
	int numCamps = sizeof(camps) / sizeof(camps[0]);
	int threat = ThreatScore(i, j, i1, j1, probabilityTable, cMap);
	//策略合法性
	int allmove[200][2], k = Mynextmove(i, j, cMap, allmove);
	bool isValid = false;
	for (int m = 0; m < k; m++) {
		if (allmove[m][0] == i1 && allmove[m][1] == j1) {
			isValid = true;
			break;
		}
	}
	if (!isValid) {
		teshu -= 10000;  // 惩罚非法
		return 0;
	}
	//司令回营的更改
	if (cMap[i][j] == 'a') {
		//鼓励司令下一步回行营的走法
		for (int c = 0; c < numCamps; c++) {
			int ci = camps[c][0], cj = camps[c][1];
			if (i1 == ci && j1 == cj) {
				int baseScore = 2500 + (c * 400);
				int probSafe = 10000 - Judge(ci, cj, 10, probabilityTable);
				teshu += baseScore + threat + probSafe / 30;
				if (huang1 == 1 || mchess[1] != 'b' || NumChess(cMap) <= 19) teshu += 1500;
			}
		}

		bool isCamp = false;
		for (int c = 0; c < numCamps; c++)
			if (i1 == camps[c][0] && j1 == camps[c][1])
				isCamp = true;

		//惩罚下一步不在行营的走法
		if (!isCamp && threat > 5000)
			teshu -= 4000;

		// 新：从(8,4)鼓励试探
		if (i == 8 && j == (isLeftFlag ? 0 : 4) && threat < 3000 && i1 < 8) {
			teshu += 3500;
			if (cMap[i1][j1] == 'X' && Judge(i1, j1, 10, probabilityTable) < 3000) teshu += 1500;  // 低炸弹机会
		}
	}

	// 对方强攻，吃子，司令回1营
	// 其他原逻辑（强攻、炸弹协助等）
	if (cMap[6][2] == 'X' && Judge(6, 2, 0, probabilityTable) > 5000) {
		if (i == camps[0][0] && j == camps[0][1] && (i1 == 6 && j1 == 2 || i1 == 7 && j1 == 2)) {
			teshu += 5500 + threat / 2;
			huang2 = 1;
		}
	}
	// 司令回2营
	if (cMap[6][2] == 'a') {
		if (i == 6 && j == 2 && i1 == 7 && j1 == 3)
			teshu += 6500;
	}
	// 吃子后，司令落2营
	if (cMap[7][2] == 'X' && cMap[7][3] == 'a' && mchess[1] != 'b') {
		if (i == 7 && j == 3 && i1 == 7 && j1 == 2) {
			teshu += 6500;
			huang2 = 1;
		}
	}
	// 司令落3营
	if (cMap[7][2] == 'a' && huang2 == 1) {
		if (i == 7 && j == 2 && i1 == 8 && j1 == 2)
			teshu += 6500;
	}
	// 司令落2营后，炸弹先行营
	if (cMap[7][3] == '0' && cMap[8][2] == 'a') {
		if (cMap[8][3] == 'k' && i == 8 && j == 3 && i1 == 7 && j1 == 3)
			teshu += 7500;
	}
	// 回2行营
	if ((mchess[1] != 'b' && cMap[7][3] == 'a' && cMap[6][2] != 'X' && cMap[7][2] != 'X') || (cMap[7][3] == 'a' && huang1 == 1) || (NumChess(cMap) <= 19)) {
		if (i == 7 && j == 3 && i1 == 8 && j1 == 2)
			teshu += 6500;
	}
	// 回3行营
	if (cMap[8][2] == 'a') {
		if (i == 8 && j == 2 && i1 == 9 && j1 == 3)
			if (cMap[7][2] == 'X' && cMap[8][4] != 'X' && cMap[9][4] != 'X' && cMap[8][3] != 'X' && cMap[10][4] != 'X' && cMap[10][3] != 'X' && cMap[10][2] != 'X')
				teshu -= 5000;
			else
				teshu += 5000;
	}
	// 不允许其他棋子占据行营
	//要移动的棋子不是司令
	if (cMap[i][j] != 'a')
	{
		if (cMap[6][4] == 'a' || cMap[7][3] == 'a' || cMap[8][2] == 'a') {
			if ((i1 == 7 && j1 == 3) || (i1 == 8 && j1 == 2) || (i1 == 9 && j1 == 3))
				teshu -= 5000;
		}
	}
	if (IsMyChess(cMap, 9, 3) == 1 && i1 == 8 && j1 == 2)
		teshu = teshu - 500;
	if (IsMyChess(cMap, 9, 3) == 1 && i1 == 10 && j1 == 2)
		teshu += 3000;


	// 针对司令死亡后炸弹进入中间行营造成军长无法有效回去的特殊判断
	if (mchess[0] != 'a') {

		if (cMap[7][1] == 'k' && IsMyChess(cMap, 7, 1) == 1 && i1 == 8 && j1 == 2)
			teshu -= 2500;
		if (cMap[7][3] == 'k' && IsMyChess(cMap, 7, 3) == 1 && i1 == 8 && j1 == 2)
			teshu -= 2500;

		//右防御
		if (mchess[0] == 'b' && cMap[9][3] != 'b')
		{
			if (cMap[8][2] == 'k') {
				if (cMap[8][1] == '0') {
					if (IsMyChess(cMap, 8, 2) == 1 && i1 == 8 && j1 == 1)
						teshu += 2500;
				}
				if (cMap[8][3] == '0') {
					if (IsMyChess(cMap, 8, 2) == 1 && i1 == 8 && j1 == 3)
						teshu += 2800;
				}
			}
		}
	}
	return 0; 
}

int evaluateArmyChiefStrategy(char cMap[12][5], int i, int j, int i1, int j1, int& teshu, int probabilityTable[25][14]) {
	if (cMap[i][j] == 'b') {
		int threat = ThreatScore(i, j, i1, j1, probabilityTable, cMap);
		int allmove[200][2], k = Mynextmove(i, j, cMap, allmove);
		bool isValid = false;
		for (int m = 0; m < k; m++) {
			if (allmove[m][0] == i1 && allmove[m][1] == j1) {
				isValid = true;
				break;
			}
		}
		if (!isValid) {
			teshu -= 10000;
			return 0;
		}
		// 防送子
		bool nearAlly = false;
		for (int dx = -1; dx <= 1; dx++) for (int dy = -1; dy <= 1; dy++) {
			int ni = i1 + dx, nj = j1 + dy;
			if (ni >= 0 && ni < 12 && nj >= 0 && nj < 5 && (cMap[ni][nj] == 'k')) nearAlly = true;
		}
		if (threat > 5000 && !nearAlly) teshu -= 4000;  // 惩罚高威胁孤立
		// 协同攻击
		int synergyBonus = 0;
		if (nearAlly && cMap[i1][j1] == 'X' && Judge(i1, j1, 0, probabilityTable) > 5000) synergyBonus += 3500;  // 近盟友+敌大子
		teshu += synergyBonus;
		// 加强权重
		if (nearAlly) teshu += 4000;
		// 封堵/前进
		if (threat < 4000 && i1 < i) teshu += 3500;
		if (i1 == 6 && j1 == 2) teshu += 2000;
		if (threat > 4000 && i1 > i) teshu += 3000;
	}

	bool nearBig = false;
	for (int di = -1; di <= 1; di++) for (int dj = -1; dj <= 1; dj++) {
		int ni = i + di, nj = j + dj;
		if (ni >= 0 && ni < 12 && nj >= 0 && nj < 5 && (cMap[ni][nj] == 'c' || cMap[ni][nj] == 'k')) nearBig = true;
	}
	if (nearBig && cMap[i][j] == 'b') teshu += 2000;

	return 0;
}

// 师长、炸弹、旅长的协同攻击策略
int evaluateCoordinatedStrategy(char cMap[12][5], int i, int j, int i1, int j1, int& teshu, int probabilityTable[25][14]) {
	// 移除下一步模拟，聚焦当前移动评估
	// 炸弹跟随师长：检查当前移动后是否靠近师长当前位置
	if (cMap[i][j] == 'k') {
		for (int dx = 0; dx < 12; dx++)
			for (int dy = 0; dy < 5; dy++)
				if (cMap[dx][dy] == 'c') {
					int dist = abs(i1 - dx) + abs(j1 - dy);
					if (dist <= 2 && cMap[i1][j1] == '0')
						teshu += 2000;  // 当前移动接近师长加分
					if ((abs(i1 - dx) == 0 || abs(j1 - dy) == 0) && cMap[i1][j1] == '0') {
						teshu += 1000;
					}
				}
	}
	// 师长高风险移动时鼓励炸弹支持：如果师长移动到高威胁，检查是否有炸弹附近
	if (cMap[i][j] == 'c' && cMap[i1][j1] == 'X' && ThreatScore(i, j, i1, j1, probabilityTable, cMap) < -3000) {
		bool hasBombNearby = false;
		int dx[] = { -1,1,0,0 };
		int dy[] = { 0,0,-1,1 };
		for (int d = 0; d < 4; d++) {
			int ni = i1 + dx[d], nj = j1 + dy[d];
			if (ni >= 0 && ni < 12 && nj >= 0 && nj < 5 && cMap[ni][nj] == 'k')
				hasBombNearby = true;
		}
		if (hasBombNearby) teshu += 3000;  // 当前局面有炸弹支持加分
	}
	// 师长对死时旅长补位：检查当前移动后，旅长是否能覆盖原位（简化位置检查）
	if (cMap[i][j] == 'c' && cMap[i1][j1] == 'X' && ThreatScore(i, j, i1, j1, probabilityTable, cMap) == 0) {
		bool hasBrigadeSupport = false;
		for (int dx = 0; dx < 12; dx++)
			for (int dy = 0; dy < 5; dy++)
				if (cMap[dx][dy] == 'd') {
					int distToPos = abs(dx - i) + abs(dy - j);
					if (distToPos <= 1) hasBrigadeSupport = true;  // 旅长靠近原位
				}
		if (hasBrigadeSupport) teshu += 4000;

		// 炸弹判断进攻：基于当前移动的威胁
		bool hasBombSupport = false;
		for (int dx = 0; dx < 12; dx++)
			for (int dy = 0; dy < 5; dy++)
				if (cMap[dx][dy] == 'k') {
					int distToPos = abs(dx - i) + abs(dy - j);
					if (distToPos <= 1) hasBombSupport = true;  // 炸弹靠近原位
				}
		if (hasBombSupport) teshu += 2500;    //kc：分值待测试
	}
	
	return 0;
}

//*****************************
int RailwayDistance(int sx, int sy, int tx, int ty, char cMap[12][5]) {
	bool visited[12][5] = { 0 };
	queue<pair<int, int>> q;
	q.push({ sx, sy });
	visited[sx][sy] = true;
	int dist = 0;
	int dx[4] = { -1,1,0,0 }, dy[4] = { 0,0,-1,1 };
	while (!q.empty()) {
		int sz = q.size();
		while (sz--) {
            // Replace the problematic line with the following code  
            auto front = q.front();  
            int x = front.first;  
            int y = front.second;
			q.pop();
			if (x == tx && y == ty) return dist;
			for (int d = 0; d < 4; d++) {
				int nx = x + dx[d], ny = y + dy[d];
				if (nx >= 0 && nx < 12 && ny >= 0 && ny < 5 &&
					!visited[nx][ny] && IsRailway(nx, ny) &&
					(cMap[nx][ny] == '0' || cMap[nx][ny] == 'j' || cMap[nx][ny] == 'X')) {
					visited[nx][ny] = true;
					q.push({ nx, ny });
				}
			}
		}
		dist++;
	}
	return 100; // 不可达
}

//*****************************
int flexibilityOfSapper(int i, int j, int i1, int j1,char cMap[12][5], int probabilityTable[25][14])
{
	int score = 0;
	// 1. 铁路突进加分
	int minDistToCamp = 100, minDistToMine = 100;
	for (int x = 0; x < 12; x++) {
		for (int y = 0; y < 5; y++) {
			// 敌方大本营
			if (IsBaseCamp(x, y) && cMap[x][y] != '0') {
				int dist = RailwayDistance(i, j, x, y, cMap); 
				if (dist < minDistToCamp) minDistToCamp = dist;
			}
			// 敌方地雷
			if (cMap[x][y] == 'j' || (cMap[x][y] == 'X' && Judge(x, y, 9, probabilityTable) > 8000)) {
				int dist = RailwayDistance(i, j, x, y, cMap);
				if (dist < minDistToMine) minDistToMine = dist;
			}
		}
	}
	if (minDistToCamp < 5) score += (10 - minDistToCamp) * 500;
	if (minDistToMine < 5) score += (10 - minDistToMine) * 1000;

	// 2. 排雷加分
	int dx[8] = { -1,1,0,0,-1,-1,1,1 }, dy[8] = { 0,0,-1,1,-1,1,-1,1 };
	for (int d = 0; d < 8; d++) {
		int ni = i + dx[d], nj = j + dy[d];
		if (ni >= 0 && ni < 12 && nj >= 0 && nj < 5 &&
			(cMap[ni][nj] == 'j' || (cMap[ni][nj] == 'X' && Judge(ni, nj, 9, probabilityTable) > 8000))) {
			score += 3000;
		}
	}

	// 3. 残局保留加分
	if (NumChess(cMap) < 6) score += 2000;

	// 4. 威胁区域加分
	int enemyDensity = evaluateEnemyDensity(i, j, cMap);
	if (enemyDensity >= 2) score += enemyDensity * 300;

	return score;
}



//移动的总体分数
//kc：评估所有可行路径中的最优路径
int EvaluateAll(int i, int j, int i1, int j1, int probabilityTable[25][14], char cMap[12][5])
{
	int zha = 0;
	char mchess[25];
	int score = 0, weixief = 0, qipan = 0, jweixief = 0, sanyif = 0, teshu = 0, score1 = 0;		//kc：各种评分
	bool sanyi1 = false, sanyi2 = false, sanyi3 = false;
	char cmap[12][5], cmap1[12][5];
	int k, k1, k2, k3, i2, j2;
	int allmove1[200][2], allmove2[200][2];
	int x = 0;
	int i3, j3;
	int flag = 0, flag1, flag2 = 0;
	FILE* fp;
	fp = fopen("chess.txt", "a");
	for (i2 = 0; i2 < 12; i2++)
	{
		for (j2 = 0; j2 < 5; j2++)
			cmap[i2][j2] = cMap[i2][j2];
	}
	cmap[i1][j1] = cmap[i][j];
	cmap[i][j] = '0';
	FILE *fp1 = fopen("score.txt", "a");
	//kc:此处锁定敌方的两个大本营，
	//kc:当确定其中一个大本营是军旗的概率为0时，就可以确定另一个大本营一定是军旗（军旗必须放在大本营中）
	if (probabilityTable[1][11] == 0)
		cMap[0][3] = 'L';
	if (probabilityTable[3][11] == 0)
		cMap[0][1] = 'L';

	//    碰军旗   
	//kc：将棋子按大小顺序排序，更新棋盘现有棋子的情况    
	MychessSort(cMap, mchess);

	//kc：避免较大的棋子放入大本营中（大本营中的棋子不可移动=丧失进攻能力）
	if (cMap[i][j] <= 'e' || cMap[i][j] == 'k')//己方的大于营长的棋子，和炸弹不碰己方大本营的棋子
	{
		if (cMap[11][1] == 'l' && i1 == 11 && j1 == 3)
			teshu = teshu - 20000;
		if (cMap[11][3] == 'l' && i1 == 11 && j1 == 1)
			teshu = teshu - 20000;
	}
	//保护军旗
	//kc："X"代表敌方的棋子，当军旗周围有敌方棋子时，主动进攻
	if (cMap[11][1] == 'l')
	{
		//kc:敌方在(10,1),我方攻击(10,1)
		if (cMap[10][1] == 'X' && i1 == 10 && j1 == 1)
			teshu = teshu + (13 - (cMap[i][j] - 'a')) * 500;
		//kc:敌方在(10,0),并且(11,0)为空，我方攻击(10,1)
		if (cMap[10][0] == 'X' && cMap[11][0] == '0' && i1 == 10 && j1 == 0)
			teshu = teshu + (13 - (cMap[i][j] - 'a')) * 500;
		//kc:敌方工兵大概率在(10,0)并且我方地雷在(11,0)
		//kc:疑问：这里没有明确i1，j1等于几，即没有明确增加下一步具体往哪里走的特殊分，也就是不管下一步去哪，在这种情况下都加分，但是这样也解决不了这个问题啊？？能实质保护到军旗吗？是否合理？
		if (cMap[10][0] == 'X' && cMap[11][0] == 'j' && Judge(10, 0, 8, probabilityTable) > 6000)
		{
			if (i1 == 10 && j1 == 0)
			{
				teshu = teshu + (13 - (cMap[i][j] - 'a')) * 500;
			}
		}
			
	}
	if (cMap[11][3] == 'l')
	{
		if (cMap[10][3] == 'X' && i1 == 10 && j1 == 3)
			teshu = teshu + (13 - (cMap[i][j] - 'a')) * 500;
		if (cMap[10][4] == 'X' && cMap[11][4] == '0' && i1 == 10 && j1 == 4)
			teshu = teshu + (13 - (cMap[i][j] - 'a')) * 500;
		if (cMap[10][4] == 'X' && cMap[11][4] == 'j' && Judge(10, 4, 8, probabilityTable) > 6000)
		{
			if (i1 == 10 && j1 == 4)
			{
				teshu = teshu + (13 - (cMap[i][j] - 'a')) * 500;
			}//kc：这里8代表是工兵吗？这个Judge函数的具体用法是？这一步的保护策略是什么，地方的工兵在我方地雷前面了，我们要干什么?
			//我在2025年7.18日把寇灿写的这个注释问题改了，改的有问题记得找他，他联系不到的话就是我儿
		}
			
	}
	//kc：疑问：地图中间，大本营相邻的位置(10,2)不用讨论吗？这个位置是否需要添加保护策略？？
	int step0 = 0;
	//kc：疑问：step有什么用？？

	//kc:当敌方行营为空时，铁轨中路的棋子主动出击
	evaluateMiddleRailAttack(cMap, i1, j1, teshu);//位于中路铁轨的棋子

    //当我方大于团长的棋子在对面行营的时候
	if ((IsMyChess(cMap, 4, 1) == 1 && cMap[4][1] < 'e') || (IsMyChess(cMap, 4, 3) == 1 && cMap[4][3] < 'e'))
	{
		for (i1 = 3; i1 < 6; i1++)
			for (j1 = 0; j1 < 5; j1++)
				teshu = teshu - 500;
	}
	//kc:此处不需要添加一个前提条件，如cMap[i][j]=='k',操作，在函数内部有明确当前棋子为k的判断条件
	evaluateBombStrategy(cMap, i1, j1, probabilityTable, teshu);//炸弹评估
	
	if (IsOppChess(cMap, 10, 0) == 1 && cMap[11][0] == '0' && IsMyChess(cMap, 9, 1) == 1 && i1 == 10 && j1 == 0)
	{
		for (i = 1; i < 10; i++)
			if (IsOppChess(cMap, i, 4) && Judge(i, 4, 10, probabilityTable) < 3000)
				teshu = teshu + 3500;
	}
		
	if (IsOppChess(cMap, 10, 4) == 1 && cMap[11][4] == '0' && IsMyChess(cMap, 9, 3) == 1 && i1 == 10 && j1 == 4)
	{
		for (i = 1; i < 10; i++)
			if (IsOppChess(cMap, i, 4) && Judge(i, 4, 10, probabilityTable) < 3000)
				teshu = teshu + 3500;
	}
	//敌方军旗暴露的进攻  
	if (NumOppChess(cMap) <= 10)
	{
		if (cMap[0][1] == 'L')
		{
			k = Mynextmove(i1, j1, cMap, allmove1);
			for (k1 = 0; k1 < k; k++)
			{
				if (allmove1[k][0] == 1 && allmove1[k][1] == 1)
					teshu = teshu + 20000;
				if (allmove1[k][0] == 0 && allmove1[k][1] == 1)
					teshu = teshu + 30000;
			}
		}
		if (cMap[0][3] == 'L')
		{

			k = Mynextmove(i1, j1, cMap, allmove1);
			for (k1 = 0; k1 < k; k++)
			{
				if (allmove1[k][0] == 1 && allmove1[k][1] == 3)
					teshu = teshu + 20000;
				if (allmove1[k][0] == 0 && allmove1[k][1] == 3)
					teshu = teshu + 30000;
			}
		}

	}

	if ((cMap[10][0] == 'a' && cMap[11][0] == '0' && i1 == 11)||(j1 == 0 && cMap[11][0] == '0'))
		teshu = teshu - 8000;
	if ((cMap[10][4] == 'b' && cMap[11][4] == '0' && i1 == 11)||(j1 == 4 && cMap[11][0] == '0'))
		teshu = teshu - 8000;
	if ((cMap[10][0] == 'b' && cMap[11][0] == '0' && i1 == 11)||( j1 == 0 && cMap[11][0] == '0'))
		teshu = teshu - 8000;
	if ((cMap[10][4] == 'a' && cMap[11][4] == '0' && i1 == 11)|| (j1 == 4 && cMap[11][0] == '0'))
		teshu = teshu - 8000;
	//司令碰子回营
	evaluateCommanderStrategy(cMap, i, j, i1, j1, teshu,probabilityTable);
	
	//我方防守行营的子被对了之后，当对方有可以进攻的子，另一个行营的大子会占据最后一排
	if (cMap[9][3] == '0' && mchess[0] != 'a')
	{
		int flag = 0;
		int i2 = 0;
		int j2 = 0;
		for (j = 0; j < 5; j++)
			if (IsOppChess(cMap, 10, j) == 1)
			{
				i2 = 10;
				j2 = j;
				flag = 1;
				break;
			}
		if (flag == 0)
		{
			if (IsMyChess(cMap, 9, 1) == 1 && i1 == 10 && j1 == 2)
				teshu += 30000;
		}
		if (flag == 1)
		{
			if (IsMyChess(cMap, 9, 1) == 1 && i1 == i2 && j1 == j2)
				teshu += 30000;

		}

	}
	
	 //攻击军旗
	//修改于2025.7.21
	 if (NumOppChess(cMap) <= 10)
	{
		if (cMap[0][1] == 'L')
		{
			k = Mynextmove(i1, j1, cMap, allmove1);
			for (k1 = 0; k1 < k; k++)
			{
				if (allmove1[k][0] == 1 && allmove1[k][1] == 1)
					teshu = teshu + 20000;
				if (allmove1[k][0] == 0 && allmove1[k][1] == 1)
					teshu = teshu + 30000;
			}
		}
		if (cMap[0][3] == 'L')
		{

			k = Mynextmove(i1, j1, cMap, allmove1);
			for (k1 = 0; k1 < k; k++)
			{
				if (allmove1[k][0] == 1 && allmove1[k][1] == 3)
					teshu = teshu + 20000;
				if (allmove1[k][0] == 0 && allmove1[k][1] == 3)
					teshu = teshu + 30000;
			}
		}

	}
	 // 强制夺旗 
	if (cMap[0][1] == 'L')
	{
		if (cMap[i1][j1] == '0' && i1 == 0 && (j1 == 0 || j1 == 2))
			teshu += 5000;//走下边要比走铁轨有优势
		else if (i1 == 1 && j1 == 1)
			teshu += 3500;//如果下边有子走右边
		else if (j1 == 0)
			teshu += 2500;//靠近铁轨
	}
	else if (cMap[0][3] == 'L')
	{
		if (cMap[i1][j1] == '0' && i1 == 0 && (j1 == 4 || j1 == 2))
			teshu += 5000;//走下边要比走铁轨有优势
		else if (i1 == 1 && j1 == 3)//修改于2025.7.20
			teshu += 3500;//如果下边有子走右边
		else if (cMap[0][3] == 'L' && j1 == 4)
			teshu += 2500;//靠近铁轨
	}
	//1步夺旗
	if (cMap[i1][j1] == 'L')
		teshu += 100000;

	//我方非前二大的子可以去试探一下行营内是否为军旗
	//kc：Ina_step中的第二位表示距离上次碰子，走了多少步
	if (Ina_step[0] == 2 && Ina_step[1] > 10 && Ina_step[1] <= 18 && NumOppChess(cMap) <= 18)
	{
		int num;
		num = NumChess(cMap);
		if (cMap[i][j] == mchess[num - 1])     //第一步：小子移动至炸弹前
		{
			//kc:一步将我方最小子移动至(6,0)
			if (cMap[7][1] == 'k' && i1 == 6 && j1 == 0 && cMap[6][0] == '0')
				teshu = teshu + 5000;
			//kc:两步（下下步）将我方最小子移动至(6,0)
			k1 = Mynextmove(i1, j1, cMap, allmove1);  //模拟一步无法到达，两步到达
			for (k2 = 0; k2 < k1; k2++)
			{
				if (allmove1[k2][0] == 6 && allmove1[k2][1] == 0 && cMap[6][0] == '0')
					teshu = teshu + 4500;
			}
		}
		int flag = 0;                                     //炸弹出营
		for (i = 7; i <= 11; i++)
			if (IsOppChess(cMap, i, 0) == 1)
				flag = 1;
		if (flag == 0 && cMap[6][0] == mchess[num - 1])
		{
			if (IsMyChess(cMap, 7, 1) == 1 && i1 == 7 && j1 == 0)
				teshu = teshu + 5000;
		}
		if (cMap[6][0] == mchess[num - 1] && cMap[7][0] == 'k')
		{
			if (cMap[1][0] == '0')
				if (IsMyChess(cMap, 6, 0) == 1 && i1 == 1 && j1 == 0)
					teshu = teshu + 5000;
		}
		if (cMap[7][0] == 'k')
			for (i = 1; i < 7; i++)
				if (cMap[i][0] != '0')
				{
					flag = 1;
					break;
				}
		if (flag == 0 && cMap[1][0] == 'X')
			if (IsMyChess(cMap, 7, 0) == 1 && i1 == 1 && j1 == 0)
				teshu = teshu + 5000;


	}

	//攻打敌方军旗
	//敌方军旗暴露的进攻  修改于2025.7.21
	if (NumOppChess(cMap) <= 10)
	{
		if (cMap[0][1] == 'L')
		{
			k = Mynextmove(i1, j1, cMap, allmove1);
			for (k1 = 0; k1 < k; k++)
			{
				if (allmove1[k][0] == 1 && allmove1[k][1] == 1)
					teshu = teshu + 20000;
				if (allmove1[k][0] == 0 && allmove1[k][1] == 1)
					teshu = teshu + 30000;
			}
		}
		if (cMap[0][3] == 'L')
		{

			k = Mynextmove(i1, j1, cMap, allmove1);
			for (k1 = 0; k1 < k; k++)
			{
				if (allmove1[k][0] == 1 && allmove1[k][1] == 3)
					teshu = teshu + 20000;
				if (allmove1[k][0] == 0 && allmove1[k][1] == 3)
					teshu = teshu + 30000;
			}
		}

	}

	//我方最大棋子守护军棋
	if ((cMap[i][j] == 'a' && i >= 8 && j >= 2) || (mchess[0] != 'a'))
	{
		if (cMap[i][j] == mchess[0])
		{
			if (cMap[i1][j1] == 'X' && Judge(i1, j1, 10, probabilityTable) >= 3000)
				teshu = teshu - 5000;
			if (cMap[11][1] == 'l')
			{
				if (cMap[10][2] == mchess[0] || cMap[10][1] == mchess[0] || cMap[10][0] == mchess[0] || cMap[9][2] == mchess[0] || cMap[9][1] == mchess[0] || cMap[9][0] == mchess[0] || cMap[8][0] == mchess[0] || cMap[8][1] == mchess[0])
					flag2 = 1;		//判断己方棋子是否在可以保护军棋的位置//修改于2025.7.21
				if (flag2 == 1)
				{
					if (i1 == 10 && j1 == 2 && cMap[i1][j1] == 'X')
						teshu = teshu + 5000;
					else if (i1 == 10 && j1 == 1 && cMap[i1][j1] == 'X')
						teshu = teshu + 15000;
					else if ((i1 == 9 || i1 == 8 || i1 == 10) && j1 == 0 && cMap[i1][j1] == 'X')
					{
						for (k1 = i1 - 1; k1 >= 1; k1--)
						{
							if (cMap[k1][j1] == '0')
								continue;
							else if (cMap[k1][j1] == 'X' && Judge(k1, j1, 10, probabilityTable) >= 3000)
							{
								flag = 1;
								break;
							}
							else
								break;
						}
						if (flag == 1)
							teshu = teshu - 5000;
						else
							teshu = teshu + 2000;
						if (cMap[10][0] == 'X')
							teshu = teshu + 5000;
					}
					else if (i1 == 8 && j1 == 1 && cMap[i1][j1] == 'X')
						teshu = teshu + 3500;
					else if (i1 == 9 && j1 == 2 && cMap[i1][j1] == 'X')
						teshu = teshu + 3500;
					else if (i1 == 9 && j1 == 1)
						teshu = teshu + 3000;
					else
						teshu = teshu - 2000;
				}
			}
			if (cMap[11][3] == 'l')
			{
				if (cMap[10][2] == mchess[0] || cMap[10][3] == mchess[0] || cMap[10][4] == mchess[0] || cMap[9][2] == mchess[0] || cMap[9][3] == mchess[0] || cMap[9][4] == mchess[0] || cMap[8][3] == mchess[0] || cMap[8][4] == mchess[0])
					flag2 = 1;
				if (flag2 == 1)//目前最大子在可保护军旗的位置//修改于2025.7.21
				{
					if (i1 == 10 && j1 == 2 && cMap[i1][j1] == 'X')
						teshu = teshu + 5000;
					else if (i1 == 10 && j1 == 3 && cMap[i1][j1] == 'X')
						teshu = teshu + 15000;
					else if (i1 == 9 && j1 == 3)
						teshu = teshu + 3000;
					else if ((i1 == 9 || i1 == 8 || i1 == 10) && j1 == 4 && cMap[i1][j1] == 'X')
					{
						for (k1 = i1 - 1; k1 >= 1; k1--)
						{
							if (cMap[k1][j1] == '0')
								continue;
							else if (cMap[k1][j1] == 'X' && Judge(k1, j1, 10, probabilityTable) >= 3000)
							{
								flag = 1;
								break;
							}
							else
								break;
						}
						if (flag == 1)
							teshu = teshu - 5000;
						else
							teshu = teshu + 2000;
						if (cMap[10][4] == 'X')
							teshu = teshu + 5000;

					}
					else if (i1 == 8 && j1 == 3 && cMap[i1][j1] == 'X')
						teshu = teshu + 3500;
					else if (i1 == 9 && j1 == 2 && cMap[i1][j1] == 'X')
						teshu = teshu + 3500;
					else
						teshu = teshu - 2000;
				}
			}
		}

		//己方最大棋子不在军旗周围，将棋子走过去
		if (flag2 == 0 && cMap[i][j] == mchess[0])
		{
			sanyi1 = false;
			sanyi2 = false;
			sanyi3 = false;
			//kc：若一步能到达目标位置
			if (cMap[11][1] == 'l')
			{
				//修改于2025.7.21
				if (i1 == 10 && (j1 == 2 || j1 == 1 || j1 == 0))
				{
					teshu = teshu + 6000;
					sanyi1 = true;
				}
				if (i1 == 9 && j1 == 1)
				{
					teshu = teshu + 6000;
					sanyi1 = true;
				}
			}
			if (cMap[11][3] == 'l')
			{
				if (i1 == 10 && (j1 == 2 || j1 == 3 || j1 == 4))
				{
					teshu = teshu + 6000;
					sanyi1 = true;
				}
				if (i1 == 9 && j1 == 3)
				{
					teshu = teshu + 6000;
					sanyi1 = true;
				}
			}
			if (sanyi1 == false)
			{
				//kc：若两步才能到达目标位置
				k1 = Mynextmove(i1, j1, cmap, allmove1);
				for (k2 = 0; k2 < k1; k2++)
				{
					if (cMap[11][1] == 'l')
					{
						if (allmove1[k2][0] == 10 && (allmove1[k2][1] == 2 || allmove1[k2][1] == 1 || allmove1[k2][1] == 0))
						{
							teshu = teshu + 5000;
							sanyi2 = true;
						}
						if (allmove1[k2][0] == 9 && allmove1[k2][1] == 1)
						{
							teshu = teshu + 5000;
							sanyi2 = true;
						}
					}

					if (cMap[11][3] == 'l')
					{
						if (allmove1[k2][0] == 10 && (allmove1[k2][1] == 2 || allmove1[k2][1] == 3 || allmove1[k2][1] == 4))
						{
							teshu = teshu + 5000;
							sanyi2 = true;
						}
						if (allmove1[k2][0] == 9 && allmove1[k2][1] == 3)
						{
							teshu = teshu + 5000;
							sanyi2 = true;
						}
					}
				}

				//kc：若三步才能到达目标位置
				if (sanyi2 == false)
				{
					for (k2 = 0; k2 < k1; k2++)
					{
						cmap[allmove1[k2][0]][allmove1[k2][1]] = cmap[i1][j1];
						cmap[i1][j1] = '0';
						k3 = Mynextmove(allmove1[k2][0], allmove1[k2][1], cmap, allmove2);
						for (int k4 = 0; k4 < k3; k4++)
						{
							if (cMap[11][1] == 'l')
							{
								if (allmove2[k4][0] == 10 && (allmove2[k4][1] == 2 || allmove2[k4][1] == 1 || allmove2[k4][1] == 0))
								{
									teshu = teshu + 4000;
									sanyi2 = true;
								}
								if (allmove2[k4][0] == 9 && allmove2[k4][1] == 1)
								{
									teshu = teshu + 4000;
									sanyi2 = true;
								}
							}
							if (cMap[11][3] == 'l')
							{
								if (allmove2[k4][0] == 10 && (allmove2[k4][1] == 2 || allmove2[k4][1] == 3 || allmove2[k4][1] == 4))
								{
									teshu = teshu + 4000;
									sanyi2 = true;
								}
								if (allmove2[k4][0] == 9 && allmove2[k4][1] == 3)
								{
									teshu = teshu + 4000;
									sanyi2 = true;
								}
							}
							cmap[i1][j1] = cmap[allmove1[k2][0]][allmove1[k2][1]];
							cmap[allmove1[k2][0]][allmove1[k2][1]] = '0';
						}
					}
				}

			}

		}
	}

	//三十一步，炸弹跟随套路
	if (Ina_step[0] == 2 && Ina_step[1] > 12 && Ina_step[1] <= 18)
	{

		//kc：判断棋盘上，己方大于工兵小于旅长的棋子能否在两步之内碰子
		if (cMap[i][j] >= 'e' && cMap[i][j] < 'i')
		{
			k1 = Mynextmove(i1, j1, cmap, allmove1);	//判断棋盘上，己方大于工兵小于旅长的棋子能否在两步之内碰子，
			for (k2 = 0; k2 < k1; k2++)
			{
				if (cmap[allmove1[k2][0]][allmove1[k2][1]] >= 'A' && cmap[allmove1[k2][0]][allmove1[k2][1]] <= 'X')
					//kc：如果我方e到i之间的棋子能在下下步碰子，flag1置为1
					flag = 1;
			}
		}

		//kc：一步就能发生碰子
		if (cMap[i1][j1] >= 'A' && cMap[i1][j1] <= 'X')
		{
			//kc：己方不再行营且小于旅长大于排长的棋子
			if (!IsMoveCamp(i, j) && cMap[i][j] >= 'e' && cMap[i][j] < 'i')//己方不再行营且小于旅长大于排长的棋子。碰子的分值最大
			{
				sanyif = 30000;
				sanyif = sanyif + (cMap[i][j] - 'a') * 10;
				sanyi1 = true;
			}
			//kc：己方最大棋子不参与三十一步
			else if (cMap[i][j] == mchess[0])//己方工兵不参与三十一步，己方最大棋子不参与三十一步
			{
				sanyif = 0;
				sanyi1 = false;
			}
			//kc：工兵的31步策略
			else if (cMap[i][j] == 'i')
			{
				if (FindDiLei(cMap, probabilityTable))//判断工兵是否需要挖雷，不需要则sanyif=0，需要则进行三十一步
				{
					sanyi1 = true;
					sanyif = 40000;   
					//sanyif=sanyif+(cMap[i][j]-'a')*10;
				}
				else
				{
					sanyif = 0;
					sanyi1 = false;
				}
			}
			//kc：己方行营中，威胁较小的棋子（ThreatScore分值为负）的三十一步策略
			else if (IsMoveCamp(i, j) && ThreatScore(i, j, i1, j1, probabilityTable, cMap) < 0)//己方在行营的棋子	cMap[i][j]<'d'
			{
				sanyif = 20000;
				sanyif = sanyif + (cMap[i][j] - 'a') * 10;
				sanyi1 = false;
			}
			//kc：炸弹的31步策略
			else if (cMap[i][j] == 'k')//己方在行营小于旅长的棋子	cMap[i][j]<'d'
			{
				sanyif = 20000;
				sanyif = sanyif + (cMap[i][j] - 'a') * 10;
				sanyi1 = false;
			}
			else//己方大于团长的棋子
			{
				sanyi1 = true;
				sanyif = 28000;
				if (Judge(i1, j1, 9, probabilityTable) > 4000)
				{
					sanyif = 20000;
					sanyi1 = false;
				}
				sanyif = sanyif + (cMap[i][j] - 'a') * 10;

			}
			//
		}

		//kc：需两步才能发生碰子
		if (sanyi1 == false)//第二步能碰到子
		{
			k1 = Mynextmove(i1, j1, cmap, allmove1);
			for (k2 = 0; k2 < k1; k2++)
				if (cmap[allmove1[k2][0]][allmove1[k2][1]] >= 'A' && cmap[allmove1[k2][0]][allmove1[k2][1]] <= 'X')
				{
					sanyi2 = true;
					if (cMap[i][j] == mchess[0])//己方工兵不参与三十一步，己方最大棋子不参与三十一步
					{
						sanyif = 0;
						sanyi2 = false;
					}
					else if (cMap[i][j] == 'i')
					{
						if (FindDiLei(cMap, probabilityTable))//判断工兵是否需要挖雷，不需要则，进行。三十一步
						{
							sanyif = 28000;       
							//sanyif=sanyif+(cMap[i][j]-'a')*10;
						}
						else
							sanyif = 0;
					}
					else if (cMap[i][j] == 'k')
					{
						sanyif = 15000;
						sanyif = sanyif + (cMap[i][j] - 'a') * 10;
					}
					else if (cMap[i][j] >= 'e' && cMap[i][j] < 'i')
					{
						sanyif = 25000;
						sanyif = sanyif + (cMap[i][j] - 'a') * 10;
					}
					else//己方大于团长的棋子
					{
						sanyif = 23000;
						if (Judge(allmove1[k2][0], allmove1[k2][1], 9, probabilityTable) > 4000)
						{
							sanyif = 15000;
							sanyi2 = false;
						}
						sanyif = sanyif + (cMap[i][j] - 'a') * 10;
					}

				}
			if (sanyi2 == false && flag == 0)				//第三步能碰子
			{
				for (k2 = 0; k2 < k1; k2++)
				{
					cmap[allmove1[k2][0]][allmove1[k2][1]] = cmap[i1][j1];
					cmap[i1][j1] = '0';
					k3 = Mynextmove(allmove1[k2][0], allmove1[k2][1], cmap, allmove2);
					for (int k4 = 0; k4 < k3; k4++)
						if (cmap[allmove2[k4][0]][allmove2[k4][1]] >= 'A' && cmap[allmove2[k4][0]][allmove2[k4][1]] <= 'X')
						{
							if (cMap[i][j] >= 'e' && cMap[i][j] < 'i')
							{
								sanyif = 20000;
								sanyif = sanyif + (cMap[i][j] - 'a') * 10;
							}
							else if (cMap[i][j] == mchess[0])
								sanyif = 0;
							else if (cMap[i][j] == 'i')
							{
								if (FindDiLei(cMap, probabilityTable))//判断工兵是否需要挖雷，不需要则进行。三十一步
								{
									sanyif = 22000;                
									sanyif = sanyif + (cMap[i][j] - 'a') * 10;
								}
								else
									sanyif = 0;
							}
							else
							{
								sanyif = 13000;
								sanyif = sanyif + (cMap[i][j] - 'a') * 10;
							}
							sanyi3 = true;

						}
					cmap[i1][j1] = cmap[allmove1[k2][0]][allmove1[k2][1]];
					cmap[allmove1[k2][0]][allmove1[k2][1]] = '0';
				}
			}
		}

		if (NumChess(cMap) < 8 && NumOppChess(cMap) < 8)
			if (cMap[i][j] == 'k')
				sanyif = sanyif + 20000;
		score1 = sanyif + teshu;

	}
	if (Ina_step[0] == 2 && Ina_step[1] > 18)
	{
		k1 = Mynextmove(i1, j1, cmap, allmove1);
		for (k2 = 0; k2 < k1; k2++)
		{
			if ((allmove1[k2][1] == 0 || allmove1[k2][1] == 4) && (allmove1[k2][0] > 0 && allmove1[k2][0] < 11))
				sanyif = 25000;
		}
		if (i1 > 0 && i1 < 11 && (j1 == 0 || j1 == 4))
			sanyif = 35000;
		if ((j == 0 || j == 4) && (i > 0 && i < 11))
		{
			if (i1 == 1 && (j1 == 0 || j1 == 4))
				sanyif = 45000;
		}

		if (cMap[i1][j1] == 'X')
		{
			sanyif = 60000;
			if (Judge(i1, j1, 9, probabilityTable) > 3000)
				sanyif = sanyif - 10000;
		}
		if (((i1 == 1 && (j1 == 1 || j1 == 3)) || (i1 == 0 && (j1 == 0 || j1 == 4))) && Judge(i1, j1, 9, probabilityTable) < 50)
			sanyif = 55000;
		if (cMap[i][j] == 'k')
			sanyif = sanyif - 1000;
		if ((Judge(1, 1, 9, probabilityTable) < 50 || Judge(0, 0, 9, probabilityTable) < 50) && j1 == 0)
			sanyif = sanyif + 500;
		if ((Judge(1, 3, 9, probabilityTable) < 50 || Judge(0, 4, 9, probabilityTable) < 50) && j1 == 4)
			sanyif = sanyif + 500;
		if (cMap[0][1] == 'L' && i1 == 1 && j1 == 1)
			sanyif = sanyif + 2000;
		if (cMap[0][3] == 'L' && i1 == 1 && j1 == 3)
			sanyif = sanyif + 2000;
		if (cMap[i][j] > mchess[0] && cMap[i][j] < 'j')
			sanyif = sanyif + (cMap[i][j] - 'a') * 10;
		if (NumChess(cMap) < 8 && NumOppChess(cMap) < 8)
			if (cMap[i][j] == 'k')
				sanyif = sanyif + 20000;
		if (Ina_step[1] > 28)
		score1 = sanyif + teshu;
	}
	if (Ina_step[0] == 1 && Ina_step[1] > 12) //敌方的三十一步进行躲闪
	{
		if (cMap[i][j] != mchess[0] && cMap[i1][j1] != 'X')
		{
			for (int m = 0; m < 12; m++)
			{
				for (int n = 0; n < 5; n++)
				{
					if (Judge(m, n, 9, probabilityTable) < 5000)
					{
						k1 = Oppnextmove(m, n, cMap, allmove1);
						for (k2 = 0; k2 < k1; k2++)
						{
							if (allmove1[k2][0] == i && allmove1[k2][1] == j)
								sanyi1 = true;
						}
					}
				}
			}
			for (int m = 0; m < 12; m++)
			{
				for (int n = 0; n < 5; n++)
				{
					if (Judge(m, n, 9, probabilityTable) < 5000)
					{
						k1 = Oppnextmove(m, n, cmap, allmove1);
						for (k2 = 0; k2 < k1; k2++)
						{
							if (allmove1[k2][0] == i1 && allmove1[k2][1] == j1)
								sanyi2 = true;
						}
					}
				}
			}
			if (sanyi1 == false && sanyi2 == false)
			{
				if (IsMoveCamp(i1, j1) == 1)
					sanyif = 4000;
				else
					sanyif = 3000;
			}
		}
	}
	SituationEvaluation(cMap, probabilityTable);    //改变棋盘的分值

	//2.阻止大子碰地雷
	if (cMap[i1][j1] == 'X' && i1 < 2)         
	{
		if (Ina_step[0] == 2 && Ina_step[1] > 12)  //该执行31步
		{
			if (cMap[i][j] < 'e' && Judge(i1, j1, 9, probabilityTable)>4000)
			if ((cMap[i][j] == 'f' || cMap[i][j] == 'g' || cMap[i][j] == 'h') && Judge(i1, j1, 9, probabilityTable) > 4000)
				teshu = teshu - 2000;
		}
		else
		{
			if (cMap[i][j] < 'e' && Judge(i1, j1, 9, probabilityTable)>4000)
			if ((cMap[i][j] == 'f' || cMap[i][j] == 'g' || cMap[i][j] == 'h') && Judge(i1, j1, 9, probabilityTable) > 4000)
				teshu = teshu - 5000;
		}
	}
	//行营外面有敌方棋子，不让行营
	if (IsMoveCamp(i, j) && (cMap[i + 1][j] == 'X' || cMap[i + 1][j + 1] == 'X' || cMap[i + 1][j - 1] == 'X' || cMap[i][j + 1] == 'X' || cMap[i][j - 1] == 'X' || cMap[i - 1][j - 1] == 'X' || cMap[i - 1][j] == 'X' || cMap[i - 1][j + 1] == 'X'))
	{
		if (i == 9 && (j == 1 || j == 3) && cMap[i1][j1] == '0')
			teshu = teshu - 1000;
		else if (i == 8 && j == 2)
			teshu = teshu - 2000;
		else if (cMap[i][j] > 'd' && cMap[i1][j1] == 'X')
			teshu = teshu - 800;
		else if (cMap[i][j] <= 'd' && cMap[i1][j1] == 'X')
			teshu = teshu + 500;
		else
			teshu = teshu - 500;
	}
	//空行营附近有敌方棋子，抢占行营
	if (IsMoveCamp(i1, j1) && (cMap[i1 + 1][j1] == 'X' || cMap[i1 + 1][j1 + 1] == 'X' || cMap[i1 + 1][j1 - 1] == 'X' || cMap[i1][j1 + 1] == 'X' || cMap[i1][j1 - 1] == 'X' || cMap[i1 - 1][j1 - 1] == 'X' || cMap[i1 - 1][j1] == 'X' || cMap[i1 - 1][j1 + 1] == 'X'))
	{
		teshu = teshu + 1000;
	}
	////(8,2)行营防御游龙特判
	//if (i1 == 8 && j1 == 2 && cMap[8][2] == '0') {
	//	// 检查我方其他行营被占据情况
	//	int occupiedCamps = 0;
	//	int campPositions[][2] = { {7,1}, {7,3}, {9,1}, {9,3} };
	//	for (int c = 0; c < 4; c++) {
	//		if (IsMyChess(cMap, campPositions[c][0], campPositions[c][1])) {
	//			occupiedCamps++;
	//		}
	//	}

	//	// 当部分行营已被占据时，优先占据(8,2)
	//	if (occupiedCamps >= 2) {
	//		teshu += 6000; // 高优先级占据中路行营

	//		// 检查是否有敌方边路威胁（左右游龙风险）
	//		bool leftThreat = false, rightThreat = false;
	//		for (int row = 6; row <= 10; row++) {
	//			if (IsOppChess(cMap, row, 0)) leftThreat = true;
	//			if (IsOppChess(cMap, row, 4)) rightThreat = true;
	//		}

	//		if (leftThreat && rightThreat) {
	//			teshu += 8000; // 双边威胁时更高优先级
	//		}
	//		else if (leftThreat || rightThreat) {
	//			teshu += 4000; // 单边威胁时中等优先级
	//		}

	//		// 如果是小子（营长以下），额外加分鼓励占据关键行营
	//		if (cMap[i][j] >= 'e' && cMap[i][j] <= 'i') {
	//			teshu += 3000; // 鼓励小子占据关键行营
	//		}
	//	}
	//}

	//// 防止敌方左右边游龙的通用逻辑
	//bool hasLeftSideThreat = false;
	//bool hasRightSideThreat = false;
	//for (int row = 6; row <= 9; row++) {
	//	if (IsOppChess(cMap, row, 0)) hasLeftSideThreat = true;
	//	if (IsOppChess(cMap, row, 4)) hasRightSideThreat = true;
	//}

	//// 当存在边路威胁时，鼓励占据中路关键位置
	//if ((hasLeftSideThreat || hasRightSideThreat) && (i1 == 8 && j1 == 2)) {
	//	teshu += 4000; // 基础防游龙分数

	//	// 如果同时存在左右威胁，更高优先级
	//	if (hasLeftSideThreat && hasRightSideThreat) {
	//		teshu += 3000; // 额外防御分数
	//	}
	//}

	int flag3 = 0, flag4 = 0;
	//3.炸弹保护和使用
	if (cMap[i][j] == 'k')
	{
		if (cMap[i][j] == 'k')
		{
			if (i == 8 && j == 3)
			{
				if (i1 == 9 && j == 3)
					teshu -= 10000;
				else if (i1 == 8 && j1 == 2)
					teshu -= 10000;
				else if (i1 == 7 && j1 == 3 && cMap[6][4] == 'a')
					teshu -= 100000;
			}
		}
		// 补充炸弹用法
		int  NextNumberOfSteps = Mynextmove(i1, j1, cmap, allmove1);
		char mc[25];
		MychessSort(cMap, mc);
		if (Judge(i1, j1, 0, probabilityTable) > 6000 || Judge(i1, j1, 1, probabilityTable) > 6000 || Judge(i1, j1, mc[0] - 'a', probabilityTable) > 6000 || Judge(i1, j1, mc[1] - 'a', probabilityTable) > 6000 || Judge(i1, j1, mc[2] - 'a', probabilityTable) > 6000)
		{
			if (cMap[i][j] == 'k')
			{
				fp = fopen("chess.txt", "a");
				fprintf(fp, "\n炸弹炸了敌方较大棋子");
				fclose(fp);
				return 800000;
			}
		}
		else
		{
			for (int ii = 0; ii != NextNumberOfSteps; ii++)
			{
				int temp1 = allmove1[ii][0], temp2 = allmove1[ii][1];
				if (Judge(i1, j1, 0, probabilityTable) > 6000 || Judge(i1, j1, 1, probabilityTable) > 6000 || Judge(temp1, temp2, mc[0] - 'a', probabilityTable) > 6000 || Judge(temp1, temp2, mc[1] - 'a', probabilityTable) > 6000 || Judge(temp1, temp2, mc[2] - 'a', probabilityTable) > 6000)
					if (cMap[i][j] == 'k')
					{
						fp = fopen("chess.txt", "a");
						fprintf(fp, "\n炸弹模拟两步炸掉敌方较大棋子");
						fclose(fp);
						return 700000;
					}
			}
		}
		for (i2 = 0; i2 < 12; i2++)  // 找己方炸弹的数目
		{
			for (j2 = 0; j2 < 5; j2++)
				if (cMap[i2][j2] == 'k')
					zha++;
		}
		//将我放的棋子的棋力按照从大到小排序
		int f = 0;
		for (int m = 0; m < 25; m++)  //判断敌方司令和军长是否死亡
		{
			if (probabilityTable[m][0] >= 8000 && probabilityTable[m][12] > 12)
				f++;
			if (probabilityTable[m][1] >= 8000 && probabilityTable[m][12] > 13)
				f++;
		}
		if (zha == 2)
		{
			if (f == 2)//敌方军长和司令全部死掉
				if (Judge(i1, j1, 2, probabilityTable) + Judge(i1, j1, 1, probabilityTable) + Judge(i1, j1, 0, probabilityTable) + Judge(i1, j1, 3, probabilityTable) >= 9000)  //炸弹碰司令，军长或师长
					teshu = teshu + 9000;
			if (f == 1 || f == 0)//敌方军长和司令死掉一个
				if (Judge(i1, j1, 2, probabilityTable) + Judge(i1, j1, 1, probabilityTable) + Judge(i1, j1, 0, probabilityTable) >= 9000)  //炸弹碰司令，军长或师长
					teshu = teshu + 9000;
		}
		if (zha == 1)
		{
			if (Judge(i1, j1, 1, probabilityTable) + Judge(i1, j1, 0, probabilityTable) + Judge(i1, j1, 2, probabilityTable) >= 9000)  //炸弹碰司令，军长或师长
				teshu = teshu + 9000;
		}
		flag = 0;
		flag1 = 0;
		int k4;
		if (cMap[i1][j1] == '0')
		{
			for (int m = 0; m < 12; m++)
			{
				for (int n = 0; n < 5; n++)
				{
					if (cMap[m][n] == 'X' && Judge(m, n, 1, probabilityTable) + Judge(m, n, 0, probabilityTable) + Judge(m, n, 2, probabilityTable) < 9000)
					{
						k1 = Oppnextmove(m, n, cmap, allmove1);
						for (k2 = 0; k2 < k1; k2++)
						{
							if (allmove1[k2][0] == i1 && allmove1[k2][1] == j1)
								flag3 = 1;
						}
					}
				}
			}
			k1 = Mynextmove(i1, j1, cmap, allmove1);//判断己方棋子能否碰大的棋子
			for (k2 = 0; k2 < k1; k2++)
			{
				if (Judge(allmove1[k2][0], allmove1[k2][1], 1, probabilityTable) + Judge(allmove1[k2][0], allmove1[k2][1], 0, probabilityTable) + Judge(allmove1[k2][0], allmove1[k2][1], 2, probabilityTable) >= 7000)
					flag4 = 1;
			}
			if (flag3 == 0 && flag4 == 1)
				teshu = teshu + 3000;
		}
		flag = 0;
		flag1 = 0;
		for (int m = 0; m < 12; m++)
		{
			for (int n = 0; n < 5; n++)
			{
				k1 = Oppnextmove(m, n, cMap, allmove1);
				for (k2 = 0; k2 < k1; k2++)
				{
					if (allmove1[k2][0] == i && allmove1[k2][1] == j)
						flag = 1;
				}
			}
		}
		for (int m = 0; m < 12; m++)
		{
			for (int n = 0; n < 5; n++)
			{
				k1 = Oppnextmove(m, n, cmap, allmove1);
				for (k2 = 0; k2 < k1; k2++)
				{
					if (allmove1[k2][0] == i1 && allmove1[k2][1] == j1)
						flag1 = 1;
				}
			}
		}
		if (flag == 1 && flag1 == 0)
			teshu = teshu + 1000;
		else
			teshu = teshu - 1000;

	}
	for (i3 = 0; i3 < 12; i3++)
	{
		for (j3 = 0; j3 < 5; j3++)
			if (cMap[i3][j3] == 'c')
				x++;
	}
	for (i2 = 0; i2 < 12; i2++)  // 找己方炸弹的数目
	{
		for (j2 = 0; j2 < 5; j2++)
			if (cMap[i2][j2] == 'k')
				zha++;
	}
	evaluateCoordinatedStrategy(cMap, i, j, i1, j1, teshu, probabilityTable);
	//己方师长跟随在炸弹附近
	if (cMap[i][j] == 'c' && (x == 2 || x == 1))
	{
		for (i3 = 0; i3 < 12; i3++)
		{
			for (j3 = 0; j3 < 5; j3++)
			{
				if (cMap[i3][j3] == 'k')
				{
					k1 = Mynextmove(i3, j3, cMap, allmove1);
					for (k2 = 0; k2 < k1; k2++)
					{
						if (allmove1[k2][0] == i1 && allmove1[k2][1] == j1)
						{
							if (cMap[i1][j1] == 'X')
								teshu = teshu - 100;
							else if (((j != 0 && j1 == 0) || (j != 4 && j1 == 4)) && cMap[i1][j1] != 'X')
								teshu = teshu + 500;
							else if (((j == 0 && j1 == 0) || (j == 4 && j1 == 4)) && cMap[i1][j1] != 'X')
								teshu = teshu + 1000;
							else
								teshu = teshu + 200;
						}

					}

				}
			}
		}
	}
	//己方旅长跟随在炸弹附近
	if (cMap[i][j] == 'd' && (x == 1 || x == 0))      
	{
		for (i3 = 0; i3 < 12; i3++)
		{
			for (j3 = 0; j3 < 5; j3++)
			{
				if (cMap[i3][j3] == 'k')
				{
					k1 = Mynextmove(i3, j3, cMap, allmove1);
					for (k2 = 0; k2 < k1; k2++)
					{
						if (allmove1[k2][0] == i1 && allmove1[k2][1] == j1)
						{
							if (cMap[i1][j1] == 'X')
								teshu = teshu - 100;
							else if (((j != 0 && j1 == 0) || (j != 4 && j1 == 4)) && cMap[i1][j1] != 'X')
								teshu = teshu + 500;
							else if (((j == 0 && j1 == 0) || (j == 4 && j1 == 4)) && cMap[i1][j1] != 'X')
								teshu = teshu + 1000;
							else
								teshu = teshu + 200;
						}
					}

				}
			}
		}
	}
	evaluateArmyChiefStrategy(cMap, i, j, i1, j1, teshu, probabilityTable);
	
	//军长封堵中路
	/*if (cMap[i][j] == 'b')
	{
		if (i == 7 && (j == 2||j==1||j==3))
		{
			if (cMap[6][2] >= 'c' && cMap[6][2] <= 'i' || cMap[6][2] == '0')
			{
				teshu -= 3000;
				if (cMap[9][3] == 'a' || mchess[0] != 'a')
					teshu += 3000;
				if (cMap[8][1] == 'X' && i1 == 8 && j1 == 2)
					teshu += 18000;
			}
			if (cMap[6][2] == 'X' && Judge(6, 2, 10, probabilityTable) < 3000 && Judge(6, 2, 0, probabilityTable) < 3000 && Judge(6, 2, 1, probabilityTable) < 3000 && i1 == 6 && j1 == 2)
				teshu += 8000;
		}
		if (i == 6 && j == 2)
		{
			if (i1 == 7 && j1 == 2 && cMap[5][2] == 'X')
				teshu += 8000;
		}
	}*/

	//后期小子夺旗
	if (cMap[i][j] >= 'd')
	{
		int ff, enemy_num = 0, total_num = 0, jl, iaa, ibb, fi, opkk, opll[200][2], opf, fl22 = 0, fens = 0;
		for (int xa = 0; xa < 12; xa++)
			for (int ya = 0; ya < 5; ya++)
			{
				if (cMap[xa][ya] != '0')
					total_num++;
				if (cMap[xa][ya] == 'X')
					enemy_num++;
			}
		for (int ui = 0; ui < 12; ui++)
			for (int uj = 0; uj < 5; uj++)
				if (cMap[ui][uj] == 'X')
				{
					fens = 0;
					fi = cMap[i][j] - 'a';
					for (int fx = 0; fx <= fi; fx++)
						fens = fens + Judge(ui, uj, fx, probabilityTable);//此位置上敌方大于等于我方拿来参与夺旗的棋子的概率
					if (fens > 6000)
						opf = Oppnextmove(ui, uj, cMap, opll); //敌方下一步模拟
					if (fens < 6000)
					{
						opf = 0;//缓冲问题
					}
					for (opkk = 0; opkk < opf; opkk++)
					{
						if (opll[opkk][0] == i1 && opll[opkk][1] == j1)   // 敌方下一步是否能碰到我方炸弹第一步
							fl22 = 1;
					}

				}
		if (fl22 == 0)
		{
			if (total_num <= 40 && enemy_num <= 20 && cMap[i][j] >= 'c')
			{
				if (cMap[0][1] == 'L')
				{

					if (cMap[i1][j1] == '0' && i1 == 0 && j1 == 0)
					{

						teshu = teshu + 4000;

					}
					if (cMap[i1][j1] == '0' && i1 == 0 && j1 == 2)
					{
						teshu = teshu + 4000;

					}
					if (cMap[i1][j1] == '0' && i1 == 1 && j1 == 1)
					{
						teshu = teshu + 4000;

					}
					if (cMap[i1][j1] == '0' && i1 == 1 && j1 == 0 && (cMap[0][0] == '0' || cMap[1][1] == '0'))
					{
						teshu = teshu + 3000;

					}
					if (cMap[i1][j1] == '0' && i1 == 1 && j1 == 2 && (cMap[0][2] == '0'))
					{
						teshu = teshu + 3000;

					}

				}
				if (cMap[0][3] == 'L')
				{
					if (cMap[i1][j1] == '0' && i1 == 0 && j1 == 2)
					{
						teshu = teshu + 4000;

					}
					if (cMap[i1][j1] == '0' && i1 == 0 && j1 == 4)
					{
						teshu = teshu + 4000;

					}
					if (cMap[i1][j1] == '0' && i1 == 1 && j1 == 3)
					{
						teshu = teshu + 4000;

					}
					if (cMap[i1][j1] == '0' && i1 == 1 && j1 == 2 && (cMap[0][2] == '0'))
					{
						teshu = teshu + 3000;

					}
					if (cMap[i1][j1] == '0' && i1 == 1 && j1 == 4 && (cMap[0][4] == '0' || cMap[1][3] == '0'))
					{
						teshu = teshu + 8000;

					}
				}

			}
		}
	}

	//炸弹追踪系统
	if (cMap[i][j] == 'k')
	{
		int xa, ya, difang = 0, zonghe = 0, d, q, u, allmove5[200][2], allmove4[200][2], data = 0, allmove3[200][2];
		int iq, opl1[200][2], im, opk, op = 0, almove[200][2], al, ak, fl1 = 0, ia, ib, fl2 = 0, fl3 = 1, fl4 = 0;
		int pl1 = 0;
		char cmapa[12][5], in, jn, cmap2[12][5];
		for (d = 0; d < 12; d++)
			for (q = 0; q < 5; q++)
			{
				if (cMap[d][q] == 'X' && Judge(d, q, 2, probabilityTable) + Judge(d, q, 1, probabilityTable) + Judge(d, q, 0, probabilityTable) < 6000)
				{
					u = Oppnextmove(d, q, cMap, allmove5);
				}
			}

		for (xa = 0; xa < 12; xa++)
			for (ya = 0; ya < 5; ya++)
			{
				if (cMap[xa][ya] != '0')
					zonghe++;
				if (cMap[xa][ya] == 'X')
					difang++;
			}

		for (in = 0; in < 12; in++)
			for (jn = 0; jn < 5; jn++)
			{
				cmapa[in][jn] = cMap[in][jn];
			}
		cmapa[i1][j1] = cmapa[i][j];
		cmapa[i][j] = '0';
		if (zonghe > 20)
		{
			if (IsMoveCamp(i, j) != 1 && IsMoveCamp(i1, j1) == 1)
				teshu = teshu + 5000;
			for (k1 = 0; k1 < 12; k1++)
				for (k2 = 0; k2 < 5; k2++)
					cmap2[k1][k2] = cMap[k1][k2];
			cmap2[i1][j1] = cmap2[i][j];
			cmap2[i][j] = '0';
			k1 = Mynextmove(i1, j1, cmap2, allmove3);
			for (k2 = 0; k2 < k1; k2++)
				if ((IsMoveCamp(i1, j1) != 1) && (IsMoveCamp(allmove3[k2][0], allmove3[k2][1]) == 1) && (allmove5[u][0] != allmove3[k2][0]) && (allmove5[u][1] != allmove3[k2][1]))
					teshu = teshu + 3000;
			if (IsMoveCamp(i, j) || (Judge(i1, j1, 2, probabilityTable) + Judge(i1, j1, 1, probabilityTable) + Judge(i1, j1, 0, probabilityTable) < 8000) && cMap[i1][j1] == 'X')  //保护炸弹
				teshu = teshu - 5000;
			for (iq = 0; iq <= tra - 1; iq++)//一步追踪
				if ((i1 == probabilityTable[track[iq]][12]) && (j1 == probabilityTable[track[iq]][13]))
				{
					teshu = teshu + 22000;
					fl1 = 1;
					break;
				}
			if (fl1 == 0)  //无法一步追踪，进行模拟，两步追踪
			{
				al = Mynextmove(i1, j1, cmapa, almove); //我方第二步模拟
				for (ia = 0; ia < 12; ia++)
					for (ib = 0; ib < 5; ib++)
						if (cMap[ia][ib] == 'X')
						{
							fl3 = 0;
							for (im = 0; im <= tra - 1; im++)
								if ((ia == probabilityTable[track[im]][12]) && (ib == probabilityTable[track[im]][13]))
								{
									fl3 = 1;
								}
							if (fl3 == 0)
							{
								op = Oppnextmove(ia, ib, cmapa, opl1); //敌方下一步模拟
								for (opk = 0; opk < op; opk++)
								{
									if (opl1[opk][0] == i1 && opl1[opk][1] == j1)   // 敌方下一步是否能碰到我方炸弹第一步
										fl2 = 1;
								}
							}
						}

				if (fl2 == 0)
				{
					for (ak = 0; ak < al; ak++)
						for (iq = 0; iq <= tra - 1; iq++)//一步追踪
							if ((almove[ak][0] == probabilityTable[track[iq]][12]) && (almove[ak][1] == probabilityTable[track[iq]][13]))
							{
								teshu = teshu + 9000;
								fl4 = 1;
							}

				}
			}
		}
		else
		{
			for (k1 = 0; k1 < 12; k1++)
				for (k2 = 0; k2 < 5; k2++)
					cmap1[k1][k2] = cMap[k1][k2];
			cmap1[i1][j1] = cmap1[i][j];
			cmap1[i][j] = '0';
			if (cMap[i1][j1] == 'X' && (Judge(i1, j1, 2, probabilityTable) + Judge(i1, j1, 1, probabilityTable) + Judge(i1, j1, 0, probabilityTable) + Judge(i1, j1, 3, probabilityTable) + Judge(i1, j1, 4, probabilityTable) >= 8000))
			{
				data = 1;
				teshu = teshu + 22000;
			}
			else
			{
				if (data == 0)
				{
					k1 = Mynextmove(i1, j1, cmap1, allmove4);
					for (k2 = 0; k2 < k1; k2++)
					{
						if (cmap1[allmove4[k2][0]][allmove4[k2][1]] == 'X' && (Judge(allmove4[k2][0], allmove4[k2][1], 3, probabilityTable) + Judge(allmove4[k2][0], allmove4[k2][1], 4, probabilityTable) + Judge(allmove4[k2][0], allmove4[k2][1], 2, probabilityTable) + Judge(allmove4[k2][0], allmove4[k2][1], 1, probabilityTable) + Judge(allmove4[k2][0], allmove4[k2][1], 0, probabilityTable) >= 8000) && (allmove5[u][0] != i1) && (allmove5[u][1] != j1))
							teshu = teshu + 9000;
						else
						{
							if (IsMoveCamp(i, j) != 1 && IsMoveCamp(i1, j1) == 1)  //炸弹回行营
								teshu = teshu + 5000;
							for (k1 = 0; k1 < 12; k1++)
								for (k2 = 0; k2 < 5; k2++)
									cmap2[k1][k2] = cMap[k1][k2];
							cmap2[i1][j1] = cmap2[i][j];
							cmap2[i][j] = '0';
							k1 = Mynextmove(i1, j1, cmap2, allmove3);
							for (k2 = 0; k2 < k1; k2++)
								if ((IsMoveCamp(i1, j1) != 1) && (IsMoveCamp(allmove3[k2][0], allmove3[k2][1]) == 1) && (allmove5[u][0] != allmove3[k2][0]) && (allmove5[u][1] != allmove3[k2][1]))
									teshu = teshu + 1000;
							if (IsMoveCamp(i, j) || (Judge(i1, j1, 2, probabilityTable) + Judge(i1, j1, 1, probabilityTable) + Judge(i1, j1, 0, probabilityTable) < 8000) && cMap[i1][j1] == 'X')  //保护炸弹
								teshu = teshu - 2000;
						}

					}
				}
			}

		}
	}

	//工兵行棋(保护与挖雷)
	flag = 0;
	flag1 = 0;
	flag3 = 0;
	flag4 = 0;
	sanyi1 = false;
	if (cMap[i][j] == 'i')
	{
		flag = FindDiLei(cMap, probabilityTable);
		if (flag == 0)
		{
			if (Judge(i1, j1, 9, probabilityTable) > 4500)   //工兵挖地雷
			{
				sanyi1 = true;
				teshu = teshu + 4000;
			}
			if (sanyi1 == false && cMap[i1][j1] == '0')
			{
				for (int m = 0; m < 12; m++)
				{
					for (int n = 0; n < 5; n++)
					{
						k1 = Oppnextmove(m, n, cmap, allmove1);
						for (k2 = 0; k2 < k1; k2++)
						{
							if (allmove1[k2][0] == i1 && allmove1[k2][1] == j1)
								flag3 = 1;
						}
					}
				}
				k1 = Mynextmove(i1, j1, cmap, allmove1);
				for (k2 = 0; k2 < k1; k2++)
				{
					if (Judge(allmove1[k2][0], allmove1[k2][1], 9, probabilityTable) > 4500)
						flag4 = 1;
				}
				if (flag3 == 0 && flag4 == 1)
					teshu = teshu + 2000;
			}
		}
		if (flag == 1)
		{
			if (Judge(i1, j1, 10, probabilityTable) >= 4000)   //工兵碰炸弹
			{
				sanyi1 = true;
				teshu = teshu + 4000;
			}
			if (sanyi1 == false && cMap[i1][j1] == '0')//一步碰不到，模拟两步碰子
			{
				for (int m = 0; m < 12; m++)
				{
					for (int n = 0; n < 5; n++)
					{
						k1 = Oppnextmove(m, n, cmap, allmove1);
						for (k2 = 0; k2 < k1; k2++)
						{
							if (allmove1[k2][0] == i1 && allmove1[k2][1] == j1)
								flag3 = 1;
						}
					}
				}
				k1 = Mynextmove(i1, j1, cmap, allmove1);
				for (k2 = 0; k2 < k1; k2++)
				{
					if (Judge(allmove1[k2][0], allmove1[k2][1], 10, probabilityTable) >= 4000)
						flag4 = 1;
				}
				if (flag3 == 0 && flag4 == 1)
					teshu = teshu + 2000;
				if (flag3 == 0)
					teshu = teshu + 2000;
			}
		}
		//工兵躲闪敌方棋子
		flag = 0;
		for (int m = 0; m < 12; m++)
		{
			for (int n = 0; n < 5; n++)
			{
				k1 = Oppnextmove(m, n, cMap, allmove1);
				for (k2 = 0; k2 < k1; k2++)
				{
					if (allmove1[k2][0] == i && allmove1[k2][1] == j)
						flag = 1;
				}
			}
		}
		for (int m = 0; m < 12; m++)
		{
			for (int n = 0; n < 5; n++)
			{
				k1 = Oppnextmove(m, n, cmap, allmove1);
				for (k2 = 0; k2 < k1; k2++)
				{
					if (allmove1[k2][0] == i1 && allmove1[k2][1] == j1)
						flag1 = 1;
				}
			}
		}
		if (flag == 1 && flag1 == 0)
			teshu = teshu + 1000;
		else
			teshu = teshu - 1000;
		if (IsMoveCamp(i1, j1))
			teshu = teshu + 300;

		//工兵后期主动挖雷
		if (NumChess(cMap) < 15 && NumOppChess(cMap) < 15)             //自杀式攻击
		{
			int f = 1, f21 = 0, f22 = 0, f23 = 0, f3 = 1;
			if (Judge(i1, j1, 9, probabilityTable) > 4000)
				if (cMap[9][1] == mchess[0] || cMap[9][3] == mchess[0])    //最大的在守军旗
				{
					teshu = teshu + 20000;
					f = 0;

				}
			if (cMap[9][1] == mchess[0] || cMap[9][3] == mchess[0])          //最大的在守军旗
				if (f == 1)
				{
					k2 = Mynextmove(i1, j1, cmap, allmove1);
					for (k1 = 0; k1 < k2; k1++)
					{
						if (Judge(allmove1[k1][0], allmove1[k1][1], 9, probabilityTable) > 4000)
						{
							if (f21 == 0)
							{
								teshu = teshu + 10000;
								f21++;
								f3 = 0;
							}

						}
					}
				}
		}
	}
	sanyi1 = false;
	flag3 = 0;
	flag = 0;
	if (cMap[i][j] > 'e' && cMap[i][j] < 'i')
	{
		if (Judge(i1, j1, 10, probabilityTable) >= 4000)   //小的棋子碰炸弹
		{
			sanyi1 = true;
			teshu = teshu + 4000;
		}
		if (sanyi1 == false && cMap[i1][j1] == '0')//一步碰不到，模拟两步碰子
		{
			k1 = Mynextmove(i1, j1, cmap, allmove1);
			for (k2 = 0; k2 < k1; k2++)
			{
				if (Judge(allmove1[k2][0], allmove1[k2][1], 10, probabilityTable) >= 4000)
					flag = 1;
			}
		}
		if (flag3 == 0 && flag == 1)
			teshu = teshu + 1500;
	}
	if (i >= 10)
		teshu = teshu - 300;
	if (cMap[11][0] == 'h' && Judge(10, 0, 8, probabilityTable) > 8000)
		if (i == 11 && j == 0 && i1 == 10 && j1 == 0)
			teshu = teshu + 50000;
	if (cMap[11][2] == 'h' && Judge(10, 2, 8, probabilityTable) > 8000)
		if (i == 11 && j == 2 && i1 == 10 && j1 == 2)
			teshu = teshu + 50000;

	//*************
	if (cMap[i][j] == 'i')
	{
		teshu += flexibilityOfSapper(i, j, i1, j1, cMap, probabilityTable);
	}

	fclose(fp);
	weixief = ThreatScore(i, j, i1, j1, probabilityTable, cMap) / 10;
	qipan = MyScore[i1][j1] - MyScore[i][j];
	jweixief = SolveThreatScore(i1, j1, probabilityTable, cmap) / 10;
	score = weixief + qipan + jweixief + sanyif + teshu;
	score += DefendFlag(cMap, i, j, i1, j1,probabilityTable);
	score += DefendSide('L',i, j, i1, j1, cMap, probabilityTable);
	score += DefendSide('R',i, j, i1, j1, cMap, probabilityTable);
	score += AttackFor31(cMap, i, j, i1, j1);
	score += isLineFormation(i,j,i1,j1,cmap);
	score += isEncirclement(i, j, i1, j1, cmap);
	fprintf(fp1, "棋子:%c\n", cMap[i][j]);
	fprintf(fp1, "i:%d,j:%d,i1:%d,j1:%d\n",i,j,i1,j1);
	fprintf(fp1, "score:%d\n", score);
	fclose(fp1);
	return score;
}
//kc:做最终判断的决策：
void CulBestmove(char cMap[12][5], char* cInMessage, char* cOutMessage, int probabilityTable[25][14])																	//cInMessage被去除掉，没什么作用
{
	strcpy(cOutMessage, "BESTMOVE A0A0");
	int move[4];
	int allmove[200][4], iSaMove[40][2];
	int i, j, num, num1, i1, j1, k = 0;
	char cmap[12][5];
	int score1, score = INT_MIN;
	if (1)
	{
		//我方子在敌方军旗旁边
		if (cMap[0][1] == 'L')
		{
			if (IsMyMovingChess(cMap, 0, 0))
			{
				cOutMessage[9] = 'A';
				cOutMessage[10] = '0';
				cOutMessage[11] = 'A';
				cOutMessage[12] = '1';
				return;
			}
			if (IsMyMovingChess(cMap, 0, 2))
			{
				cOutMessage[9] = 'A';
				cOutMessage[10] = '2';
				cOutMessage[11] = 'A';
				cOutMessage[12] = '1';
				return;
			}
			if (IsMyMovingChess(cMap, 1, 1))
			{
				cOutMessage[9] = 'B';
				cOutMessage[10] = '1';
				cOutMessage[11] = 'A';
				cOutMessage[12] = '1';
				return;
			}
		}
		if (cMap[0][3] == 'L')
		{
			if (IsMyMovingChess(cMap, 0, 4))
			{
				cOutMessage[9] = 'A';
				cOutMessage[10] = '4';
				cOutMessage[11] = 'A';
				cOutMessage[12] = '3';
				return;
			}
			if (IsMyMovingChess(cMap, 0, 2))
			{
				cOutMessage[9] = 'A';
				cOutMessage[10] = '2';
				cOutMessage[11] = 'A';
				cOutMessage[12] = '3';
				return;
			}
			if (IsMyMovingChess(cMap, 1, 3))
			{
				cOutMessage[9] = 'B';
				cOutMessage[10] = '3';
				cOutMessage[11] = 'A';
				cOutMessage[12] = '3';
				return;
			}
		}

		if (cMap[0][0] >= 'e' && cMap[0][0] < 'j' && !IsMyChess(cMap, 0, 1))
		{
			cOutMessage[9] = 'A';
			cOutMessage[10] = '0';
			cOutMessage[11] = 'A';
			cOutMessage[12] = '1';
			return;
		}
		if (cMap[0][2] >= 'e' && cMap[0][2] < 'j' && !IsMyChess(cMap, 0, 1))
		{
			cOutMessage[9] = 'A';
			cOutMessage[10] = '2';
			cOutMessage[11] = 'A';
			cOutMessage[12] = '1';
			return;
		}
		if (cMap[1][1] >= 'e' && cMap[1][1] < 'j' && !IsMyChess(cMap, 0, 1))
		{
			cOutMessage[9] = 'B';
			cOutMessage[10] = '1';
			cOutMessage[11] = 'A';
			cOutMessage[12] = '1';
			return;
		}

		if (cMap[0][4] >= 'e' && cMap[0][4] < 'j' && !IsMyChess(cMap, 0, 3))
		{
			cOutMessage[9] = 'A';
			cOutMessage[10] = '4';
			cOutMessage[11] = 'A';
			cOutMessage[12] = '3';
			return;
		}
		if (cMap[0][2] >= 'e' && cMap[0][2] < 'j' && !IsMyChess(cMap, 0, 3))
		{
			cOutMessage[9] = 'A';
			cOutMessage[10] = '2';
			cOutMessage[11] = 'A';
			cOutMessage[12] = '3';
			return;
		}
		if (cMap[1][3] >= 'e' && cMap[1][3] < 'j' && !IsMyChess(cMap, 0, 3))
		{
			cOutMessage[9] = 'B';
			cOutMessage[10] = '3';
			cOutMessage[11] = 'A';
			cOutMessage[12] = '3';
			return;
		}
	}
	for (i = 0; i < 12; i++)
		for (j = 0; j < 5; j++)
		{
			if (IsMyMovingChess(cMap, i, j) && !IsBaseCamp(i, j))  //己方不在大本营的可移动棋子
			{
				//工兵行棋
				if (cMap[i][j] == 'i' && IsRailway(i, j))
				{
					iSaMove[0][0] = i;
					iSaMove[0][1] = j;
					for (i1 = 0; i1 < 12; i1++)
					{
						for (j1 = 0; j1 < 5; j1++)
							cmap[i1][j1] = cMap[i1][j1];
					}
					num = SapperRail(iSaMove, cmap, i, j, 0);
					for (num1 = 1; num1 < num; num1++)
					{
						allmove[k][0] = i;
						allmove[k][1] = j;
						allmove[k][2] = iSaMove[num1][0];
						allmove[k][3] = iSaMove[num1][1];
						k++;
					}
				}
				//可以前移:不在第一行,不在山界后,前方不是己方棋子,前方不是有棋子占领的行营
				if (i > 0 && !IsAfterHill(i, j) && !IsMyChess(cMap, i - 1, j) && !IsFilledCamp(cMap, i - 1, j))
				{
					allmove[k][0] = i;
					allmove[k][1] = j;
					allmove[k][2] = i - 1;
					allmove[k][3] = j;
					k++;
					if ((j == 0 || j == 4) && i > 0 && i < 11)
					{
						for (i1 = i - 1; i1 > 0; i1--)
						{
							if (cMap[i1][j] == '0')
							{
								allmove[k][0] = i;
								allmove[k][1] = j;
								allmove[k][2] = i1;
								allmove[k][3] = j;
								k++;
							}
							else if (cMap[i1][j] >= 'A' && cMap[i1][j] == 'X')
							{
								allmove[k][0] = i;
								allmove[k][1] = j;
								allmove[k][2] = i1;
								allmove[k][3] = j;
								k++;
								break;
							}
							else break;
						}
					}
				}
				//可以左移:不在最左列,左侧不是己方棋子,左侧不是被占用的行营
				if (j > 0 && !IsMyChess(cMap, i, j - 1) && !IsFilledCamp(cMap, i, j - 1))
				{
					allmove[k][0] = i;
					allmove[k][1] = j;
					allmove[k][2] = i;
					allmove[k][3] = j - 1;
					k++;
					//是否在1,5,6,10铁道上
					if (i == 1 || i == 5 || i == 6 || i == 10)
					{
						for (int i1 = j - 1; i1 >= 0; i1--)
						{
							if (cMap[i][i1] == '0')
							{
								allmove[k][0] = i;
								allmove[k][1] = j;
								allmove[k][2] = i;
								allmove[k][3] = i1;
								k++;
							}
							else if (cMap[i][i1] >= 'A' && cMap[i][i1] <= 'X')
							{
								allmove[k][0] = i;
								allmove[k][1] = j;
								allmove[k][2] = i;
								allmove[k][3] = i1;
								k++;
								break;
							}
							else break;
						}
					}
				}
				//可以右移:不在最右列,右侧不是己方棋子,右侧不是被占用的行营
				if (j < 4 && !IsMyChess(cMap, i, j + 1) && !IsFilledCamp(cMap, i, j + 1))
				{
					allmove[k][0] = i;
					allmove[k][1] = j;
					allmove[k][2] = i;
					allmove[k][3] = j + 1;
					k++;
					//是否在1,5,6,10铁道上
					if (i == 1 || i == 5 || i == 6 || i == 10)
					{
						for (int i1 = j + 1; i1 < 5; i1++)
						{
							if (cMap[i][i1] == '0')
							{
								allmove[k][0] = i;
								allmove[k][1] = j;
								allmove[k][2] = i;
								allmove[k][3] = i1;
								k++;
							}
							else if (cMap[i][i1] >= 'A' && cMap[i][i1] <= 'X')
							{
								allmove[k][0] = i;
								allmove[k][1] = j;
								allmove[k][2] = i;
								allmove[k][3] = i1;
								k++;
								break;
							}
							else break;
						}
					}
				}
				//可以后移：不在最后一列，后方不是己方旗子，后面不是已占有的行营
				if (i < 11 && !IsBehindHill(i, j) && !IsMyChess(cMap, i + 1, j) && !IsFilledCamp(cMap, i + 1, j))
				{
					allmove[k][0] = i;
					allmove[k][1] = j;
					allmove[k][2] = i + 1;
					allmove[k][3] = j;
					k++;
					//可以在铁轨两侧向后移动，后方不是己方旗子，不是第一行，不在最后一行
					if ((j == 0 || j == 4) && i > 0 && i < 11)
					{
						for (i1 = i + 1; i1 < 11; i1++)
						{
							if (cMap[i1][j] == '0')
							{
								allmove[k][0] = i;
								allmove[k][1] = j;
								allmove[k][2] = i1;
								allmove[k][3] = j;
								k++;
							}
							else if (cMap[i1][j] >= 'A' && cMap[i1][j] <= 'X')
							{
								allmove[k][0] = i;
								allmove[k][1] = j;
								allmove[k][2] = i1;
								allmove[k][3] = j;
								k++;
								break;
							}
							else  break;
						}
					}
				}
				//可以左前移：左前方不是已占有的行营，不是己方旗子
				if ((Iszuoqian(i, j) || IsMoveCamp(i, j)) && !IsMyChess(cMap, i - 1, j - 1) && !IsFilledCamp(cMap, i - 1, j - 1))
				{
					allmove[k][0] = i;
					allmove[k][1] = j;
					allmove[k][2] = i - 1;
					allmove[k][3] = j - 1;
					k++;
				}
				//可以左后移：左后方不是己方旗子，不是已占有的行营
				if ((Iszuohou(i, j) || IsMoveCamp(i, j)) && !IsMyChess(cMap, i + 1, j - 1) && !IsFilledCamp(cMap, i + 1, j - 1))
				{
					allmove[k][0] = i;
					allmove[k][1] = j;
					allmove[k][2] = i + 1;
					allmove[k][3] = j - 1;
					k++;
				}
				//可以右前移：右前方不是己方旗子，不是已占有的行营
				if ((Isyouqian(i, j) || IsMoveCamp(i, j)) && !IsMyChess(cMap, i - 1, j + 1) && !IsFilledCamp(cMap, i - 1, j + 1))
				{
					allmove[k][0] = i;
					allmove[k][1] = j;
					allmove[k][2] = i - 1;
					allmove[k][3] = j + 1;
					k++;
				}
				//可以右后移：右后方不是己方旗子，不是已占有的行营
				if ((Isyouhou(i, j) || IsMoveCamp(i, j)) && !IsMyChess(cMap, i + 1, j + 1) && !IsFilledCamp(cMap, i + 1, j + 1))
				{
					allmove[k][0] = i;
					allmove[k][1] = j;
					allmove[k][2] = i + 1;
					allmove[k][3] = j + 1;
					k++;
				}
			}
		}
	for (i = 0; i < k; i++)
	{
		if ((score1 = EvaluateAll(allmove[i][0], allmove[i][1], allmove[i][2], allmove[i][3], probabilityTable, cMap)) >= score)
		{
			if (allmove[i][0] == allmove[i][2] && allmove[i][1] == allmove[i][3])
				continue;
			else
			{
				score = score1;
				move[0] = allmove[i][0];
				move[1] = allmove[i][1];
				move[2] = allmove[i][2];
				move[3] = allmove[i][3];
			}
		}
	}
	FILE* fp = fopen("chess.txt", "a");
	fprintf(fp, "%c,%c,%c,%c\n",move[0],move[1],move[2],move[3]);
	fclose(fp);
	cOutMessage[9] = move[0] + 'A';
	cOutMessage[10] = move[1] + '0';
	cOutMessage[11] = move[2] + 'A';
	cOutMessage[12] = move[3] + '0';
}






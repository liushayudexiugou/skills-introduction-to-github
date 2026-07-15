//这是一个测试，25年9月期的启动项目
#include"chess.h"
#include"interface.h"
#include "ProbabilityTable.h"
/* ************************************************************************ */
/* 函数功能：计算己方最佳着法(本程序为示例算法,请参赛选手自行改进算法)		*/
/* 接口参数：																*/
/*     char *cMap 棋盘局面													*/
/*     char *cInMessage 来自裁判的 GO 命令									*/
/*     char *cOutMessage 发给裁判的 BESTMOVE 命令							*/
/* ************************************************************************ */

//JF:用来打印概率表的函数
int xxxx = 1;
void printPb(int probabilityTable[25][14])
{
	FILE* pb = fopen("probabilityTable.txt", "a");

	//第一步一定是GO指令
	//区分GO指令和RESULT指令
	if (xxxx % 2 == 1)//GO
		fprintf(pb, "GO: 第 %d 步\n", (xxxx + 1) / 2);
	else 
		fprintf(pb, "RESULT: 第 %d 步\n", xxxx / 2);
	
	xxxx++;
	fprintf(pb, "司令 ,军长 ,师长 ,旅长 ,团长 ,营长 ,连长 ,排长 ,工兵 ,地雷 ,炸弹 ,军旗     i,j\n");

	for (int i = 0; i < 25; i++)
	{
		for (int j = 0; j < 14; j++)
			fprintf(pb, "%-5d,", probabilityTable[i][j]);
		fprintf(pb, "\n");
	}
	fprintf(pb, "\n");
	fclose(pb);
}






int main()
{
	char cVer[200];			//协议版本
	int iFirst;				//先行权[0先行，1后行]										
	int iTime;				//行棋时间限制(单位秒)[1000,3600]
	int iStep;				//进攻等待限制(单位步)[10,31]
	char cInMessage[200];   //输入通信内容
	char cOutMessage[200];  //输出通信内容
	//kc：cIn1,cIn2未初始化
	char cIn1[200], cIn2[200];
	char cMap[12][5];		//棋盘
	//概率表
	//   司令 ,军长 ,师长 ,旅长 ,团长 ,营长 ,连长 ,排长 ,工兵 ,地雷 ,炸弹 ,军旗     i,j,
	int probabilityTable[25][14] = {
		100  ,100  ,300  ,500  ,500  ,700  ,2000 ,2100 ,400  ,3500 ,100  ,0    ,   0,0,//A0  
		0    ,0    ,0    ,0    ,0    ,0    ,0    ,3000 ,0    ,2000 ,0    ,5000 ,   0,1,//A1
		100  ,100  ,300  ,500  ,500  ,700  ,2000 ,2100 ,200  ,3500 ,100  ,0    ,   0,2,//A2
		0    ,0    ,0    ,0    ,0    ,0    ,0    ,3000 ,0    ,2000 ,0    ,5000 ,   0,3,//A3
		100  ,100  ,300  ,500  ,500  ,700  ,2000 ,2100 ,400  ,3500 ,100  ,0    ,   0,4,//A4

		500  ,500  ,900  ,700  ,600  ,500  ,600  ,500  ,1000 ,3500 ,1000 ,0    ,   1,0,//B0
		400  ,400  ,900  ,700  ,600  ,500  ,800  ,600  ,1000 ,3500 ,900  ,0    ,   1,1,//B1
		400  ,400  ,900  ,700  ,600  ,500  ,800  ,600  ,1000 ,3500 ,900  ,0    ,   1,2,//B2
		400  ,400  ,900  ,700  ,600  ,500  ,800  ,600  ,1000 ,3500 ,900  ,0    ,   1,3,//B3
		500  ,500  ,900  ,700  ,600  ,500  ,600  ,500  ,1000 ,3500 ,1000 ,0    ,   1,4,//B4

		500  ,500  ,1000 ,1000 ,1000 ,1500 ,500  ,500  ,2000 ,0    ,1500 ,0    ,   2,0,//C0
		500  ,500  ,1000 ,1000 ,1000 ,1500 ,500  ,500  ,2000 ,0    ,1500 ,0    ,   2,2,//C2
		500  ,500  ,1000 ,1000 ,1000 ,1500 ,500  ,500  ,2000 ,0    ,1500 ,0    ,   2,4,//C4

		500  ,500  ,1000 ,1000 ,1000 ,1500 ,500  ,500  ,2000 ,0    ,1500 ,0    ,   3,0,//D0
		500  ,500  ,1000 ,1000 ,1000 ,1500 ,500  ,500  ,2000 ,0    ,1500 ,0    ,   3,1,//D1
		500  ,500  ,1000 ,1000 ,1000 ,1500 ,500  ,500  ,2000 ,0    ,1500 ,0    ,   3,3,//D3
		500  ,500  ,1000 ,1000 ,1000 ,1500 ,500  ,500  ,2000 ,0    ,1500 ,0    ,   3,4,//D4

		500  ,500  ,1000 ,1000 ,1000 ,1500 ,500  ,500  ,2000 ,0    ,1500 ,0    ,   4,0,//E0
		500  ,500  ,1000 ,1000 ,1000 ,1500 ,500  ,500  ,2000 ,0    ,1500 ,0    ,   4,2,//E2
		500  ,500  ,1000 ,1000 ,1000 ,1500 ,500  ,500  ,2000 ,0    ,1500 ,0    ,   4,4,//E4

		500  ,500  ,1000 ,1000 ,1200 ,3000 ,1500 ,1500 ,0    ,0    ,0    ,0    ,   5,0,//F0
		500  ,500  ,1000 ,1000 ,1000 ,1000 ,1500 ,1500 ,2000 ,0    ,0    ,0    ,   5,1,//F1
		500  ,500  ,1000 ,1000 ,1100 ,3000 ,1600 ,1500 ,0    ,0    ,0    ,0    ,   5,2,//F2
		500  ,500  ,1000 ,1000 ,1000 ,1000 ,1500 ,1500 ,2000 ,0    ,0    ,0    ,   5,3,//F3
		500  ,500  ,1000 ,1000 ,1200 ,2800 ,1500 ,1500 ,0    ,0    ,0    ,0    ,   5,4,//F4
	};  

	//cin.gets(a,20)		gets(a)		cin.get(str,size).get();后面的get()用于清除前面输入的残留在缓冲区的换行符。
	cin.getline(cInMessage, 200);		//获取来自裁判系统的指令 "GO 0000 0 00"
	cIn1[0] = { 0 };
	cIn2[0] = { 1 };
	while (cInMessage[0] >= 'A')
	{
		if (strcmp(cIn1, cIn2) == 0) {
		}
		else {
			FILE* fp;
			fp = fopen("chess.txt", "a");
			fprintf(fp, "%s%s\n", "发送指令:", cInMessage);


			for (int i = 0;i < 25;++i)
			{
				for (int j = 0;j < 14;++j)
				{
					fprintf(fp, "%5d,", probabilityTable[i][j]);
				}
				fprintf(fp, "\n");
			}
			switch (cInMessage[0])
			{

			case 'I':								//INFO指令
				CulInfo(cInMessage, cVer, cOutMessage);
				cout << cOutMessage << endl;			//将"NAME "指令传递给裁判系统
				break;
			case 'S':								//START 指令
				CulArray(cInMessage, &iFirst, &iTime, &iStep, cOutMessage);
				InitMap(cMap, cOutMessage);
				cout << cOutMessage << endl;
				break;
			case 'G':								//GO 指令
				FreshMap(cMap, cInMessage, cOutMessage, probabilityTable);
				CulBestmove(cMap, cInMessage, cOutMessage, probabilityTable);
				fprintf(fp, "%s%s\n", "接受指令:", cOutMessage);
				fclose(fp);

				printPb(probabilityTable);
				cout << cOutMessage << endl;
				break;
			case 'R':								//RESULT 指令
				FreshMap(cMap, cInMessage, cOutMessage, probabilityTable);
				printPb(probabilityTable);
				break;
			case 'E':								//END 指令
				return 0;
			default:
				return 1;

			}
		}
		strcpy(cIn1, cInMessage);
		//	cin.getline(cInMessage,200);	//获取来自裁判系统的指令"START" 或 "RESULT" 或 "GO" 或 "END"

		

		while (1) {
			gets_s(cInMessage);
			if (cInMessage[0] >= 'A') {
				break;
			}
		}
		strcpy(cIn2, cInMessage);
	}
	return 0;
}
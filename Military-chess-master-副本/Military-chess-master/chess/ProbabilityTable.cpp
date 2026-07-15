#include "ProbabilityTable.h"

ProbabilityTable::~ProbabilityTable()
{
	fclose(fb);
}


void ProbabilityTable::printPb()
{
	fb = fopen("probability.txt", "a");

	fprintf(fb, "司令 ,军长 ,师长 ,旅长 ,团长 ,营长 ,连长 ,排长 ,工兵 ,地雷 ,炸弹 ,军旗     i,j,");

	for (int i = 0; i < 25; i++)
		for (int j = 0; j < 14; j++)
			fprintf(fb, "%-5d,", probabilityTable[i][j]);

	fprintf(fb, "\n");
}
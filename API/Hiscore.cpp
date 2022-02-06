/*
 * Hiscore.cpp
 *
 *  Created on: Oct 31, 2015
 *      Author: jonas
 */
#include "Hiscore.h"
#include <cstring>
#include <stdio.h>

HighScoreKeeper::HighScoreKeeper(const char* Filename)
{
	FILE *file;

	strcpy(myFileName, Filename);

	printf("HighScoreKeeper initializing (%s)...\n", myFileName);

	for(int i = 0; i < 100; i++)
	{
		myData.Scores[i] = 0;

		for(int j = 0; j < 3; j++)
		{
			myData.Names[i][j] = 0;
		}
	}

	file = fopen(myFileName, "rb");

	if(file != NULL)
	{
		fread(&myData, sizeof(Data), 1, file);
		fclose(file);

		printf("HighScoreKeeper read %d bytes.\n", sizeof(Data));
	}
	else
	{
		printf("Could not open file.\n");
	}
}

void HighScoreKeeper::Save(void)
{
	FILE *file;

	printf("HighScoreKeeper saving %s...\n", myFileName);

	file = fopen(myFileName, "wb");

	if(file != NULL)
	{
		fwrite((const void*)&myData, sizeof(Data), 1, file);
		fclose(file);

		printf("HighScoreKeeper wrote %d bytes.\n", sizeof(Data));
	}
	else
	{
		printf("Could not write file %s!\n", myFileName);
	}
}

int HighScoreKeeper::WillEnterPlace(unsigned int points)
{
	for(int i = 0; i < 100; i++)
	{
		if(points > myData.Scores[i]) return i;
	}
	return 100;
}

void HighScoreKeeper::Insert(char* Name, int points)
{
	for(int i = 98; i >= 0; i--)
	{
		myData.Scores[i + 1] = myData.Scores[i];
		myData.Names[i + 1][0] = myData.Names[i][0];
		myData.Names[i + 1][1] = myData.Names[i][1];
		myData.Names[i + 1][2] = myData.Names[i][2];

		if(myData.Scores[i] >= points)
		{
			myData.Scores[i + 1] = points;
			myData.Names[i + 1][0] = Name[0];
			myData.Names[i + 1][1] = Name[1];
			myData.Names[i + 1][2] = Name[2];
			Save();
			return;
		}
	}

	//Top position! Yay!

	myData.Scores[0] = points;
	myData.Names[0][0] = Name[0];
	myData.Names[0][1] = Name[1];
	myData.Names[0][2] = Name[2];

	Save();

}

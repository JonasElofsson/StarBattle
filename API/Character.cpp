/*
 * Character.cpp
 *
 *  Created on: Aug 6, 2015
 *      Author: jonas
 */
#include "Character.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

CharacterHandler::CharacterHandler(SoundHandler* SH, char* path)
{
	DIR           *d;
	struct dirent *dir;

	char Filename[100];

	srand (time(NULL));

	SampleSpeed = 44100;

	for(int i = 0; i < NrOfCharacters; i++)
	{
		Characters[i] = (Character*)0;
	}

	mySH = SH;

	printf("Character Handler loading speech...\n");

	d = opendir(path);
	if (d)
	{
	  while ((dir = readdir(d)) != NULL)
	  {
	    if(dir->d_name[0] != '.')
	    {
	    	int Character;
	    	int Line;
	    	int Variant;

	    	sscanf(dir->d_name, "%d_%d_%d.wav", &Character, &Line, &Variant);

	    	sprintf(Filename, "%s/%s", path, dir->d_name);

	    	fflush(stdout);

	    	AddVariant(Filename, Character, Line);

	    	printf("Returned.\n");

	    	fflush(stdout);
	    }
	  }

	  closedir(d);

	  printf("All lines loaded!\n");

	  Volume = 50;

	  myCurrentDialogLine = (DialogLine*)0;
	  isDoingDialogue = false;
	}
}

void CharacterHandler::StopDialogue(void)
{
	StoppingDialogue = true;
}

void CharacterHandler::ResetStats(void)
{
	for(int i = 0; i < NrOfCharacters; i++)
	{
		if(Characters[i])
		{
			Characters[i]->usage = 0;
			for(int j = 0; j < NrOfLines; j++)
			{
				if(Characters[i]->Lines[j])
				{
					for(int k = 0; k < NrOfVariants; k++)
					{
						Characters[i]->Lines[j]->usage[k] = 0;
					}
				}
			}
		}
	}
}

void CharacterHandler::DoDialog(void)
{
	static Sound *mySound = (Sound*)0;
	static DialogueState DS = WAITING;
	static int DelayCounter;

	switch(DS)
	{
		case WAITING:
			if(myCurrentDialogLine)
			{
				printf("Speaker: %d Line: %d\n", myCurrentDialogLine->Speaker, myCurrentDialogLine->Line); fflush(stdout);
				SayRandom(myCurrentDialogLine->Speaker, myCurrentDialogLine->Line);
				mySound = S;
				DS = TALKING;
				StoppingDialogue = false;
			}
		break;

		case TALKING:
			if(mySound->HasEnded())
			{
				DelayCounter = 0;
				DS = PAUSING;
			}
		break;

		case PAUSING:
			DelayCounter++;
			if(DelayCounter >= myCurrentDialogLine->Pause)
			{
				myCurrentDialogLine++;
				if(((myCurrentDialogLine->Line == 0) && (myCurrentDialogLine->Pause == 0) && (myCurrentDialogLine->Speaker == 0)) || StoppingDialogue)
				{
					myCurrentDialogLine = (DialogLine*)0;
					DS = WAITING;
					isDoingDialogue = false;
				}
				else
				{
					printf("Speaker: %d Line: %d\n", myCurrentDialogLine->Speaker, myCurrentDialogLine->Line); fflush(stdout);
					SayRandom(myCurrentDialogLine->Speaker, myCurrentDialogLine->Line);
					mySound = S;
					DS = TALKING;
				}
			}
		break;
	}
}


void CharacterHandler::SetVolume(int V)
{
	Volume = V;
}

void CharacterHandler::SetSampleSpeed(float S)
{
	SampleSpeed = S;
}

void CharacterHandler::AddVariant(char* file, int Ch, int Li)
{
	printf("%s %d %d...", file, Ch, Li);

	if(!Characters[Ch])
	{
		printf("Creating character.");
		Characters[Ch] = (Character*)malloc(sizeof(Character));

		for(int i = 0; i < NrOfLines; i++)
		{
			Characters[Ch]->Lines[i] = (Line*)0;
		}

		Characters[Ch]->usage = 0;
	}
	else
		printf("Character already created.");

	if(!Characters[Ch]->Lines[Li])
	{
		printf("Creating Line.");
		Characters[Ch]->Lines[Li] = (Line*)malloc(sizeof(Line));

		Characters[Ch]->Lines[Li]->Variants = 0;
	}
	else
		printf("Line already created.");

	printf("Loading sound [%s].", file);
	Characters[Ch]->Lines[Li]->Variant[Characters[Ch]->Lines[Li]->Variants] = new Sound(file, 44100);
	Characters[Ch]->Lines[Li]->usage[Characters[Ch]->Lines[Li]->Variants] = 0;
	Characters[Ch]->Lines[Li]->Variants++;

	printf("loaded.\n");
}

Sound* CharacterHandler::SayRandom(int aChar, int aLine)
{
	int SelectedV = 0;

	if(Characters[aChar]->Lines[aLine]->Variants > 1)
	{
		//Find the lowest usage lines
		Line * myLine = Characters[aChar]->Lines[aLine];

		int lowest = myLine->usage[0];
		for(int i = 0; i < myLine->Variants; i++)
		{
			if(myLine->usage[i] < lowest)
			{
				lowest = myLine->usage[i];
			}

			int LowList[NrOfVariants];
			int NrOfLows = 0;
			for(int i = 0; i < myLine->Variants; i++)
			{
				if(myLine->usage[i] == lowest)
				{
					LowList[NrOfLows] = i;
					NrOfLows++;
				}
			}
			SelectedV = LowList[rand() % NrOfLows];
		}

		for(int i = 0; i < myLine->Variants; i++)
		{
			if(myLine->usage[i] > 0)
			{
				myLine->usage[i]--;
			}
		}

		myLine->usage[SelectedV] = 1 + (myLine->Variants / 2);
	}

	printf(" Variant %d.", SelectedV); fflush(stdout);

	S = Characters[aChar]->Lines[aLine]->Variant[SelectedV];
	S->current_pos = 0;
	S->loop = false;
	S->speed = 100;
	S->volume = Volume;
	S->speed = SampleSpeed;

	mySH->Play(S);

	printf(" Playing.\n"); fflush(stdout);

	return S;
}

Sound* CharacterHandler::SayRandom(int aLine)
{
	int NrOfChars = 0;
	int CharList[NrOfCharacters];

	printf("Random speech, line %d.", aLine); fflush(stdout);

	for(int i = 0; i < NrOfCharacters; i++)
	{
		if(Characters[i])
		{
			if(Characters[i]->Lines[aLine])
			{
				CharList[NrOfChars] = i;
				NrOfChars++;
			}
		}
	}

	if(NrOfChars)
	{
		int SelectedC = CharList[0];
		int SelectedV = 0;

		if(NrOfChars > 1)
		{
			//Find out the lowest usage
			int lowest = Characters[CharList[0]]->usage;
			for(int i = 0; i < NrOfChars; i++)
			{
				if(Characters[CharList[i]]->usage < lowest)
				{
					lowest = Characters[CharList[i]]->usage;
				}
			}
			int LowList[NrOfCharacters];
			int NrOfLows = 0;
			for(int i = 0; i < NrOfChars; i++)
			{
				if(Characters[CharList[i]]->usage == lowest)
				{
					LowList[NrOfLows] = CharList[i];
					NrOfLows++;
				}
			}
			//Randomize which to use!
			SelectedC = LowList[rand() % NrOfLows];
		}

		for(int i = 0; i < NrOfChars; i++)
		{
			if(Characters[CharList[i]]->usage > 0)
			{
				Characters[CharList[i]]->usage--;
			}
		}

		Characters[SelectedC]->usage = 1 + (NrOfChars / 2);

		printf(" Character %d.", SelectedC); fflush(stdout);

		return SayRandom(SelectedC, aLine);
	}

	printf("Now we might crash...\n");
	return (Sound*)0;
}

void CharacterHandler::SayDialogue(DialogLine* DL)
{
	int NoLines = 0;

	//First check how many lines should be spoken

	while(!((DL[NoLines].Speaker == 0) && (DL[NoLines].Line == 0) && (DL[NoLines].Pause == 0)))
	{
		NoLines++;
	}

	//Now, how many speakers, and which?
	int Speakers[NrOfCharacters];
	int NoSpeakers = 0;

	for(int i = 0; i < NoLines; i++)
	{
		bool Found = false;

		for(int j = 0; j < NoSpeakers; j++)
		{
			if(Speakers[j] == DL[i].Speaker) Found = true;
		}

		if(!Found)
		{
			Speakers[NoSpeakers] = DL[i].Speaker;
			NoSpeakers++;
		}
	}

	//Now fix the DL list so that the speakers are numbered from 0 and up.

	for(int i = 0; i < NoLines; i++)
	{
		for(int j = 0; j < NoSpeakers; j++)
		{
			if(DL[i].Speaker == Speakers[j])
			{
				DL[i].Speaker = j;
			}
		}
	}

	//Make one list for each speaker with it's lines

	int SLines[NoSpeakers][NrOfLines];
	int NLines[NoSpeakers];

	for(int i = 0; i < NoSpeakers; i++)
	{
		NLines[i] = 0;
		for(int j = 0; j < NoLines; j++)
		{
			if(DL[j].Speaker == i)
			{
				SLines[i][NLines[i]] = DL[j].Line;
				NLines[i]++;
			}
		}
	}

	//Get a list of candidates for each speaker

	printf("Candidates:\n");

	int Candidates[NoSpeakers][NrOfCharacters];
	int NoCandidates[NoSpeakers];

	for(int i = 0; i < NoSpeakers; i++)
	{
		NoCandidates[i] = 0;

		for(int j = 0; j < NrOfCharacters; j++)
		{
			if(Characters[j])
			{
				if(CharacterHasLines(j, NLines[i], SLines[i]))
				{
					Candidates[i][NoCandidates[i]] = j;

					printf("Speaker:%d Character:%d\n", i, j);

					NoCandidates[i]++;
				}
			}
		}
	}


	printf("Before random:\n");

	for(int i = 0; i < NoSpeakers; i++)
	{
		for(int j = 0; j < NoCandidates[i]; j++)
		{
			printf("Speaker:%d Character:%d\n", i, Candidates[i][j]);
		}
	}

	//Now randomize the lists!

	for(int i = 0; i < NoSpeakers; i++)
	{
		for(int j = 0; j < NoCandidates[i]; j++)
		{
			int change = rand() % NoCandidates[i];
			int temp;
			temp = Candidates[i][change];
			Candidates[i][change] = Candidates[i][j];
			Candidates[i][j] = temp;
		}
	}

	printf("After random:\n");

	for(int i = 0; i < NoSpeakers; i++)
	{
		for(int j = 0; j < NoCandidates[i]; j++)
		{
			printf("Speaker:%d Character:%d\n", i, Candidates[i][j]);
		}
	}


	//Now go through the lists until we find a working setup

	bool OK;

	int Count[NoSpeakers];
	for(int i = 0; i < NoSpeakers; i++) Count[i] = 0;

	do
	{
		OK = true;

		for(int i = 0; i < NoSpeakers; i++)
		{
			Count[i]++;
			if(Count[i] < NoCandidates[i]) break;
			Count[i] = 0;
		}

		for(int i = 0; i < NoSpeakers; i++)
		{
			for(int j = 0; j < NoSpeakers; j++)
			{
				if((j != i) && (Candidates[i][Count[i]] == Candidates[j][Count[j]]))
				{
					OK = false;
				}
			}
		}

		int Sum = 0;
		for(int i = 0; i < NoSpeakers; i++)
		{
			Sum += Count[i];
		}

		if(Sum == 0) break;

	}while(!OK);

	if(!OK)
	{
		printf("Dialog failed!\n");
		return;
	}

	isDoingDialogue = true;

	printf("Count:\n");
	for(int i = 0; i < NoSpeakers; i++)
	{
		printf("C %d:%d\n", i, Count[i]);
	}

	for(int i = 0; i < NoLines; i++)
	{
		printf("Speaker %d -> %d\n", DL[i].Speaker, Candidates[DL[i].Speaker][Count[DL[i].Speaker]]);
		DL[i].Speaker = Candidates[DL[i].Speaker][Count[DL[i].Speaker]];
		printf("L: %d Line: %d Character: %d\n", i, DL[i].Line, DL[i].Speaker); fflush(stdout);
	}

	myCurrentDialogLine = DL;

}

bool CharacterHandler::CharacterHasLine(int Character, int Line)
{
	if(Characters[Character])
	{
		if(Characters[Character]->Lines[Line])
		{
			return true;
		}
	}
	return false;
}

bool CharacterHandler::CharacterHasLines(int Character, int NoLines, int *Lines)
{
	for(int i = 0; i < NoLines; i++)
	{
		if(!CharacterHasLine(Character, Lines[i])) return false;
	}

	return true;
}

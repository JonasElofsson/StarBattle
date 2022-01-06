/*
 * Character.h
 *
 *  Created on: Aug 6, 2015
 *      Author: jonas
 */

#ifndef CHARACTER_H_
#define CHARACTER_H_

#include "Sound.h"

#define NrOfCharacters 20
#define NrOfLines 100
#define NrOfVariants 15


class CharacterHandler
{
public:
	typedef struct Line_
	{
		int Variants;
		Sound* Variant[NrOfVariants];
		int usage[NrOfVariants];
	}Line;

	typedef struct Character_
	{
		Line* Lines[NrOfLines];
		int usage;
	}Character;

	typedef struct DialogueLine_
	{
		int Speaker;
		int Line;
		int Pause;
	}DialogLine;

	typedef enum DialogueState_ {WAITING, TALKING, PAUSING} DialogueState;

	SoundHandler* mySH;

	Character* Characters[NrOfCharacters];

	DialogLine *myCurrentDialogLine;

	int Volume;

	Sound* S;

	bool isDoingDialogue;
	bool StoppingDialogue;

	float SampleSpeed;

	CharacterHandler(SoundHandler* SH, char* path);

	void SetVolume(int V);
	void SetSampleSpeed(float S);
	void AddVariant(char* file, int Character, int Line);

	Sound* SayRandom(int aLine);
	Sound* SayRandom(int aChar, int aLine);
	void SayDialogue(DialogLine* DL);
	void StopDialogue(void);

	bool CharacterHasLine(int Character, int Line);
	bool CharacterHasLines(int Character, int NoLines, int *Lines);

	void DoDialog(void);

	void ResetStats(void);
};


#endif /* CHARACTER_H_ */


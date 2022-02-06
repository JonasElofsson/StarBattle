/*
 * Hiscore.h
 *
 *  Created on: Oct 31, 2015
 *      Author: jonas
 */

#ifndef HISCORE_H_
#define HISCORE_H_

class HighScoreKeeper
{
public:

	typedef struct _Data
	{
		char Names[100][3];
		unsigned int Scores[100];
	}Data;

	Data myData;

	HighScoreKeeper(const char* Filename);

	char myFileName[1000];

	void Save(void);
	int WillEnterPlace(unsigned int points);
	void Insert(char* Name, int points);


};



#endif /* HISCORE_H_ */

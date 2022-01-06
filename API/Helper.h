/*
 * Helper.h
 *
 *  Created on: May 10, 2015
 *      Author: jonas
 */

#ifndef HELPER_H_
#define HELPER_H_

#include "PinHW.h"
#include "Sprite.h"


#ifdef JEATII

#define Nr_Of_Sprites 256
#define Nr_Of_Shapes 512

#else

#define Nr_Of_Sprites 256
#define Nr_Of_Shapes 255

#endif

typedef struct Sh
{
	int isUsed;
	SpriteShape* SS;
	int ShapeNr;
	bool isUsedThisFrame;
}ShapeInfo;

typedef struct fPos_
{
	float x;
	float y;
}fPos;


class Helper
{
public:

	static unsigned int FirstShape;
	static unsigned int LastShape;
	static unsigned int ShapeCounter;

	static char* SpriteIsFree;//[Nr_Of_Sprites];
	static ShapeInfo* Shapes;//[Nr_Of_Shapes];

	static void Init(VideoHW* aVH);

	static int GetSprite(void);
	static void PutSprite(int SpriteNr);

	static int GetShape(SpriteShape* SS, int ShapeNr);
	static int UploadShapeIfNeeded(SpriteShape* SS, int ShapeNr);
	static void PutShape(int ShapeNr);
	static void UnlockShapes(void);

	static void Info(void);

	static double GetAngle(float X1, float Y1, float X2, float Y2);
	static double GetDistance(float X1, float Y1, float X2, float Y2);

};

#endif /* HELPER_H_ */

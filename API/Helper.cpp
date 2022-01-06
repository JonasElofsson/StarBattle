/*
 * Helper.cpp
 *
 *  Created on: May 10, 2015
 *      Author: jonas
 */

#include "Helper.h"
#include <math.h>
#include <stdlib.h>

char* Helper::SpriteIsFree;//[Nr_Of_Sprites];
ShapeInfo* Helper::Shapes;//[Nr_Of_Shapes];

unsigned int Helper::FirstShape;
unsigned int Helper::LastShape;
unsigned int Helper::ShapeCounter;

void Helper::Init(VideoHW* aVideoHW)
{

	FirstShape = 0;
	LastShape = 127;

	ShapeCounter = FirstShape;

	SpriteIsFree = (char*)malloc(Nr_Of_Sprites);
	Shapes = (ShapeInfo*)malloc(sizeof(ShapeInfo) * Nr_Of_Shapes);

	for(int i = 0; i < Nr_Of_Sprites; i++)
	{
		SpriteIsFree[i] = 1;
		aVideoHW->setSprite(i, 0, 0, 0, 0, 0);
		aVideoHW->setSpriteWindow(i, 0, 0, 319, 239);
	}

	for(int i = 0; i < Nr_Of_Shapes; i++)
	{
		Shapes[i].SS = (SpriteShape*)0;
		Shapes[i].ShapeNr = -1;
		Shapes[i].isUsed = 0;
		Shapes[i].isUsedThisFrame = false;
	}
}

int Helper::GetSprite(void)
{
	for(int i = 0; i < Nr_Of_Sprites; i++)
	{
		if(SpriteIsFree[i] > 0)
		{
			SpriteIsFree[i] = 0;
//			printf("Sprite %d returned.\n", i);
			return i;
		}
//		printf("S:%d %d\n", i, SpriteIsFree[i]);
	}
	printf("Warning! Out of sprites!\n");
	return 0; //This will not be good...
}

void Helper::PutSprite(int SpriteNr)
{
	SpriteIsFree[SpriteNr] = 1;
}

int Helper::GetShape(SpriteShape* SS, int ShapeNr)
{
	for(int i = FirstShape; i <= LastShape; i++)
	{
		if((Shapes[i].SS == SS) && (Shapes[i].ShapeNr == ShapeNr))
		{
			Shapes[i].isUsed++;
			return i; //Already had this in RAM!
		}
	}

	for(int i = FirstShape; i <= LastShape; i++)
	{
		ShapeCounter++;

		if(ShapeCounter > LastShape) ShapeCounter = FirstShape;

		if((Shapes[ShapeCounter].isUsed == 0) && (Shapes[ShapeCounter].isUsedThisFrame == false)) break; //This one is free
	}

	if(Shapes[ShapeCounter].isUsed != 0)printf("Warning!! Out of shapes!\n");

	Shapes[ShapeCounter].SS = SS;
	Shapes[ShapeCounter].ShapeNr = ShapeNr;
	Shapes[ShapeCounter].isUsed = 1;

	return ShapeCounter;
}

int Helper::UploadShapeIfNeeded(SpriteShape* SS, int ShapeNr)
{
	int HWShapeNr = GetShape(SS, ShapeNr);

	if(Shapes[HWShapeNr].isUsed == 1) SS->UploadShape(ShapeNr, HWShapeNr);

	return HWShapeNr;
}

void Helper::PutShape(int HWShapeNr)
{
	//printf("PS %d", HWShapeNr);
	if(Shapes[HWShapeNr].isUsed > 0) Shapes[HWShapeNr].isUsed--;
	else Shapes[HWShapeNr].isUsed = 0;
	Shapes[HWShapeNr].isUsedThisFrame = true;
}

void Helper::UnlockShapes(void)
{
	for(int i = FirstShape; i <= LastShape; i++)
	{
		Shapes[i].isUsedThisFrame = false;
	}
}

void Helper::Info(void)
{
	int j = 0;

	printf("Helper info:\nUsed sprites:");

	for(int i = 0; i < Nr_Of_Sprites; i++)
	{
		if(SpriteIsFree[i] != 0)
		{
			printf("F");
		}
		else
		{
			j++;
			printf("*");
		}
	}

	printf(" (%d)\n", j);

	j = 0;
	for(int i = 0; i < Nr_Of_Shapes; i++)
	{
		if(Shapes[i].isUsed != 0)
		{
			j++;
			printf("ShapeRAM:%03d Shape:%04d (%d)\n", i, Shapes[i].ShapeNr, Shapes[i].isUsed);
		}
	}

	printf("Used shapes:%d\n", j);
}

double Helper::GetAngle(float X1, float Y1, float X2, float Y2)
{
	if((X1 == X2) && (Y1 == Y2)) return 0;
	return atan2(Y1 - Y2, X1 - X2);
}

double Helper::GetDistance(float X1, float Y1, float X2, float Y2)
{
	return sqrt(((X1 - X2) * (X1 - X2)) + ((Y1 - Y2) * (Y1 - Y2)));
}

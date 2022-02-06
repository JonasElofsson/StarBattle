/*
 * Lamphandler.cpp
 *
 *  Created on: Feb 06, 2022
 *      Author: jonas
 */

#include "LampHandler.h"
#include <string.h>
#include <stdio.h>
#include <math.h>

void Lamp::Tick()
{
    switch(LS)
    {
        case On:
            PDW->Lamps[No] = 0xFF;
        break;

        case Off:
            PDW->Lamps[No] = 0;
        break;

        case Twinkle:
            if(TwinkleCounter < TwinkleOn)
            {
                PDW->Lamps[No] = 0xFF;
            }
            else
            {
                PDW->Lamps[No] = 0;
            }
            TwinkleCounter++;
            if(TwinkleCounter > (TwinkleOn + TwinkleOff))
            {
                TwinkleCounter = 0;
            }
        break;
    }
}

LampHandler::LampHandler(PinData_write* pdw)
{
    PDW = pdw;

    for(int i = 0; i < 64; i++) Lamps[i] = NULL;

}

void LampHandler::Tick()
{
    for(int i = 0; i < 64; i++)
    {
        if(Lamps[i] != NULL)
        {
            Lamps[i]->Tick();
        }
    }
}

void LampHandler::AddLamp(int No, int PosX, int PosY, const char* Name)
{
    Lamp* L = new Lamp();
    L->LS = Off;
    L->Name = (char*)Name;
    L->No = No;
    L->PDW = PDW;
    L->PosX = PosX;
    L->PosY = PosY;
    L->TwinkleCounter = 0;
    L->TwinkleOff = 20;
    L->TwinkleOn = 20;

    Lamps[No] = L;

    L->Tick();    
}

Lamp* LampHandler::GetLamp(const char* Name)
{
    for(int i = 0; i < 64; i++)
    {
        if(Lamps[i] != NULL)
        {
            if(strcmp(Name, Lamps[i]->Name) == 0) return Lamps[i];
        }
    }

    printf("Lamp search failed! [%s] Application might crash...\n", Name);
    return NULL;
}

int LampHandler::GetDistance(int X1, int Y1, int X2, int Y2)
{
	return (int)(sqrt((double)(((X1 - X2) * (X1 - X2)) + ((Y1 - Y2) * (Y1 - Y2)))));
}

void LampHandler::AllPower(int Power)
{
    for(int i = 0; i < 64; i++)
    {
        if(Lamps[i] != NULL)
        {
            PDW->Lamps[i] = Power;
        }
    }
}


void LampHandler::FilteredPower(int Power)
{
    for(int i = 0; i < 64; i++)
    {
        if(Lamps[i] != NULL)
        {
            if(Filter[i])
            {
                PDW->Lamps[i] = Power;
            }
        }
    }
}


void LampHandler::Filter_closer_than(int Distance, int X, int Y)
{
    for(int i = 0; i < 64; i++)
    {
        Filter[i] = 0;
        if(Lamps[i] != NULL)
        {
            if(GetDistance(X, Y, Lamps[i]->PosX, Lamps[i]->PosY) < Distance)
            {
                Filter[i] = 1;
            }
        }
    }
}

void LampHandler::Filter_left_of(int X)
{
    for(int i = 0; i < 64; i++)
    {
        Filter[i] = 0;
        if(Lamps[i] != NULL)
        {
            if(Lamps[i]->PosX < X)
            {
                Filter[i] = 1;
            }
        }
    }
}

void LampHandler::Filter_under(int Y)
{
    for(int i = 0; i < 64; i++)
    {
        Filter[i] = 0;
        if(Lamps[i] != NULL)
        {
            if(Lamps[i]->PosY < Y)
            {
                Filter[i] = 1;
            }
        }
    }
}

void LampHandler::InvertFilter(void)
{
    for(int i = 0; i < 64; i++)
    {
        if(Lamps[i] != NULL)
        {
            Filter[i]++;
            Filter[i] &= 0x01;
        }
    }
}

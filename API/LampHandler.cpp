/*
 * Lamphandler.cpp
 *
 *  Created on: Feb 06, 2022
 *      Author: jonas
 */

#include "LampHandler.h"
#include <string.h>
#include <stdio.h>

void Lamp::Tick()
{
    switch(LS)
    {
        case On:
            PDW->Lamps[No] = 1;
        break;

        case Off:
            PDW->Lamps[No] = 0;
        break;

        case Twinkle:
            if(TwinkleCounter < TwinkleOn)
            {
                PDW->Lamps[No] = 1;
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

void LampHandler::AddLamp(int No, int PosX, int PosY, char* Name)
{
    Lamp* L = new Lamp();
    L->LS = Off;
    L->Name = Name;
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

Lamp* LampHandler::GetLamp(char* Name)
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
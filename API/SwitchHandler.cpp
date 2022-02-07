/*
 * Lamphandler.cpp
 *
 *  Created on: Feb 06, 2022
 *      Author: jonas
 */

#include "SwitchHandler.h"
#include <string.h>
#include <stdio.h>
/*
class SwitchHandler
{
    public:
    Switch* Switches[64]; 
    
    PinData_read* PDR;

    SwitchHandler(PinData_read* pdr);

    int Tick();

    void SetDelay(int Switch, int delay);
    void SetPoints(int Switch, int points);
    void SetAll(int Switch, int delay, int points);
    
};*/

SwitchHandler::SwitchHandler(PinData_read* pdr)
{
    PDR = pdr;

    for(int i = 0; i < 64; i++)
    {
        Switches[i] = new Switch();
        Switches[i]->Delay = 10;
        Switches[i]->Points = 0;
        Switches[i]->LastValue = 0;
        Switches[i]->TCounter = 0;
        Switches[i]->isActive = 0;
    }
}

int SwitchHandler::Tick(void)
{
    int Points = 0;

    for(int i = 0; i < 64; i++)
    {
        Switches[i]->isActive = 0;

        if(Switches[i]->TCounter > 0)
        {
            Switches[i]->TCounter--;
        }
        else
        {
            if(PDR->Switches[i])
            {
                Points += Switches[i]->Points;
                Switches[i]->TCounter = Switches[i]->Delay;
                Switches[i]->isActive = 1;
            }
        }
    }

    return Points;
}



void SwitchHandler::SetDelay(int SwitchNo, int delay)
{
    Switches[SwitchNo]->Delay = delay;
}

void SwitchHandler::SetPoints(int SwitchNo, int Points)
{
    Switches[SwitchNo]->Points = Points;
}

void SwitchHandler::SetAll(int SwitchNo, int delay, int Points)
{
    Switches[SwitchNo]->Delay = delay;
    Switches[SwitchNo]->Points = Points;
}

int SwitchHandler::isActive(int SwitchNo)
{
    return PDR->Switches[SwitchNo];
}

int SwitchHandler::Edge(int SwitchNo)
{
    return Switches[SwitchNo]->isActive;
}
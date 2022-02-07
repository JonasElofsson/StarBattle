/*
 * Lamphandler.cpp
 *
 *  Created on: Feb 06, 2022
 *      Author: jonas
 */

#include "DirectInHandler.h"
#include <string.h>
#include <stdio.h>

DirectInputHandler::DirectInputHandler(PinData_read* pdr)
{
    PDR = pdr;

    for(int i = 0; i < 8; i++)
    {
        Switches[i] = new DISwitch();
        Switches[i]->Delay = 10;
        Switches[i]->Points = 0;
        Switches[i]->LastValue = 0;
        Switches[i]->TCounter = 0;
        Switches[i]->isActive = 0;
    }
}

int DirectInputHandler::Tick(void)
{
    int Points = 0;

    for(int i = 0; i < 8; i++)
    {
        Switches[i]->isActive = 0;

        if(Switches[i]->TCounter > 0)
        {
            Switches[i]->TCounter--;
        }
        else
        {
            if(PDR->DirectIn & (0x01 << i))
            {
                Points += Switches[i]->Points;
                Switches[i]->TCounter = Switches[i]->Delay;
                Switches[i]->isActive = 1;
            }
        }
    }

    return Points;
}



void DirectInputHandler::SetDelay(int SwitchNo, int delay)
{
    Switches[SwitchNo]->Delay = delay;
}

void DirectInputHandler::SetPoints(int SwitchNo, int Points)
{
    Switches[SwitchNo]->Points = Points;
}

void DirectInputHandler::SetAll(int SwitchNo, int delay, int Points)
{
    Switches[SwitchNo]->Delay = delay;
    Switches[SwitchNo]->Points = Points;
}

int DirectInputHandler::isActive(int SwitchNo)
{
    return PDR->Switches[SwitchNo];
}

int DirectInputHandler::Edge(int SwitchNo)
{
    return Switches[SwitchNo]->isActive;
}
/*
 * SwitchHandler.h
 *
 *  Created on: Feb 06, 2022
 *      Author: jonas
 */

#ifndef SWITCHHANDLER_H_
#define SWITCHHANDLER_H_

#include "PinHW.h"

class Switch
{
    public:
        int Points;
        int Delay;
        int LastValue;
        int TCounter;
        int isActive;
};

class SwitchHandler
{
    public:
    Switch* Switches[64]; 
    
    PinData_read* PDR;

    SwitchHandler(PinData_read* pdr);

    int Tick();

    void SetDelay(int SwitchNo, int delay);
    void SetPoints(int SwitchNo, int points);
    void SetAll(int SwitchNo, int delay, int points);
    int isActive(int SwitchNo);
    int Edge(int SwitchNo);
};

#endif
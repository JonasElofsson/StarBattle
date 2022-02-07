/*
 * SwitchHandler.h
 *
 *  Created on: Feb 06, 2022
 *      Author: jonas
 */

#ifndef DIHANDLER_H_
#define DIHANDLER_H_

#include "PinHW.h"

class DISwitch
{
    public:
        int Points;
        int Delay;
        int LastValue;
        int TCounter;
        int isActive;
};

class DirectInputHandler
{
    public:
    DISwitch* Switches[8]; 
    
    PinData_read* PDR;

    DirectInputHandler(PinData_read* pdr);

    int Tick();

    void SetDelay(int SwitchNo, int delay);
    void SetPoints(int SwitchNo, int points);
    void SetAll(int SwitchNo, int delay, int points);
    int isActive(int SwitchNo);
    int Edge(int SwitchNo);
};

#endif
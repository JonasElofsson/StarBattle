/*
 * Lamphandler.h
 *
 *  Created on: Feb 06, 2022
 *      Author: jonas
 */

#ifndef LAMPHANDLER_H_
#define LAMPHANDLER_H_

#include "PinHW.h"

enum LampState {On, Off, Twinkle};

class Lamp
{
    public:
        int No = 0;
        int PosX = 0;
        int PosY = 0;

        LampState LS = Off;
        int TwinkleOn = 15;
        int TwinkleOff = 15;

        int TwinkleCounter = 0;

        char* Name;

        PinData_write* PDW;

        void Tick();

};

class LampHandler
{
    public:
    Lamp* Lamps[64]; 

    PinData_write* PDW;

    LampHandler(PinData_write* pdw);

    void AddLamp(int No, int PosX, int PosY, char* Name);
    void Tick();

    Lamp* GetLamp(char* Name);

};

#endif
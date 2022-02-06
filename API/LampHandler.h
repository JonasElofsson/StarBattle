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
    int Filter[64];
    PinData_write* PDW;

    LampHandler(PinData_write* pdw);

    void AddLamp(int No, int PosX, int PosY, const char* Name);
    void Tick();

    Lamp* GetLamp(const char* Name);

    int GetDistance(int X1, int Y1, int X2, int Y2);

    void Filter_closer_than(int Distance, int X, int Y);
    void Filter_left_of(int X);
    void Filter_under(int Y);
    void InvertFilter(void);    
    void AllPower(int Power);
    void FilteredPower(int Power);
    
};

#endif
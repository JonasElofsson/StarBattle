/*
 * CoilHandler.h
 *
 *  Created on: Feb 06, 2022
 *      Author: jonas
 */

#ifndef COILHANDLER_H_
#define COILHANDLER_H_

#include "PinHW.h"

class Coil
{
    public:
        char* Name;
        int No;

};

class QueueItem
{
    public:
    Coil* aCoil;
    int Delay;
};

class CoilHandler
{
    public:
    Coil* Coils[64]; 
    QueueItem* Queue[100];
    int QueueRead = 0;
    int QueueWrite = 0;

    PinData_write* PDW;

    CoilHandler(PinData_write* pdw);

    void AddCoil(int No, const char* Name);
    void Tick();

    Coil* GetCoil(const char* Name);

    void EnableCoil(const char* Name, int delay);
    void EnableCoil(int No, int delay);
};

#endif
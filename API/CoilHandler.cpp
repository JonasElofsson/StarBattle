/*
 * CoilHandler.cpp
 *
 *  Created on: Feb 06, 2022
 *      Author: jonas
 */

#include "CoilHandler.h"
#include <string.h>
#include <stdio.h>

CoilHandler::CoilHandler(PinData_write* pdw)
{
    PDW = pdw;

    for(int i = 0; i < 100; i++) Queue[i] = new QueueItem();
    for(int i = 0; i < 64; i++) Coils[i] = NULL;
    
    QueueRead = 0;
    QueueWrite = 0;
}

void CoilHandler::Tick()
{
    if(QueueRead != QueueWrite)
    {
        PDW->Coils_L = 0;
        PDW->Coils_H = 0;
        
        if(Queue[QueueRead]->Delay > 0)
        {
            Queue[QueueRead]->Delay--;
            int No = Queue[QueueRead]->aCoil->No;
            PDW->Coils_L = 0x01 << (No & 0x0F);
            PDW->Coils_H = 0x01 << ((No & 0xF0) >> 4);
        }
        else
        {
            QueueRead++;
            if(QueueRead >= 100) QueueRead = 0;
        }
    }   
}

void CoilHandler::AddCoil(int No, const char* Name)
{
    Coil* C = new Coil();
    C->Name = (char*)Name;
    C->No = No;
    
    Coils[No] = C;
}

Coil* CoilHandler::GetCoil(const char* Name)
{
    for(int i = 0; i < 64; i++)
    {
        if(Coils[i] != NULL)
        {
            if(strcmp(Name, Coils[i]->Name) == 0) return Coils[i];
        }
    }

    printf("Coil search failed! [%s] Application might crash...\n", Name);
    return NULL;
}

void CoilHandler::EnableCoil(const char* Name, int delay)
{
    Coil* aCoil = GetCoil(Name);
        
    Queue[QueueWrite]->aCoil = aCoil;
    Queue[QueueWrite]->Delay = delay;

    QueueWrite++;
    if(QueueWrite >= 100) QueueWrite = 0;
}
    
void CoilHandler::EnableCoil(int No, int delay)
{
    Queue[QueueWrite]->aCoil = Coils[No];
    Queue[QueueWrite]->Delay = delay;

    QueueWrite++;
    if(QueueWrite >= 100) QueueWrite = 0;
}
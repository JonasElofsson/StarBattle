#include <stdio.h>
#include "API/PinHW.h"
#include "StarBattle.h"


int main(void)
{
    PinData_read PDR;
    PinData_write PDW;

    printf("SoundHandler\n");
    SoundHandler* SH = new SoundHandler();
    printf("PinHW\n");
    PinHW* PHW = new PinHW();
    PHW->SH = SH;

    printf("Sound\n");
    Sound* GetHim = new Sound("Sounds/Get_him.wav", 44100);

    printf("Play\n");
    SH->Play(GetHim);

    printf("UpdateSound\n");
    PHW->UpdateSound();
    
    printf("UpdatePin\n");
    PHW->UpdatePin(&PDW, &PDR);
    
    printf("Alive!\n");


}
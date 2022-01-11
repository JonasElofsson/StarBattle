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
    Sound* GetHim = new Sound("Sounds/Credits_40.wav", 44100);

    printf("Play\n");
    SH->Play(GetHim);

    printf("UpdateSound\n");
    PHW->UpdateSound();
    
    printf("UpdatePin\n");
    PHW->UpdatePin(&PDW, &PDR);
    
    printf("Alive!\n");

    int lamp = 0;
    int step = 0;

    int coils = 0;

    while(1)
    {
        printf("Switches:\n");
        for(int i = 0; i < 8; i++)
        {
            for(int j = 0; j < 8; j++)
            {
                printf("%02X ", PDR.Switches[j + (i*8)]);
            }
            printf("\n");
        }

        printf("\nDirect in: %02X\n", PDR.DirectIn);            

        for(int i = 0; i < 5; i++)
        {
            PHW->WaitForSync();
            PHW->UpdateSound();
        }

        for(int i = 0; i < 64; i++)
        {
            PDW.Lamps[i] = 0;
        }

        char steps[8] = {0x40, 0x80, 0xC0, 0xC0, 0xC0, 0x80, 0x40, 0x00};
        char lamps[4] = {0x00, 0x08, 0x01, 0x09};

        PDW.Lamps[lamps[lamp]] = steps[step];

        step++;
        if(step == 8)
        {
            step = 0;
            lamp++;
            if(lamp == 4) lamp = 0;
        } 

        for(int i = 0; i < 8; i++)
        {
            PDW.DirectOut[i] = 0xC7;
        }

        PDW.Coils_L = coils;
        PDW.Coils_H = 0;

        coils++;
        if(coils >= 256) coils = 0;

        PHW->UpdatePin(&PDW, &PDR);
    }
}
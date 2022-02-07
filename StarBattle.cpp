#include <stdio.h>
#include "API/PinHW.h"
#include "API/GfxHandler.h"
#include "API/LampHandler.h"
#include "API/Hiscore.h"
#include "API/CoilHandler.h"
#include "API/SwitchHandler.h"
#include "API/DirectInHandler.h"
#include "StarBattle.h"


int main(void)
{
    PinData_read PDR;
    PinData_write PDW;

    SwitchHandler* SwH = new SwitchHandler(&PDR);
    
    DirectInputHandler* DIH = new DirectInputHandler(&PDR);

    CoilHandler* CH = new CoilHandler(&PDW);
    CH->AddCoil(0, "Coil0");
    CH->AddCoil(1, "Coil1");

    HighScoreKeeper* HSK = new HighScoreKeeper("/home/pi/StarBattleHighscores");  

    LampHandler* LH = new LampHandler(&PDW);
    LH->AddLamp(5, 10, 30, "Hej");
    LH->AddLamp(30, 700, 600, "Hopp");

    LH->GetLamp("Hej")->LS = Twinkle;
    LH->GetLamp("Hopp")->LS = On;


    printf("SoundHandler\n");
    SoundHandler* SH = new SoundHandler();
    printf("PinHW\n");
    PinHW* PHW = new PinHW();
    PHW->SH = SH;

    GfxHandler* GH = new GfxHandler(PHW);

    Bitmap* JonaseBM = GH->AddBitmap("Bitmaps/Jonase_256x32x17.bmp", false);
    Bitmap* WhiteBM = GH->AddBitmap("Bitmaps/border.bmp", false);
    WhiteBM->UploadBitmap(0, 0, 0, 0, 128, 32);
    Bitmap* BadPac20x20x14 = GH->AddBitmap("Bitmaps/Bad_pacman.bmp", false);
    Font* F5x5 = GH->AddFont("Bitmaps/5x5_font.bmp", 5, 5, "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890.,!? ");
    Font* F10x10 = GH->AddFont("Bitmaps/Font_10x10.bmp", 10, 10, "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789., ");
    
    int L = F10x10->PLenght((char*)"BU");
    printf("Jonas:%d\n", L);

    Bitmap* aBM = new Bitmap(128, 32, PHW);
    WhiteBM->PutBitmap(aBM, 0, 0, 0);
    int tX = (128 - L) / 2;
    F10x10->BPrintString(aBM, (char*)"JONAS", tX, 11);

    printf("Distance:%d\n", LH->GetDistance(10, 10, 20, 20));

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

    int Adr = 0x1000;

    int frame = 0;
    int buffer = 0;

    //JonaseBM->UploadBitmap(0, 0, 0, 0, 256, 32);
    //JonaseBM->UploadBitmap(0, 0, 0, 32, 256, 32);

    int JX = 0, JY = 0;
    int MX = 2, MY = 1;

    int PacX = -20;

    int PacF = 0;

    CH->EnableCoil("Coil0", 60);
    CH->EnableCoil(1, 60);
    
    while(1)
    {
        LH->Tick();

        SwH->Tick();
        DIH->Tick();

        CH->Tick();
        printf("Switches:\n");
        for(int i = 0; i < 8; i++)
        {
            for(int j = 0; j < 8; j++)
            {
                //printf("%02X ", PDR.Switches[j + (i*8)]);
            }
            //printf("\n");
        }

        printf("\nDirect in: %02X\n", PDR.DirectIn);            

        for(int i = 0; i < 1; i++)
        {
            PHW->UpdateSound();
            PHW->WaitForSync();
            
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

        buffer++;
        if(buffer >= 2) buffer = 0;

        frame++;
        if(frame == 17) frame = 0;
        if(coils % 2 == 0) 
        {
            JX += MX;
            JY += MY;

            if(JX > 128 - L) MX *= -1;
            if(JX < 0) MX *= -1;

            if(JY > 22) MY *= -1;
            if(JY < 0) MY *= -1;
        }

        

        if(coils % 2 == 0) PacX++;
        if(PacX >= 130) PacX = -20;
        PacF++;
        if(PacF >= 14) PacF = 0;

        WhiteBM->PutBitmap(aBM, 0, 0, 0);
        F10x10->BPrintString(aBM, (char*)"ABCDEFGHIJKL", JX, JY - 11);
        F10x10->BPrintString(aBM, (char*)"GURKA E GOTT", JX, JY);
        F10x10->BPrintString(aBM, (char*)"SA E DE ME DE", JX, JY + 11);
        F5x5->BPrintString(aBM, (char*)"CREDITS 20", 30, 20);
        F5x5->BPrintString(aBM, (char*)"MNOPQRSTUVWXYZ", 15, 5);
        BadPac20x20x14->PutBitmap(aBM, 0, PacF * 20, PacX, 6, 20, 20, 1);
        F5x5->BPrintString(aBM, (char*)"ABCDEFGHIJKL", 25, 13);


        //JonaseBM->UploadBitmap(0, frame*32, 0, buffer * 32, 256, 32);
        aBM->UploadBitmap(0, 0, 0, 0, 128, 32);
    
        //if(coils % 2 == 0) PDW.HUB75_Y_Offset++;
        //PDW.HUB75_Y_Offset = 32 * buffer;
        PDW.HUB75_Y_Offset = 0;
        //if(coils % 3 == 0) PDW.HUB75_X_Offset++;
        PDW.HUB75_X_Offset = 0;

        PHW->UpdatePin(&PDW, &PDR);

        unsigned char Screen[16] = {0xFC, 0xA8, 0x54, 0xC0, 0x80, 0x40, 0x30, 0x20, 0x10, 0x0C, 0x08, 0x04, 0xFF, 0x80, 0x40, 0x08};
        //PHW->write_data(Adr, Screen, 16, 4, 0);
        //Adr++;
        if(Adr >= 0x5000) Adr = 0x1000;

        printf("Coils: %04X\n", coils);
    }
}
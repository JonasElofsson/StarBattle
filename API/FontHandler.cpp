#include "FontHandler.h"
#include <stdio.h>
#include <stdlib.h>
#include <cstring>
#include "PinHW.h"
#include "Bitmap.h"

Font::Font(const char* filename, PinHW* pHW, int SizeX, int SizeY, const char *UsedCharacters)
{
    int NrOfCharacters;
    int FontCounter;

    int PValue[256]; //X size of each character

    HW = pHW;
  
    Size_X = SizeX;
    Size_Y = SizeY;
    
    FILE *file;
    
    for(int i = 0; i < 256; i++)
    {
      FD[i] = (unsigned char*)0;
    }
    
    file = fopen(filename, "rb");
    
    unsigned short Signature;
    
    fread((void*)&Signature, 2, 1, file);
    
    fread((void*)&BMP_H, sizeof(BMP_Header), 1, file);
    
    printf("File     :    %s\n", filename);
    printf("File size:    %d\n", BMP_H.FileSize);
    printf("Offset   :    %d\n", BMP_H.FileOffsetToPixelArray);
    printf("Width    :    %d\n", BMP_H.ImageWidth);
    printf("Height   :    %d\n", BMP_H.ImageHeight);
    printf("No of colors: %d\n", BMP_H.ColorsInColorTable);
    printf("Bits p px:    %d\n", BMP_H.Planes_BitsPerPixel & 0x0000FFFF);
    printf("Planes   :    %d\n", BMP_H.Planes_BitsPerPixel >> 16);
    printf("Font size:    %d, %d\n", SizeX, SizeY);
    //Now read the color table 
    fseek(file, BMP_H.DIBHeaderSize + 14, SEEK_SET);
    
    fread((void*)&Color, sizeof(unsigned int), 256, file);
    
    NrOfCharacters = BMP_H.ImageHeight / Size_Y;
    
    printf("Reading %d font characters..", NrOfCharacters);
    
    int remainder = 4 - (Size_X % 4);
    if(remainder == 4) remainder = 0;

    printf("Rem:%d\n", remainder);
    //The damn BMP is upside-down!
    
    for(FontCounter = 0; FontCounter < NrOfCharacters; FontCounter++)
    {
      unsigned char CurrentCharacter = UsedCharacters[FontCounter];
      printf("\n%c:\n", CurrentCharacter);
      FD[CurrentCharacter] = (unsigned char*)malloc(Size_X * Size_Y);
      for(int row = 0; row < Size_Y; row++)
      {
				int FilePos = BMP_H.FileOffsetToPixelArray + ((NrOfCharacters - FontCounter - 1) * (Size_X + remainder) * Size_Y) + ((Size_Y - row - 1) * (Size_X + remainder));
				fseek(file, FilePos, SEEK_SET);
				fread(((void*)&(FD[CurrentCharacter][row * Size_X])), Size_X, 1, file);
				if(FD[CurrentCharacter][row * Size_X]) printf("*"); else printf(" ");
      }
    }
    printf("\n");
    fclose(file);
}

void Font::PrintString(char* String, int X, int Y)
{
  int X_ = X;
  int SCounter = 0;
  int DestAddr;

  while(String[SCounter] != 0)
  {
    if(FD[String[SCounter]])
    {
      DestAddr = 0x1000 + X + (Y * 256);
      HW->write_data(DestAddr, FD[String[SCounter]], Size_X * Size_Y, Size_X, 0);
    }
    
    if(String[SCounter] == '\n')
    {
      X = X_;
      Y += Size_Y + 1;
    }
    else
    {
      X += Size_X;
    }
    SCounter++;
  }
}

void Font::VPrintString(char* String, int X, int Y)
{
  int Y_ = Y;
  int SCounter = 0;
  int DestAddr;

  while(String[SCounter] != 0)
  {
    if(FD[String[SCounter]])
    {
      DestAddr = 0x1000 + X + (Y * 256);
      HW->write_data(DestAddr, FD[String[SCounter]], Size_X * Size_Y, Size_X, 0);
    }

    if(String[SCounter] == '\n')
    {
      Y = Y_;
      X -= Size_X + 1;
    }
    else
    {
      Y += Size_Y;
    }
    SCounter++;
  }
}

int Font::PLenght(char* String)
{
  int i = 0;
  int L = 0;
  while(String[i] != 0)
  {
    L += PValue[String[i]] + 1;
    i++;
  }

  return L - 1;
}

void Font::BPrintString(Bitmap* aBitmap, char* String, int X, int Y)
{
  //X -= Size_X;

  int i = 0;
  while(String[i] != 0)
  {
    for(int cX = 0; cX < Size_X; cX++)
    {
      for(int cY = 0; cY < Size_Y; cY++)
      {
        unsigned char P = FD[String[i]][cX + (Size_X * cY)];
        if(P != 0x01)//Transparent?
        {
          aBitmap->PlotPixel(X + cX, Y + cY, P);
        }
      }
    }
    X += (PValue[String[i]] + 1);
    i++;
  }

}

void Font::Rotate(void)
{
	printf("Rotating font... ");

	unsigned char NewBitmap[Size_X * Size_Y];

	for(int i = 0; i < 256; i++)
	{
		if(FD[i] != (unsigned char*)0)
		{
			for(int a = 0; a < Size_Y; a++)
			{
				for(int b = 0; b < Size_X; b++)
				{
					int newpos = ((Size_Y - 1) - a) + (Size_Y * b);
					int oldpos = b + (a * Size_X);
					NewBitmap[newpos] = FD[i][oldpos];
				}
			}
			memcpy(FD[i], NewBitmap, Size_X * Size_Y);
		}
	}

	int Swap = Size_X;
	Size_X = Size_Y;
	Size_Y = Swap;

	printf("Font was rotated!\n");
}


Font::~Font()
{
  for(int i = 0; i < 256; i++)
  {
    if(FD[i])
      free((void*)FD[i]);
  }
}

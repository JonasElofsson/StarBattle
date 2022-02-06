#include "Bitmap.h"
#include <stdio.h>
#include <stdlib.h>
#include <cstring>
#include "PinHW.h"

Bitmap::Bitmap(void)
{

}

Bitmap::Bitmap(int SizeX, int SizeY, PinHW* pHW)
{
	Width = SizeX;
	Height = SizeY;

	BitmapData = (unsigned char*)malloc(Width * Height);

	for(int i = 0; i < (Width * Height); i++)
	{
		BitmapData[i] = 0;
	}

	HW = pHW;
}

Bitmap::Bitmap(const char* fileName, PinHW* pHW)
{
    FILE *file;
    
    file = fopen(fileName, "rb");
    
    HW = pHW;
    
    unsigned short Signature;
    int Rest;
    unsigned char RestRead[4];
    
    printf("Loading bitmap %s...\n", fileName);

    fread((void*)&Signature, 2, 1, file);
    
    fread((void*)&BMP_H, sizeof(BMP_Header), 1, file);
    
    Width = BMP_H.ImageWidth;
    Height = BMP_H.ImageHeight;
    
    printf("File     :    %s\n", fileName);
    printf("File size:    %d\n", BMP_H.FileSize);
    printf("Offset   :    %d\n", BMP_H.FileOffsetToPixelArray);
    printf("Width    :    %d\n", BMP_H.ImageWidth);
    printf("Height   :    %d\n", BMP_H.ImageHeight);
    printf("No of colors: %d\n", BMP_H.ColorsInColorTable);
    printf("Bits p px:    %d\n", BMP_H.Planes_BitsPerPixel & 0x0000FFFF);
    printf("Planes   :    %d\n", BMP_H.Planes_BitsPerPixel >> 16);
    
    //Now read the color table 
    fseek(file, BMP_H.DIBHeaderSize + 14, SEEK_SET);
    
    fread((void*)&Color, sizeof(unsigned int), 256, file);

	//printf("Color table:");
	//for(int i = 0; i < 256; i++) printf("%08X ", Color[i]);

	//printf("\n******\n\n");

    BitmapData = (unsigned char*)malloc(BMP_H.ImageWidth * BMP_H.ImageHeight);
    
    fseek(file, BMP_H.FileOffsetToPixelArray, SEEK_SET);
    
    //The damn BMP is upside-down!
    
    Rest = Width % 4;
    if(Rest) Rest = 4 - Rest;
    
    for(int Row = BMP_H.ImageHeight - 1; Row >= 0; Row--)
    {
      fread((void*)(BitmapData + (Row * Width)), 1, Width, file);
      if(Rest) fread((void*)&RestRead, 1, Rest, file);
    }

    fclose(file);
}

void Bitmap::Rotate(int Rot)
{
	printf("Rotating bitmap... ");

	unsigned char *NewBitmap = (unsigned char*)malloc(Width * Height);
	for(int a = 0; a < Height; a++)
	{
		for(int b = 0; b < Width; b++)
		{
			int newpos = ((Height - 1) - a) + (Height * b);
			int oldpos = b + (a * Width);
			NewBitmap[newpos] = BitmapData[oldpos];
		}
	}

	int Swap = Width;
	Width = Height;
	Height = Swap;

	memcpy(BitmapData, NewBitmap, Width * Height);
	//free(NewBitmap);
	printf("Bitmap was rotated!\n");
}

unsigned char Temp[16384];
void Bitmap::UploadBitmap(int BitMap_X, int BitMap_Y, int Dest_X, int Dest_Y, int Size_X, int Size_Y)
{
  int DestAddr = 0x1000 + Dest_X + (Dest_Y * 256);
  int X, Y;
  
  Y = BitMap_Y;
  Y = Y % Height;
  
  for(int YCount = 0; YCount < Size_Y; YCount++)
  {
    X = BitMap_X;
    X = X % Width;
    
    for(int XCount = 0; XCount < Size_X; XCount++)
    {
      Temp[XCount + (YCount * Size_X)] = BitmapData[X + (Y * Width)];
      X++;
      X = X % Width;
    }
    
    Y++;
    Y = Y % Height;
  }
  
  HW->write_data(DestAddr, Temp, Size_X * Size_Y, Size_X, 0);
}

void Bitmap::FillHWBitmap(int HWBitmap, int Dest_X, int Dest_Y, int Width, int Height, unsigned char Value)
{
  int DestAddr = 0x1000 + Dest_X + (Dest_Y * 256);
  
  for(int i = 0; i < (Width * Height); i++)
  {
    Temp[i] = Value;
  }
  
  HW->write_data(DestAddr, Temp, Width * Height, Width, 0);
}

void Bitmap::DrawLine(int X, int Y, int x, int y, unsigned char Color)
{
	int fX, tX, fY, tY;

	if(X < x)
	{
		fX = X;
		tX = x;
		fY = Y;
		tY = y;
	}
	else
	{
		fX = x;
		tX = X;
		fY = y;
		tY = Y;
	}

	if(fX == tX)
	{
		if(fY > tY)
		{
			tX = fY;
			fY = tY;
			tY = tX;
		}
		for(int i = fY; i <= tY; i++)
		{
			PlotPixel(fX, i, Color);
		}
		return;
	}


	int XCount = fX;
	int YCount = fY;

	float YStep = (float)(((float)(tY - fY)) / ((float)(tX - fX)));
	float YCounter = 0;

	while(XCount <= tX)
	{
		YCounter += YStep;
		while(YCounter > 1)
		{
			YCounter -= 1;
			YCount++;
			PlotPixel(XCount, YCount, Color);
		}
		while(YCounter < -1)
		{
			YCounter += 1;
			YCount--;
			PlotPixel(XCount, YCount, Color);
		}
		PlotPixel(XCount, YCount, Color);
		XCount++;
	}
}

void Bitmap::PlotPixel(unsigned int X, unsigned int Y, unsigned char Color)
{
	//printf("Plot X:%d Y:%d P:%02X\n", X, Y, Color);
	if((X < Width) && (Y < Height))
	{
		BitmapData[X + (Y * Width)] = Color;
	}
}

unsigned char Bitmap::GetPixel(unsigned int X, unsigned int Y)
{
	if((X < Width) && (Y < Height))
	{
			return BitmapData[X + (Y * Width)];
	}
	else
		return 0;
}

void Bitmap::PutBitmap(Bitmap* aBitmap, int _X, int _Y, int UseTransparancy)
{
	for(int X = 0; X < aBitmap->Width; X++)
	{
		for(int Y = 0; Y < aBitmap->Height; Y++)
		{
			char P = GetPixel(X, Y);
			if(!UseTransparancy) aBitmap->PlotPixel(X + _X, Y + _Y, P);
			else if(P != 0x01) aBitmap->PlotPixel(X + _X, Y + _Y, P);
		}
	}
}

void Bitmap::PutBitmap(Bitmap* aBitmap, int SourceX, int SourceY, int DestX, int DestY, int Width, int Height, int UseTransparancy)
{
	for(int X = 0; X < Width; X++)
	{
		for(int Y = 0; Y < Height; Y++)
		{
			char P = GetPixel(SourceX + X, SourceY + Y);
			if(!UseTransparancy) aBitmap->PlotPixel(X + DestX, Y + DestY, P);
			else if(P != 0x01) aBitmap->PlotPixel(X + DestX, Y + DestY, P);
		}
	}
}

Bitmap::~Bitmap()
{
  free((void*)BitmapData);
}

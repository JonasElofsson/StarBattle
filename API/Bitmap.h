#ifndef BITMAP
#define BITMAP

#include "PinHW.h"

//const unsigned int BitmapHWAdress[3] = {0x60000,0x40000,0x20000};
  

class Bitmap
{
  
public:
  
  typedef struct BH
  {
    unsigned int FileSize;
    unsigned int Reserved;
    unsigned int FileOffsetToPixelArray;
    unsigned int DIBHeaderSize;
    unsigned int ImageWidth;
    unsigned int ImageHeight;
    unsigned int Planes_BitsPerPixel;
    unsigned int Compression;
    unsigned int ImageSize;
    unsigned int XPixelsPerMeter;
    unsigned int YPixelsPerMeter;
    unsigned int ColorsInColorTable;
    unsigned int ImportantColorCount;
    unsigned int RedBitmask;
    unsigned int GreenBitmask;
    unsigned int BlueBitmask;
    unsigned int AlphaBitmask;
    unsigned int ColorSpaceType;
    unsigned int ColorSpaceEndpoints;
    unsigned int GammaRed;
    unsigned int GammaGreen;
    unsigned int GammaBlue;
    unsigned int Intent;
    unsigned int ICCProfileData;
    unsigned int ICCProfileSize;
    unsigned int _Reserved;
  }BMP_Header;
  
  PinHW* HW;
  
  BMP_Header BMP_H;
  
  unsigned int Color[256];  
 
  unsigned int Width, Height;
  
  unsigned char *BitmapData;
  
  Bitmap(void);
  Bitmap(const char* filename, PinHW* pHW);
  Bitmap(int SizeX, int SizeY, PinHW* pHW);
  ~Bitmap();
  
  void UploadBitmap(int BitMap_X, int BitMap_Y, int Dest_X, int Dest_Y, int Size_X, int Size_Y);
  void FillHWBitmap(int HWBitmap, int Dest_X, int Dest_Y, int Width, int Height, unsigned char Value);
  void Rotate(int Rot);
  
  void DrawLine(int X, int Y, int x, int y, unsigned char Color);
  void PlotPixel(unsigned int X, unsigned int Y, unsigned char Color);
  unsigned char GetPixel(unsigned int X, unsigned int Y);

  void PutBitmap(Bitmap* aBitmap, int X, int Y, int UseTransparancy);
  void PutBitmap(Bitmap* aBitmap, int SourceX, int SourceY, int DestX, int DestY, int Width, int Height, int UseTransparancy);

};

#endif

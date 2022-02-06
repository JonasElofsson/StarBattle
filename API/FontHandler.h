#ifndef FONTHANDLER
#define FONTHANDLER

#include "PinHW.h"
#include "Bitmap.h"

const unsigned int BitmapHWAdress_[3] = {0x60000,0x40000,0x20000};

class Font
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
  
  PinHW *HW;
  
  unsigned int Color[256]; 

  BMP_Header BMP_H;
   
  unsigned char *FD[256];
  int Size_X, Size_Y;
  
  int PValue[256]; //X size of each character

  Font(const char* filename, PinHW* vHW, int Size_X, int Size_Y, const char *UsedCharacters);
  ~Font();
  
  void PrintString(char* String, int X, int Y);
  void VPrintString(char* String, int X, int Y);
  void BPrintString(Bitmap* aBitmap, char* String, int X, int Y);
  int PLenght(char* String);

  void Rotate(void);

};

#endif

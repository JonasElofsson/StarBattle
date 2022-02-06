#ifndef GFXHANDLER
#define GFXHANDLER

#include <stdio.h>

#include "PinHW.h"
#include "Bitmap.h"
#include "FontHandler.h"


class GfxHandler
{
public:
  Bitmap *myBitmaps[1024];
  Font *myFonts[1024];
  
  PinHW* HW;
  
  int NrOfBitmaps;
  int NrOfFonts;
  
  Bitmap* AddBitmap(const char* filename, bool UseTransparancy);
  Font* AddFont(const char* filename, int SizeX, int SizeY, const char *UsedCharacters);
  
  void NormalizeColors(unsigned char* Pixels, int NrOfPixels, unsigned int* Colors, bool UseTransparancy);
  void CalculateXSizes(Font* aFont, char Character);
  
  GfxHandler(PinHW* pHW);
  ~GfxHandler(void);
};

#endif

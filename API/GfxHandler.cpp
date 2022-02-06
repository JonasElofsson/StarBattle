#include "GfxHandler.h"


GfxHandler::GfxHandler(PinHW* pHW)
{
  NrOfBitmaps = 0;
  NrOfFonts = 0;
  
  HW = pHW;
}

Bitmap* GfxHandler::AddBitmap(const char* filename, bool UseTransparancy)
{
  Bitmap *aBitmap = new Bitmap(filename, HW);
  
  myBitmaps[NrOfBitmaps] = aBitmap;
  NrOfBitmaps++;
  
  //Now go through all bitmap pixels and find out which colors are used and if they already exist in the handler.
  
  NormalizeColors(aBitmap->BitmapData, aBitmap->Height * aBitmap->Width, aBitmap->Color, UseTransparancy);
  
  return aBitmap;
}

Font* GfxHandler::AddFont(const char* filename, int SizeX, int SizeY, const char *UsedCharacters)
{
  Font *aFont = new Font(filename, HW, SizeX, SizeY, UsedCharacters);
  printf("Created font.\n");
  myFonts[NrOfFonts] = aFont;
  NrOfFonts++;
  
  //Now go through all bitmap pixels and find out which colors are used and if they already exist in the handler.
  for(int i = 0; i < 256; i++)
  {
    if(aFont->FD[i])
    {
      NormalizeColors(aFont->FD[i], aFont->Size_X * aFont->Size_Y, aFont->Color, true);
      CalculateXSizes(aFont, i);
    }
  }
  
  return aFont;
}

void GfxHandler::CalculateXSizes(Font* aFont, char Character)
{
   //Calculate the X size of this character
      int Found = 0;
      int SX = 0;
      printf("\n");
      for(int CY = 0; CY < aFont->Size_Y; CY++)
      {
        
        for(int CX = 0; CX < aFont->Size_X; CX++)
        {
          printf("%02X ", aFont->FD[Character][(CY * aFont->Size_X) + CX]);
        }
        printf("\n");
      }

      for(int CY = 0; CY < aFont->Size_Y; CY++)
      {
        
        for(int CX = 0; CX < aFont->Size_X; CX++)
        {
          if(aFont->FD[Character][(CY * aFont->Size_X) + CX] == 0x01) printf(" ");
          else printf("*");
        }
        printf("\n");
      }

      for(int CX = aFont->Size_X - 1; CX >= 0 ; CX--)
      {
        for(int CY = 0; CY < aFont->Size_Y; CY++)
        {
          printf("%02X ", aFont->FD[Character][(CY * aFont->Size_X) + CX]);
          if(aFont->FD[Character][(CY * aFont->Size_X) + CX] != 0x01) //Transparent?
          {
            Found = 1;
            SX = CX + 1;
            printf("!%02X!", aFont->FD[Character][(CY * aFont->Size_X) + CX] );
            break;
          }
        }
        
        if(Found == 1) break;
      }
      
      if(SX == 0) //Space?
      {
        SX = (aFont->Size_X) / 3;
      }
      aFont->PValue[Character] = SX;

      printf("Size of %c is %i.\n", Character, SX);
}

void GfxHandler::NormalizeColors(unsigned char* Pixels, int NrOfPixels, unsigned int* Colors, bool UseTransparancy)
{
  bool ColorUpdated;

  printf("NC, %d pixels\n", NrOfPixels);

  for(int i = 0; i < NrOfPixels; i++)
  {
 // 	if((Pixels[i] != 0) || (UseTransparancy == false))
  	{
  		ColorUpdated = false;
  		unsigned int color = Colors[Pixels[i]];
      
      //if(i % 128 == 0) printf("%02X ", Pixels[i]);


      unsigned char B = color;
      unsigned char G = color >> 8;
      unsigned char R = color >> 16;

      Pixels[i] = (R & 0xC0) + ((G & 0xC0) >> 2) + ((B & 0xC0) >> 4);
   
      if(color == 0x00010101)
      {
        Pixels[i] |= 0x01; //Transparent!
      }
  	}
  }
}

GfxHandler::~GfxHandler(void)
{
  for(int i = 0; i < NrOfBitmaps; i++) delete myBitmaps[i];
}
  

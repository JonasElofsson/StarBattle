#ifndef PINHW
#define PINHW

#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <stdint.h>
#include "Sound.h"

typedef struct Pos_
{
	int X;
	int Y;
}Pos;

typedef struct __attribute__ ((__packed__)) PD_w
{
  unsigned char Lamps[0x40];
  unsigned char DirectOut[8];
  unsigned char Coils_L;
  unsigned char Coils_H;
  unsigned char HUB75_X_Offset;
  unsigned char HIB75_Y_Offset;
} PinData_write;

typedef struct __attribute__ ((__packed__)) PD_r
{
  unsigned char Switches[0x40];
  unsigned char DirectIn;
} PinData_read;


class PinHW
{
public:
  
  int SPIDescriptor;
  unsigned char* spiBufTx;// [130000];
  unsigned char* spiBufRx;// [130000];
  
  unsigned char* SplitBuf; //[4096];
  
  SoundHandler *SH;

  unsigned char write_data(int Adr, unsigned char* Data, int length, int wrap, int dont_write_zeroes);
  unsigned char w_data(int Adr, unsigned char* Data, int length, int wrap, int dont_write_zeroes);
  void WriteSoundData(int bytes);
  void SetSoundHandler(SoundHandler *Sh);
  void UpdateSound(void);
  void Update();
  void WaitForSync(void);
  
  void UpdatePin(PinData_write* PDW, PinData_read* PDR);

  PinHW(void);
  ~PinHW(void);
};

#endif

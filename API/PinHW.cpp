
#include "PinHW.h"
#include <stdlib.h>
#include <errno.h>
#include <cstring>
#include <wiringPi.h>

PinHW::PinHW(void)
{
  uint32_t mode = 0;
  
  spiBufTx = (unsigned char*)malloc(16384);  //This should be the biggest we want to transfer
  spiBufRx = (unsigned char*)malloc(16384);
  SplitBuf = (unsigned char*)malloc(4096);

  SPIDescriptor = open("/dev/spidev0.0", O_RDWR);
  
  int ret = ioctl(SPIDescriptor, SPI_IOC_WR_MODE, &mode);
  printf("ret:%d\n", ret);
  
  wiringPiSetupGpio();

  pinMode(22, INPUT); //Clk_tick
  pinMode(23, INPUT); //Sound_rq
  
  SH = (SoundHandler*)0;

}

PinHW::~PinHW(void)
{
  //close(SPIDescriptor);
}

unsigned char PinHW::write_data(int Adr, unsigned char* Data, int length, int wrap, int dont_write_zeroes)
{
  unsigned char byte_to_return;
  if(length < (4096 - 5))
  {
    return w_data(Adr, Data, length, wrap, dont_write_zeroes);
  }
  else
  {
    int WrapsPerBlock = (4096 - 5) / wrap;
    int MaximumBytesPerBlock = WrapsPerBlock * wrap;
    int CurrentAdr = Adr;
    int BytesSent = 0;
    
    while(BytesSent < length)
    {
      int LocalCount = 0;
      while((BytesSent < length) && (LocalCount < MaximumBytesPerBlock))
      {
        SplitBuf[LocalCount] = Data[BytesSent];
        LocalCount++;
        BytesSent++;
      }
      
      if(LocalCount > 0)
      {
        byte_to_return = w_data(CurrentAdr, SplitBuf, LocalCount, wrap, dont_write_zeroes);
        CurrentAdr += (256 * WrapsPerBlock);
      }
    }
  }
  return byte_to_return;
}

void PinHW::UpdatePin(PinData_write* PDW, PinData_read* PDR)
{
  w_data(0x00, (unsigned char*)PDW, sizeof(PinData_write), 0, 0);
  for(int i = 0; i < sizeof(PinData_read); i++)
  {
    ((unsigned char*)PDR)[i] = spiBufRx[i + 5];
  }
}


unsigned char PinHW::w_data(int Adr, unsigned char* Data, int length, int wrap, int DontWriteZeroes)
{
    int i, retVal;

    struct spi_ioc_transfer spi;
    //printf("Sending %d bytes...", length);
        
    spiBufTx [0] = Adr >> 8;
    spiBufTx [1] = Adr;
    spiBufTx [2] = 0;
    if(DontWriteZeroes) spiBufTx[2] = 0x80;
    spiBufTx [3] = wrap;
    
    for(i = 0; i < length; i++)
    {
      spiBufTx[4 + i] = Data[i];
    }

    memset (&spi, 0, sizeof(spi));

    spi.tx_buf = (unsigned long)spiBufTx;
    spi.rx_buf = (unsigned long)spiBufRx;
    spi.len = 4 + length;
    spi.delay_usecs = 0;
    spi.speed_hz = 15000000;
    spi.bits_per_word = 8;
    
    retVal = ioctl (SPIDescriptor, SPI_IOC_MESSAGE(1), &spi);
    
    if(retVal < 0)
      printf("Write to SPI Device failed! Error: %d Descr:%d Errno:%d\n", retVal, SPIDescriptor, errno);

    return 0;
}



void PinHW::WaitForSync(void)
{
  static int Last = digitalRead(22);

  int current = digitalRead(22);

  if(Last != current)printf("********* Lost at least one frame! ***********\n");

  while(digitalRead(22) == current);

  Last = digitalRead(22);
}

void PinHW::SetSoundHandler(SoundHandler *Sh)
{
	SH = Sh;
}

void PinHW::UpdateSound(void)
{
	unsigned char Dummy = 0;

	if(!SH)return;

	if(digitalRead(23) == 1)
  {
    WriteSoundData(800);
  }
	
}

void PinHW::WriteSoundData(int bytes)
{
	if(!SH) return;

  if(bytes > 4096) bytes = 4096;

	unsigned char SoundData[4096];

	for(int i = 0; i < bytes; i++)
	{
		SoundData[i] = (unsigned char)SH->GetSample() + 128;
	}
	write_data(0x6000, (unsigned char*)SoundData, bytes, 0, 0);
}

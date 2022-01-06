#include "Sound.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

Sound::Sound(void)
{

}

Sound::Sound(const char *FileName, int WantedSampleFreq)
{
  FILE *file;
    
  file = fopen(FileName, "rb");
  printf("Opened %s\n", FileName);
  fflush(stdout);
  fread((void*)&WH, sizeof(WAV_Header), 1, file);
  
  signed char Data[10];
  
  printf("Wav:%s\n", FileName);
  printf("SampleRate:%d\n", WH.SampleRate);
  printf("Channels:%d\n", WH.ChannelNr);
  printf("BPS:%d\n", WH.BitsPerSample);
  printf("Length:%d\n", WH.SubChunk2Size);
  
  int BytesPerSample = WH.BitsPerSample / 8;
  printf("BytesPS:%d\n", BytesPerSample);
  int TotalBytesPerSample = BytesPerSample * WH.ChannelNr;
  printf("TotalBytesPS:%d\n", TotalBytesPerSample);
  int Bytes = WH.SubChunk2Size / TotalBytesPerSample;
  printf("Bytes:%d\n", Bytes);
  
  long long ResultBytes = ((long long)(Bytes)) * ((long long)(WantedSampleFreq));
  printf("%ld\n", ResultBytes);
  ResultBytes /= (long long)WH.SampleRate;
  
  SoundData = (signed char*)malloc(ResultBytes);
  
  int FreqCounter = 0;
  int i = 0;
  printf("Wanted freq:%d\n", WantedSampleFreq);
  printf("ResultBytes:%d\n", (int)ResultBytes);
  
  while(i < ResultBytes)
  {
    fread((void*)Data, TotalBytesPerSample, 1, file);
    
    FreqCounter += WantedSampleFreq;
    
    while(FreqCounter >= WH.SampleRate)
    {
      int Sample = Data[1];
      if(TotalBytesPerSample == 4)
      {
				Sample += Data[3];
				Sample /= 2;
      }
      
      SoundData[i] = (signed char)Sample;
      i++;
      FreqCounter -= WH.SampleRate;
    }
  }
  fclose(file);
  
  length = ResultBytes;
  end = length;
  current_pos = 0;
  loop = false;
  volume = 100;
  speed = 100;
  speedcounter = 0;
  loop_pos = 0;
  NextSound = (Sound*)0;

  Beats = 1;
  SubBeats = 1;
}

signed char Sound::GetSample(void)
{
  int RetVal;
  if(current_pos >= end)
  {
    if(loop == false) return 0;
    current_pos = loop_pos;
  }
  
  RetVal = SoundData[current_pos];
  
  if(speed == 100) current_pos++;
  else
  {
    speedcounter += speed;
    
    while(speedcounter >= 100)
    {
      current_pos++;
      speedcounter -= 100;
    }
  }
  
  if(volume != 100)
  {
    RetVal = (RetVal * volume) / 100;
    if(RetVal >= 127) RetVal = 127;
    if(RetVal <= -127) RetVal = -127;
  }
  
  return RetVal;
}

bool Sound::HasEnded(void)
{
  if((current_pos >= length) && (loop == false))
  {
    return true;
  }
  return false;
}

float Sound::Beat(void)
{
  return (((float)current_pos) / ((float)length)) * ((float)Beats);
}

float Sound::SubBeat(void)
{
  return (fmod(Beat(), 1)) * ((float)SubBeats);
}

unsigned int Sound::BeatPos(float Beat)
{
	return (unsigned int)(((float)length) * (Beat / ((float)(Beats))));
}

Sound::~Sound()
{
  delete SoundData;
}


SoundHandler::SoundHandler()
{
	mySounds = (Sound**)malloc(sizeof(Sound*) * 100);

	NrOfSounds = 0;

  for(int i = 0; i < 100; i++)
  {
    mySounds[i] = (Sound*)0;
  }
}

void SoundHandler::Play(Sound *aSound)
{
  for(int i = 0; i < NrOfSounds; i++)
  {
    if(mySounds[i] == aSound) return; //Already playing
  }
  
  for(int i = 0; i <= NrOfSounds; i++)
  {
    if(mySounds[i] == (Sound*)0) 
    {
      mySounds[i] = aSound;
      NrOfSounds++;
      return;
    }
  }
}

void SoundHandler::Stop(Sound *aSound)
{
  for(int i = 0; i < NrOfSounds; i++)
  {
    if(mySounds[i] == aSound) 
    {
      mySounds[i] = (Sound*)0;
      return;
    }
  }
}  

bool SoundHandler::isPlaying(Sound *aSound)
{
	for(int i = 0; i < NrOfSounds; i++)
	  {
	    if(mySounds[i] == aSound)
	    {
	      return true;
	    }
	  }
	return false;
}

void SoundHandler::Stop(void)
{
  for(int i = 0; i < NrOfSounds; i++)
  {
    mySounds[i] = (Sound*)0;
  }
}

signed char SoundHandler::GetSample(void)
{
  int Sample = 0;
  
  if(NrOfSounds < 0) NrOfSounds = 0;

  if(NrOfSounds && (mySounds[NrOfSounds - 1] == (Sound*)0)) NrOfSounds--;
  
  for(int i = 0; i <= NrOfSounds; i++)
  {
    if(mySounds[i] != (Sound*)0)
    {
      if(mySounds[i]->HasEnded())
      {
      	if(mySounds[i]->NextSound)
      	{
      		mySounds[i]->current_pos = 0;
      		mySounds[i] = mySounds[i]->NextSound;
      	}
      	else
      	{
      		mySounds[i] = (Sound*)0;
      	}
      }
      else
      {
        Sample += mySounds[i]->GetSample();
      }
    }
  }
  
  if(Sample >= 127) Sample = 127;
  if(Sample <= -127) Sample = -127;
  
  return Sample;
}
	

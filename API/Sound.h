#ifndef SOUND
#define SOUND


  typedef struct __attribute__ ((__packed__)) WH
  {
    unsigned int ChunkID;
    unsigned int ChunkSize;
    unsigned int Format;
    unsigned int SubChunk1ID;
    unsigned int SubChunk1Size;
    unsigned short AudioFormat;
    unsigned short ChannelNr;
    unsigned int SampleRate;
    unsigned int ByteRate;
    unsigned short BlockAlign;
    unsigned short BitsPerSample;
    unsigned int SubChunk2ID;
    unsigned int SubChunk2Size;    
  }WAV_Header;



class Sound
{
private:
  float speedcounter;
public:
  
  bool loop;
  unsigned int loop_pos;
  unsigned int current_pos;
  
  unsigned int length;
  unsigned int end;
  
  int volume;
  float speed;

  int Beats;
  int SubBeats;
  
  WAV_Header WH;
  signed char *SoundData;
  
  Sound* NextSound;

  Sound(void);
  Sound(const char* FileName, int WantedSampleFreq);
  signed char GetSample(void);
  bool HasEnded(void);
  
  float Beat(void);
  float SubBeat(void);
  unsigned int BeatPos(float Beat);
  
  ~Sound();
};

class SoundHandler
{
public:
	int NrOfSounds;
  Sound** mySounds;//[100];
  

  SoundHandler();
  signed char GetSample(void);
  void Play(Sound *aSound);
  void Stop(Sound *aSound);
  void Stop(void);
  bool isPlaying(Sound *aSound);
};

#endif

SOURCES = StarBattle.cpp API/Sound.cpp API/PinHW.cpp API/Bitmap.cpp API/GfxHandler.cpp
SOURCES += API/FontHandler.cpp API/Character.cpp API/LampHandler.cpp API/Hiscore.cpp
SOURCES += API/CoilHandler.cpp API/SwitchHandler.cpp API/DirectInHandler.cpp

OBJECTS = $(SOURCES:%.cpp=%.o)

TARGET = StarBattle

$(TARGET): $(OBJECTS)
	g++ $^ -o $@ -lwiringPi

%.o: %.c
	g++ -c $< -o $@ 
    

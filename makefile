SOURCES = StarBattle.cpp API/Sound.cpp API/PinHW.cpp
OBJECTS = $(SOURCES:%.cpp=%.o)

TARGET = StarBattle

$(TARGET): $(OBJECTS)
	g++ $^ -o $@ -lwiringPi

%.o: %.c
	g++ -c $< -o $@ 
    

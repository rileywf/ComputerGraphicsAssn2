CPP = g++
COMPILERFLAGS = -Wall
LFLAGS = -mwindows glut32.lib
LIBRARIES = -lopengl32 -lglu32

All: weaselfat.exe 

weaselfat.exe: weaselfat.c
	$(CPP) -o $@ $(COMPILERFLAGS) $< $(LFLAGS) $(LIBRARIES)
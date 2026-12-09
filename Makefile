# ------------------------------------------
# Jeu d'echecs.
# Base sur le Makefile du cours de Kevin TRANCHO.
# ------------------------------------------

CC= gcc
CFLAGS= -O2 -g -Wall -Werror -ansi -Wno-unused-result -I./include $(shell sdl2-config --cflags)
CLIBS= $(shell sdl2-config --libs) -lSDL2_image -lSDL2_gfx -lm
EXE= chess
OBJ= obj/
SRC= src/
INCL= include/
FILEC:= $(wildcard $(SRC)*.c)
FILEH:= $(wildcard $(INCL)*.h)
FILEO:= $(patsubst $(SRC)%.c,$(OBJ)%.o,$(FILEC))

# Plugins : chaque plugins/xxx.c devient une bibliotheque partagee
PLUG= plugins/
ifeq ($(OS),Windows_NT)
PLUGEXT= .dll
else
PLUGEXT= .so
CLIBS+= -ldl
endif
PLUGINS:= $(patsubst %.c,%$(PLUGEXT),$(wildcard $(PLUG)*.c))

$(EXE) : $(FILEO)
	$(CC) $(CFLAGS) -o $@ $^ $(CLIBS)

$(OBJ)%.o : $(SRC)%.c $(FILEH)
	@if [ ! -d "$(OBJ)" ]; then mkdir $(OBJ); fi;
	$(CC) $(CFLAGS) -o $@ -c $<

plugins : $(PLUGINS)

$(PLUG)%$(PLUGEXT) : $(PLUG)%.c $(FILEH)
	$(CC) $(CFLAGS) -fPIC -shared -o $@ $<

run : $(EXE)
	./$(EXE)

clean :
	rm -rf $(OBJ)*.o
	rm -rf $(OBJ)
	rm -rf $(EXE) $(EXE).exe
	rm -rf $(PLUG)*.so $(PLUG)*.dll
# ------------------------------------------
# Jeu d'echecs en SDL2.
# Base sur le Makefile du cours de Kevin TRANCHO.
# ------------------------------------------

CC= gcc
CFLAGS= -O2 -g -Wall -Werror -ansi -Wno-unused-result -I./include $(shell sdl2-config --cflags)
CLIBS= $(shell sdl2-config --libs) -lSDL2_gfx -lm
EXE= chess
OBJ= obj/
SRC= src/
INCL= include/
FILEC:= $(wildcard $(SRC)*.c)
FILEH:= $(wildcard $(INCL)*.h)
FILEO:= $(patsubst $(SRC)%.c,$(OBJ)%.o,$(FILEC))

$(EXE) : $(FILEO)
	$(CC) $(CFLAGS) -o $@ $^ $(CLIBS)

$(OBJ)main.o : $(SRC)main.c $(FILEH)
	@if [ ! -d "$(OBJ)" ]; then mkdir $(OBJ); fi;
	$(CC) $(CFLAGS) -o $@ -c $<

$(OBJ)%.o : $(SRC)%.c $(INCL)%.h
	@if [ ! -d "$(OBJ)" ]; then mkdir $(OBJ); fi;
	$(CC) $(CFLAGS) -o $@ -c $<

run : $(EXE)
	./$(EXE)

clean :
	rm -rf $(OBJ)*.o
	rm -rf $(OBJ)
	rm -rf $(EXE) $(EXE).exe

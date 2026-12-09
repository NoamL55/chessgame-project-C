CC= gcc
ifdef OS
CF= -DSDL_MAIN_HANDLED
else
CF=
endif
CFLAGS= -O2 -g -Wall -Werror -ansi -Wno-unused-result -I./include $(CF)
ifdef OS
LDL= -lmingw32
else
LDL= -ldl
endif
CLIBS= $(LDL) -lm -lSDL2 -lSDL2_gfx -lSDL2_image
EXE= chess
OBJ= obj/
SRC= src/
INCL= include/
PLUG= plugins/
LIB= extensions/
FILEC:= $(wildcard $(SRC)*.c)
FILEH:= $(wildcard $(INCL)*.h)
FILEO:= $(patsubst $(SRC)%.c,$(OBJ)%.o,$(FILEC))
FILEP:= $(wildcard $(PLUG)*.c)
ifdef OS
FILEL:= $(patsubst $(PLUG)%.c,$(LIB)%.dll,$(FILEP))
DFLAGS= -Wl,--export-all-symbols -Wl,--enable-auto-import
else
FILEL:= $(patsubst $(PLUG)%.c,$(LIB)%.so,$(FILEP))
DFLAGS= -Wl,--export-dynamic
endif

all : $(EXE) $(FILEL)

$(EXE) : $(FILEO)
	$(CC) $(CFLAGS) -o $@ $^ $(DFLAGS) $(CLIBS)

$(OBJ)%.o : $(SRC)%.c $(FILEH)
	@if [ ! -d "$(OBJ)" ]; then mkdir $(OBJ); fi;
	$(CC) $(CFLAGS) -o $@ -c $<

ifdef OS
$(LIB)%.dll : $(PLUG)%.c $(FILEH)
	@if [ ! -d "$(LIB)" ]; then mkdir $(LIB); fi;
	$(CC) $(CFLAGS) -o tmp.o -c $< -fPIC
	$(CC) -shared $(CFLAGS) -o $@ tmp.o $(CLIBS)
	rm -rf tmp.o
else
$(LIB)%.so : $(PLUG)%.c $(FILEH)
	@if [ ! -d "$(LIB)" ]; then mkdir $(LIB); fi;
	$(CC) $(CFLAGS) -o tmp.o -c $< -fPIC
	$(CC) -shared $(CFLAGS) -o $@ tmp.o $(CLIBS)
	rm -rf tmp.o
endif

run : all
ifdef OS
	./$(EXE).exe
else
	./$(EXE)
endif

debug : all
	gdb ./$(EXE)

memory : all
	valgrind ./$(EXE)

clean :
	rm -rf $(OBJ)*.o
	rm -rf $(OBJ)
	rm -rf $(EXE) $(EXE).exe
	rm -rf $(LIB)*.dll $(LIB)*.so
	rm -rf $(LIB)

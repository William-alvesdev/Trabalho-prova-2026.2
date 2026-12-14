CC = gcc
CFLAGS = -Wall -Wextra -O2
LDFLAGS = -lm
OBJ_COMMON = src/pgm.o src/bitstream.o src/btc.o

ifeq ($(OS),Windows_NT)
  EXE = .exe
  RUN_MAIN = main.exe
else
  EXE =
  RUN_MAIN = ./main
endif

.PHONY: all run clean

all: main$(EXE) encoder$(EXE) decoder$(EXE) avaliador$(EXE)

main$(EXE): main.o $(OBJ_COMMON)
	$(CC) -o $@ main.o $(OBJ_COMMON) $(LDFLAGS)

encoder$(EXE): encoder.o $(OBJ_COMMON)
	$(CC) -o $@ encoder.o $(OBJ_COMMON) $(LDFLAGS)

decoder$(EXE): decoder.o $(OBJ_COMMON)
	$(CC) -o $@ decoder.o $(OBJ_COMMON) $(LDFLAGS)

avaliador$(EXE): avaliador.o $(OBJ_COMMON)
	$(CC) -o $@ avaliador.o $(OBJ_COMMON) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c src/pgm.h src/btc.h
encoder.o: encoder.c src/pgm.h src/btc.h
decoder.o: decoder.c src/pgm.h src/btc.h
avaliador.o: avaliador.c src/pgm.h
src/pgm.o: src/pgm.c src/pgm.h
src/bitstream.o: src/bitstream.c src/bitstream.h
src/btc.o: src/btc.c src/btc.h src/pgm.h src/bitstream.h

run: main$(EXE)
	$(RUN_MAIN)

clean:
ifeq ($(OS),Windows_NT)
	@if exist main.exe del /Q main.exe
	@if exist encoder.exe del /Q encoder.exe
	@if exist decoder.exe del /Q decoder.exe
	@if exist avaliador.exe del /Q avaliador.exe
	@if exist *.o del /Q *.o
	@if exist src\*.o del /Q src\*.o
else
	rm -f main encoder decoder avaliador *.o src/*.o
endif

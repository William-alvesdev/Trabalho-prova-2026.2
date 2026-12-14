CC = gcc
CFLAGS = -Wall -Wextra -O2
LDFLAGS = -lm
SRC_COMMON = src/pgm.c src/bitstream.c src/btc.c

ifeq ($(OS),Windows_NT)
  EXE = .exe
  RUN_MAIN = main.exe
else
  EXE =
  RUN_MAIN = ./main
endif

.PHONY: all run clean

all: main$(EXE) encoder$(EXE) decoder$(EXE) avaliador$(EXE)

main$(EXE): main.c $(SRC_COMMON)
	$(CC) $(CFLAGS) -o $@ main.c $(SRC_COMMON) $(LDFLAGS)

encoder$(EXE): encoder.c $(SRC_COMMON)
	$(CC) $(CFLAGS) -o $@ encoder.c $(SRC_COMMON) $(LDFLAGS)

decoder$(EXE): decoder.c $(SRC_COMMON)
	$(CC) $(CFLAGS) -o $@ decoder.c $(SRC_COMMON) $(LDFLAGS)

avaliador$(EXE): avaliador.c $(SRC_COMMON)
	$(CC) $(CFLAGS) -o $@ avaliador.c $(SRC_COMMON) $(LDFLAGS)

run: main$(EXE)
	$(RUN_MAIN)

clean:
ifeq ($(OS),Windows_NT)
	@if exist main.exe del /Q main.exe
	@if exist encoder.exe del /Q encoder.exe
	@if exist decoder.exe del /Q decoder.exe
	@if exist avaliador.exe del /Q avaliador.exe
	@if exist *.o del /Q *.o
else
	rm -f main encoder decoder avaliador *.o
endif

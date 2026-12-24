all: obj picowar

CC = g++
LD = g++

CFLAGS = -g -c -Wall -Wpedantic
LDFLAGS = -lraylib

SRC = $(wildcard src/*.cpp)
HDR = $(wildcard src/*.h)
OBJ = $(SRC:src/%.cpp=obj/%.o)
BIN = picowar

obj:
	mkdir obj

$(BIN): $(OBJ)
	$(LD) $(LDFLAGS) -o $@ $^

obj/%.o: src/%.cpp $(HDR)
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm $(BIN) $(OBJ)

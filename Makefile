BIN = bdk

SRC = src/*.cpp

build: $(SRC)
	g++ $(SRC) -o $(BIN)

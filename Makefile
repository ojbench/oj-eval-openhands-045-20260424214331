CXX := g++
CXXFLAGS := -O2 -pipe -std=gnu++17 -s
LDFLAGS :=

SRC := main.cpp
BIN := code

all: $(BIN)

$(BIN): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(BIN)

.PHONY: all clean

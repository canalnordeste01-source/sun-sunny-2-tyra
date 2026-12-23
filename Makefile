EE_BIN = build/sun_sunny_2.elf

SRC_DIRS = src
CXX_SRCS = $(wildcard $(SRC_DIRS)/*.cpp)
CXX_OBJS = $(patsubst $(SRC_DIRS)/%.cpp, build/%.o, $(CXX_SRCS))

TYRA_DIR ?= external/tyra

EE_CXXFLAGS += -O2 -Wall -std=c++17 -Isrc -I$(TYRA_DIR)/engine/inc
EE_LDFLAGS  += -L$(PS2SDK)/ee/lib -L/usr/local/ps2dev/gsKit/lib
EE_LIBS     += -lgskit -ldmakit -lc -lkernel -lm

all: directories $(EE_BIN)

directories:
	mkdir -p build

build/%.o: $(SRC_DIRS)/%.cpp
	ee-g++ $(EE_CXXFLAGS) -I$(PS2SDK)/ee/include -I$(PS2SDK)/common/include -I$(GSKIT)/include $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(EE_BIN): $(CXX_OBJS)
	ee-g++ $(EE_CXXFLAGS) $(CXX_OBJS) $(EE_LDFLAGS) -o $@ $(EE_LIBS)

clean:
	rm -rf build/*.o build/*.elf

.PHONY: all directories clean


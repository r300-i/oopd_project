# ============================
#   OOPD Cellular Simulator
#   Makefile (Debug + Optimized)
# ============================

CXX = g++
CXXFLAGS = -std=c++17 -Wall
DEBUG_FLAGS = -g -O0
OPT_FLAGS = -O2

# Assembly file
ASM = syscall.S

# All source files
SRCS = main.cpp \
       UserDevice.cpp \
       CommunicationTech.cpp \
       CellularCore.cpp \
       CellTower.cpp \
       basicIO.cpp

# Object files (auto convert .cpp → .o)
OBJS = $(SRCS:.cpp=.o)
ASMOBJ = $(ASM:.S=.o)

# Executables
DEBUG_BIN = sim_debug
OPT_BIN   = sim_opt

# Default build = optimized
all: $(OPT_BIN)

# Debug build
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: $(DEBUG_BIN)

# Optimized build
opt: CXXFLAGS += $(OPT_FLAGS)
opt: $(OPT_BIN)

# Build debug binary
$(DEBUG_BIN): $(OBJS) $(ASMOBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Build optimized binary
$(OPT_BIN): $(OBJS) $(ASMOBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile C++ source → object
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile assembly
%.o: %.S
	$(CXX) -c $< -o $@

# Clean
clean:
	rm -f *.o $(DEBUG_BIN) $(OPT_BIN)

# Full rebuild
rebuild: clean all

.PHONY: all debug opt clean rebuild

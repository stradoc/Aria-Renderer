
# RULE 
# target: file
# 	g++ file -o target

# VARIABLES
# VAR = value 
# to access a variable:
# $(VAR)

# WILDCARD
# %.cpp just represents any file with a .cpp extension

# FILTER
# $(filter file, files)

CXX      := g++
CXXFLAGS := -std=c++23 -g -Wall -Wextra -O0 -MMD -MP

SRCS := $(wildcard src/*.cpp)
HDRS := $(wildcard src/*.h)

game: $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $@

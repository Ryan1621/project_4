# Makefile
# CS 15 Project 4: gerp
# Xinyue Chang and Ran Huo

CXX      = clang++
CXXFLAGS = -std=c++11 -g3 -O2 -Wall -Wextra -Wpedantic -Wshadow
TARGET   = gerp
TESTBIN  = unit_tests

GERP_OBJS = main.o Gerp.o HashTable.o processing.o
TEST_OBJS = unit_test_driver.o HashTable.o processing.o

all: $(TARGET)

$(TARGET): $(GERP_OBJS) FSTree.o DirNode.o
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(GERP_OBJS) FSTree.o DirNode.o

main.o: main.cpp Gerp.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Gerp.o: Gerp.cpp Gerp.h HashTable.h IndexTypes.h processing.h FSTree.h DirNode.h
	$(CXX) $(CXXFLAGS) -c Gerp.cpp

HashTable.o: HashTable.cpp HashTable.h IndexTypes.h processing.h
	$(CXX) $(CXXFLAGS) -c HashTable.cpp

processing.o: processing.cpp processing.h
	$(CXX) $(CXXFLAGS) -c processing.cpp

unit_test_driver.o: unit_test_driver.cpp unit_test_framework.h unit_tests.h
	$(CXX) $(CXXFLAGS) -c unit_test_driver.cpp

tests: $(TESTBIN)

$(TESTBIN): $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) -o $(TESTBIN) $(TEST_OBJS)

##
## Here is a special rule that removes all .o files besides the provided ones
## (DirNode.o and FSTree.o), all temporary files (ending with ~), and
## a.out produced by running unit_test. First, we find all .o files
## that are not provided files, then we run rm -f on each found file
## using the -exec find flag. Second, we delete the temporary files
## and a.out. @ is used to suppress stdout.
##
## You do not need to modify or further comment this rule!
##
clean:
	@find . -type f \( \
		-name '*.o' ! -name 'FSTree.o' ! -name 'DirNode.o' \
		\) -exec rm -f {} \;
	@rm -f *~ a.out $(TARGET) $(TESTBIN)
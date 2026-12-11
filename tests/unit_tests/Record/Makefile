# gtest unit test for Record class
ROOT!=git rev-parse --show-toplevel
MODEL_FOLDER=${ROOT}/src/model

SRCS= main.cpp Record_unittest.cpp \
       Record.cpp 
OBJS=${SRCS:S/cpp$/o/g}

CXXFLAGS=-Wall -std=c++23
CXXFLAGS+=-I/usr/local/include -I${MODEL_FOLDER}
LDFLAGS=-L/usr/local/lib -lgtest -lgtest_main

.PHONY: all clean

.PATH=${MODEL_FOLDER}

all: record_test

record_test: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

Record.o: ${MODEL_FOLDER}/Record.cpp ${MODEL_FOLDER}/Record.h

clean:
	@rm -f record_test *.o


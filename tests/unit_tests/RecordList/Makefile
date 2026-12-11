# gtest unit test for RecordList class
ROOT!=git rev-parse --show-toplevel
MODEL_FOLDER=${ROOT}/src/model

SRCS= main.cpp RecordList_unittest.cpp \
       RecordList.cpp Record.cpp
OBJS=${SRCS:S/cpp$/o/g}

CXXFLAGS=-Wall -std=c++23
CXXFLAGS+=-I/usr/local/include -I${MODEL_FOLDER}
LDFLAGS=-L/usr/local/lib -lgtest -lgtest_main

.PHONY: all clean

.PATH=${MODEL_FOLDER}

all: record_list_test

record_list_test: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

RecordList.o: ${MODEL_FOLDER}/RecordList.h ${MODEL_FOLDER}/Record.h \
              ${MODEL_FOLDER}/RecordList.cpp

Record.o: ${MODEL_FOLDER}/Record.h ${MODEL_FOLDER}/Record.cpp

clean:
	@rm -f record_list_test *.o


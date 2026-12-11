ROOT!=git rev-parse --show-toplevel
MODEL_FOLDER=${ROOT}/src/model

SRCS= main.cpp model_unittests.cpp \
       Record.cpp RecordList.cpp
OBJS=${SRCS:S/cpp$/o/g}

CXXFLAGS=-Wall -std=c++23
CXXFLAGS+=-I/usr/local/include -I${MODEL_FOLDER}
LDFLAGS=-L/usr/local/lib -lgtest -lgtest_main

.PHONY: all clean

.PATH=${MODEL_FOLDER}

all: itest

itest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

Record.o: ${MODEL_FOLDER}/Record.cpp ${MODEL_FOLDER}/Record.h
RecordList.o: ${MODEL_FOLDER}/RecordList.cpp ${MODEL_FOLDER}/RecordList.h ${MODEL_FOLDER}/Record.h

clean:
	@rm -f itest *.o
# Todo List model integration test

ROOT!=git rev-parse --show-toplevel
MODEL_FOLDER=${ROOT}/src/model

SRCS= RecordList_test2.cpp \
      Record.cpp RecordList.cpp
OBJS=${SRCS:S/cpp$/o/g}

CXXFLAGS=-Wall -std=c++23
CXXFLAGS+=-I/usr/local/include -I${MODEL_FOLDER}

.PHONY: all clean

.PATH=${MODEL_FOLDER}

all: itest

itest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS}

Record.o: ${MODEL_FOLDER}/Record.cpp ${MODEL_FOLDER}/Record.h

RecordList.o: ${MODEL_FOLDER}/RecordList.cpp ${MODEL_FOLDER}/RecordList.h ${MODEL_FOLDER}/Record.h

RecordList_test2.o: RecordList_test2.cpp ${MODEL_FOLDER}/Record.h ${MODEL_FOLDER}/RecordList.h

clean:
	@rm -f itest *.o

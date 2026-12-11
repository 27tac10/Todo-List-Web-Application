/*
 * Todo List model integration test driver
 * CS 455 Assignment #6
 */

#include <cstdio>
#include <iostream>
#include <string>

#include "Record.h"
#include "RecordList.h"

void addRecordToList(RecordList&);
void getRecordInfo(RecordList&);
void printRecordInfo(const Record*);
void displayRecords(RecordList&);
void deleteRecordFromList(RecordList&);
void saveAndLoadRecords();

int
main()
{
    RecordList myRecordList;

    std::cout << "Adding records to the todo list:" << std::endl;
    addRecordToList(myRecordList);

    std::cout << "\nDisplaying all records:" << std::endl;
    displayRecords(myRecordList);

    getRecordInfo(myRecordList);

    deleteRecordFromList(myRecordList);

    std::cout << "\nTodo list after deletion:" << std::endl;
    displayRecords(myRecordList);

    saveAndLoadRecords();

    return 0;
}

void
addRecordToList(RecordList& myRecordList)
{
    myRecordList.addRecord("Finish homework", Low, false);
    myRecordList.addRecord("Complete math homework", High, false);
    myRecordList.addRecord("Clean bedroom", Medium, true);
    myRecordList.addRecord("Study for exam", High, true);
}

void
getRecordInfo(RecordList& myRecordList)
{
    const Record* myRecord;

    std::cout << "\nSearching for Finish homework:" << std::endl;
    myRecord = myRecordList.searchRecord("Finish homework");
    printRecordInfo(myRecord);

    std::cout << "\nSearching for high priority records:" << std::endl;
    myRecord = myRecordList.searchRecord(High);
    printRecordInfo(myRecord);

    std::cout << "\nSearching for completed records:" << std::endl;
    myRecord = myRecordList.searchRecord(true);
    printRecordInfo(myRecord);
}

void
printRecordInfo(const Record* myRecord)
{
    if (myRecord != nullptr) {
        std::cout << "Description: " << myRecord->getDescription() << std::endl;

        std::cout << "Priority: ";
        switch (myRecord->getPriority()) {
            case None:
                std::cout << "None";
                break;
            case Low:
                std::cout << "Low";
                break;
            case Medium:
                std::cout << "Medium";
                break;
            case High:
                std::cout << "High";
                break;
        }

        std::cout << "\nDone: " << (myRecord->getDone() ? "Yes" : "No")
                  << std::endl;
    } else {
        std::cout << "No match" << std::endl;
    }
}

void
displayRecords(RecordList& myRecordList)
{
    for (auto it = myRecordList.begin(); it != myRecordList.end(); ++it) {
        printRecordInfo(&(*it));
        std::cout << std::endl;
    }

    std::cout << "Total records: " << myRecordList.getListSize() << std::endl;
}

void
deleteRecordFromList(RecordList& myRecordList)
{
    std::cout << "\nDeleting records containing 'homework':" << std::endl;

    if (myRecordList.deleteRecord("homework")) {
        std::cout << "Matching records deleted." << std::endl;
    } else {
        std::cout << "No matching records found." << std::endl;
    }
}

void
saveAndLoadRecords()
{
    const std::string filename = "test2_records.txt";

    std::cout << "\nTesting saveRecords():" << std::endl;

    {
        RecordList records;

        records.addRecord("Finish project", High, false);
        records.addRecord("Study for exam", Medium, true);

        if (records.saveRecords(filename)) {
            std::cout << "Records saved successfully." << std::endl;
        } else {
            std::cout << "Failed to save records." << std::endl;
            return;
        }
    }

    std::cout << "\nTesting loadRecords():" << std::endl;

    {
        RecordList loadedRecords;

        if (loadedRecords.loadRecords(filename)) {
            std::cout << "Records loaded successfully." << std::endl;
            displayRecords(loadedRecords);
        } else {
            std::cout << "Failed to load records." << std::endl;
        }
    }

    std::remove(filename.c_str());
}

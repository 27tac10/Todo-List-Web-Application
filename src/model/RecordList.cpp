//===========================================================
// RecordList.cpp
// Created by: Takumi Magoshi
// Modified by: Kadie Comi
//
//=========================================================

#include <algorithm>
#include <fstream>
#include <iomanip>

#include "RecordList.h"

RecordList::RecordList() : SavedFileName{"RecordDataFile.txt"}
{
    list.clear();
    loadRecords(SavedFileName);
    size = getListSize();
}

RecordList::~RecordList()
{
    saveRecords(SavedFileName);
}

bool
RecordList::addRecord(const std::string& newDescription,
    const Priority& newPriority, const bool& newDone)
{
    if (inputValification(newDescription) && inputValification(newPriority) &&
        inputValification(newDone) &&
        isDuplicated(newDescription, newPriority, newDone)) {
        Record newRecord(newDescription, newPriority, newDone);
        list.push_back(newRecord);
        saveRecords(SavedFileName);
        return true;
    } else {
        return false;
    }
}

bool
RecordList::viewRecord()
{
    // Placeholder: records are displayed by the view screens.
    return true;
}

bool
RecordList::deleteRecord(const std::string& targetDescription)
{
    auto removed = std::erase_if(list, [&](const Record& record) {
        return record.getDescription().contains(targetDescription);
    });
    saveRecords(SavedFileName);

    return removed > 0;
}

bool
RecordList::saveRecords(const std::string& filename) const
{
    std::ofstream outputFile(filename);

    if (!outputFile.is_open()) {
        return false;
    }

    for (const Record& record : list) {
        outputFile << std::quoted(record.getDescription()) << " "
                   << static_cast<int>(record.getPriority()) << " "
                   << record.getDone() << '\n';
    }

    outputFile.close();

    return !outputFile.fail();
}

bool
RecordList::loadRecords(const std::string& filename)
{
    std::ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        return false;
    }

    list.clear();

    std::string description;
    int         priorityValue;
    bool        done;

    while (inputFile >> std::quoted(description) >> priorityValue >> done) {
        if (priorityValue >= static_cast<int>(None) &&
            priorityValue <= static_cast<int>(High)) {
            Priority priority = static_cast<Priority>(priorityValue);

            addRecord(description, priority, done);
        }
    }

    inputFile.close();

    return true;
}

bool
RecordList::isDuplicated(const std::string& newDescription,
    const Priority& newPriority, const bool& newDone)
{
    Record temp(newDescription, newPriority, newDone);
    auto   it = std::find(list.begin(), list.end(), temp);

    if (it != list.cend()) {
        return false;
    } else {
        return true;
    }
}

unsigned int
RecordList::getListSize() const
{
    return list.size();
}

const Record*
RecordList::searchRecord(std::string targetDescription) const
{
    auto it = std::find_if(
        list.cbegin(), list.cend(), [targetDescription](const Record& record) {
            return (record.getDescription().contains(targetDescription));
        });

    if (it != list.cend()) {
        return &(*it);
    }

    return nullptr;
}

const Record*
RecordList::searchRecord(Priority targetPriority) const
{
    auto it = std::find_if(
        list.cbegin(), list.cend(), [targetPriority](const Record& record) {
            return (targetPriority == record.getPriority());
        });

    if (it != list.cend()) {
        return &(*it);
    }

    return nullptr;
}

const Record*
RecordList::searchRecord(bool targetDone) const
{
    auto it = std::find_if(
        list.cbegin(), list.cend(), [targetDone](const Record& record) {
            return (targetDone == record.getDone());
        });

    if (it != list.cend()) {
        return &(*it);
    }

    return nullptr;
}

bool
RecordList::inputValification(const std::string& description)
{
    size_t whiteSpace = description.find_first_not_of(" \t\n\r\f\v");

    if (description.size() >= 2 && description.size() <= 64 &&
        whiteSpace != std::string::npos) {
        if (description.size() - whiteSpace >= 2)
            return true;
        else
            return false;
    } else {
        return false;
    }
}

bool
RecordList::inputValification(const Priority& priority)
{
    if (priority == None || priority == Low || priority == Medium ||
        priority == High) {
        return true;
    } else {
        return false;
    }
}

bool
RecordList::inputValification(const bool& done)
{
    if (done == true || done == false) {
        return true;
    } else {
        return false;
    }
}

std::vector<Record>::const_iterator
RecordList::begin()
{
    return list.begin();
}

std::vector<Record>::const_iterator
RecordList::end()
{
    return list.end();
}

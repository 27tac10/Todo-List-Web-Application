//===========================================================
// RecordList.h
// Created by: Takumi Magoshi
// Modified by: Kadie Comi
//
//=========================================================

#ifndef RECORDLIST_H
#define RECORDLIST_H

#include <gtest/gtest_prod.h>
#include <string>
#include <vector>

#include "Record.h"

class RecordList {
    public:
        RecordList();
        ~RecordList();
        bool addRecord(const std::string&, const Priority&, const bool&);
        bool viewRecord();
        bool deleteRecord(const std::string&);
        bool saveRecords(const std::string& filename) const;
        bool loadRecords(const std::string& filename);
        bool isDuplicated(const std::string&, const Priority&, const bool&);
        unsigned int  getListSize() const;
        const Record* searchRecord(std::string) const;
        const Record* searchRecord(Priority) const;
        const Record* searchRecord(bool) const;

        std::vector<Record>::const_iterator begin();
        std::vector<Record>::const_iterator end();

    private:
        std::vector<Record> list;
        unsigned int        size;
        const std::string   SavedFileName;

        bool inputValification(const std::string&);
        bool inputValification(const Priority&);
        bool inputValification(const bool&);
        FRIEND_TEST(RecordListModel, RecordList_InputValification_Description);
        FRIEND_TEST(RecordListModel, RecordList_InputValification_Priority);
        FRIEND_TEST(RecordListModel, RecordList_InputValification_Done);
};

#endif // RECORD_H

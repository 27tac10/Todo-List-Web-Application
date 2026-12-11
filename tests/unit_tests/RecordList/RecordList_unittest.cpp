/*
 * Record model unit tests
 */

#include <cstdio>
#include <gtest/gtest.h>

#include "Record.h"
#include "RecordList.h"

// No anonymous namespace: FRIEND_TEST befriends a global-scope class.

TEST(RecordListModel, RecordList_Constructor)
{
    std::remove("RecordDataFile.txt");

    const RecordList list;

    EXPECT_EQ(0u, list.getListSize());
}

TEST(RecordListModel, RecordList_Add_Record)
{
    std::remove("RecordDataFile.txt");

    RecordList list;

    list.addRecord("Description_1", Priority::None, false);
    list.addRecord("Description_2", Priority::None, false);

    EXPECT_EQ(2u, list.getListSize());
}

TEST(RecordListModel, RecordList_Delete_Records)
{
    std::remove("RecordDataFile.txt");

    RecordList list;

    list.addRecord("Description_1", Priority::None, false);
    list.addRecord("Description_2", Priority::None, false);
    list.addRecord("Description_3", Priority::None, false);

    EXPECT_EQ(3u, list.getListSize());

    list.deleteRecord("1");
    EXPECT_EQ(2u, list.getListSize());
    list.deleteRecord("2");
    EXPECT_EQ(1u, list.getListSize());
    list.deleteRecord("3");
    EXPECT_EQ(0u, list.getListSize());
}

TEST(RecordListModel, RecordList_getSize)
{
    std::remove("RecordDataFile.txt");

    RecordList list;
    EXPECT_EQ(0u, list.getListSize());
}

TEST(RecordListModel, RecordList_Search_By_Description)
{
    std::remove("RecordDataFile.txt");

    RecordList list;

    list.addRecord("Description_1", Priority::None, false);
    list.addRecord("Description_2", Priority::None, false);
    list.addRecord("Description_3", Priority::None, false);

    const Record* record1 = list.searchRecord(std::string("1"));
    EXPECT_EQ(std::string("Description_1"), record1->getDescription());
    EXPECT_EQ(Priority::None, record1->getPriority());
    EXPECT_EQ(false, record1->getDone());

    const Record* record2 = list.searchRecord(std::string("0"));
    EXPECT_EQ(nullptr, record2);
}

TEST(RecordListModel, RecordList_Search_By_Priority)
{
    std::remove("RecordDataFile.txt");

    RecordList list;

    list.addRecord("Description_1", Priority::Low, false);
    list.addRecord("Description_2", Priority::Medium, false);
    list.addRecord("Description_3", Priority::High, false);

    const Record* record1 = list.searchRecord(Priority::High);
    EXPECT_EQ(std::string("Description_3"), record1->getDescription());
    EXPECT_EQ(Priority::High, record1->getPriority());
    EXPECT_EQ(false, record1->getDone());

    const Record* record2 = list.searchRecord(Priority::None);
    EXPECT_EQ(nullptr, record2);
}

TEST(RecordListModel, RecordList_Search_BY_Done)
{
    std::remove("RecordDataFile.txt");

    RecordList list;

    list.addRecord("Description_1", Priority::None, true);
    list.addRecord("Description_2", Priority::None, false);
    list.addRecord("Description_3", Priority::None, false);

    const Record* record1 = list.searchRecord(true);
    EXPECT_EQ(std::string("Description_1"), record1->getDescription());
    EXPECT_EQ(Priority::None, record1->getPriority());
    EXPECT_EQ(true, record1->getDone());
}

TEST(RecordListModel, RecordList_InputValification_Description)
{
    std::remove("RecordDataFile.txt");

    RecordList list;

    std::string s1 = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
                     "xxxxxxxx"; // 65
    std::string s2 = "";         // 0
    std::string s3 = "  ";       // 2
    std::string s4 = "xx";       // 2
    std::string s5 = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
                     "xxxxxxx"; // 64

    EXPECT_EQ(false, list.inputValification(s1));
    EXPECT_EQ(false, list.inputValification(s2));
    EXPECT_EQ(false, list.inputValification(s3));
    EXPECT_EQ(true, list.inputValification(s4));
    EXPECT_EQ(true, list.inputValification(s5));
}

TEST(RecordListModel, RecordList_InputValification_Priority)
{
    std::remove("RecordDataFile.txt");

    RecordList list;

    Priority p1 = Priority::None;
    Priority p2 = Priority::Low;
    Priority p3 = Priority::Medium;
    Priority p4 = Priority::High;
    Priority p5 = static_cast<Priority>(99); // out of range

    EXPECT_EQ(true, list.inputValification(p1));
    EXPECT_EQ(true, list.inputValification(p2));
    EXPECT_EQ(true, list.inputValification(p3));
    EXPECT_EQ(true, list.inputValification(p4));
    EXPECT_EQ(false, list.inputValification(p5));
}

TEST(RecordListModel, RecordList_InputValification_Done)
{
    std::remove("RecordDataFile.txt");

    RecordList list;

    bool d1 = true;
    bool d2 = false;

    EXPECT_EQ(true, list.inputValification(d1));
    EXPECT_EQ(true, list.inputValification(d2));
}

TEST(RecordListModel, RecordList_Load_Function)
{
    std::remove("RecordDataFile.txt");

    RecordList list1;

    EXPECT_EQ(true, list1.saveRecords("RecordDataFile.txt"));
    EXPECT_EQ(true, list1.loadRecords("RecordDataFile.txt"));
    EXPECT_EQ(false, list1.loadRecords("file.txt"));
    EXPECT_EQ(0u, list1.getListSize());

    list1.addRecord("Description_1", Priority::None, false);
    list1.addRecord("Description_2", Priority::None, false);
    list1.addRecord("Description_3", Priority::None, false);

    EXPECT_EQ(true, list1.saveRecords("RecordDataFile.txt"));

    RecordList list2;

    EXPECT_EQ(true, list2.loadRecords("RecordDataFile.txt"));

    EXPECT_EQ(3u, list2.getListSize());
}

TEST(RecordListModel, RecordList_Save_Function)
{
    std::remove("RecordDataFile.txt");

    RecordList list1;

    list1.addRecord("Description_1", Priority::None, false);
    list1.addRecord("Description_2", Priority::None, false);
    list1.addRecord("Description_3", Priority::None, false);

    EXPECT_EQ(true, list1.saveRecords("RecordDataFile.txt"));

    RecordList list2;

    EXPECT_EQ(true, list2.loadRecords("RecordDataFile.txt"));

    EXPECT_EQ(3u, list2.getListSize());
}

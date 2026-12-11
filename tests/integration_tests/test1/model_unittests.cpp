#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "Record.h"
#include "RecordList.h"

// tests for Record

// default constructor
TEST(RecordTest, DefaultConstructor)
{
    std::remove("RecordDataFile.txt");
    Record record;

    EXPECT_EQ(record.getDescription(), "");
    EXPECT_EQ(record.getPriority(), None);
    EXPECT_FALSE(record.getDone());
}

// constructor with vals
TEST(RecordTest, record_constructor)
{
    std::remove("RecordDataFile.txt");
    Record record("Complete assignment 10", High, true);

    EXPECT_EQ(record.getDescription(), "Complete assignment 10");
    EXPECT_EQ(record.getPriority(), High);
    EXPECT_TRUE(record.getDone());
}

// change the description of item
TEST(RecordTest, PutDescription)
{
    std::remove("RecordDataFile.txt");
    Record record;

    record.setDescription("Study for exam 4");

    EXPECT_EQ(record.getDescription(), "Study for exam 4");
}

// change the priority of item
TEST(RecordTest, PutPriority)
{
    std::remove("RecordDataFile.txt");
    Record record;

    record.setPriority(Medium);

    EXPECT_EQ(record.getPriority(), Medium);
}

// change done status
TEST(RecordTest, PutDone)
{
    std::remove("RecordDataFile.txt");
    Record record;

    record.setDone(true);

    EXPECT_TRUE(record.getDone());
}

// RecordList tests

// RecordList constructor
TEST(RecordListTest, DefaultConstructor)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    EXPECT_EQ(records.getListSize(), 0);
}

// add valid record
TEST(RecordListTest, AddRecord)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    EXPECT_TRUE(records.addRecord("Complete assignment 10", High, false));
    EXPECT_EQ(records.getListSize(), 1);
}

// description has to be 2-64 characters, reject others
TEST(RecordListTest, RejectShortDesc)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    EXPECT_FALSE(records.addRecord("A", Low, false));
    EXPECT_EQ(records.getListSize(), 0);
}

// reject if description > 64
TEST(RecordListTest, RejectLongDesc)
{
    std::remove("RecordDataFile.txt");
    RecordList  records;
    std::string description(65, 'A');

    EXPECT_FALSE(records.addRecord(description, Low, false));
    EXPECT_EQ(records.getListSize(), 0);
}

// only whitespace is rejected
TEST(RecordListTest, RejectWhitespace)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    EXPECT_FALSE(records.addRecord("  ", Low, false));
    EXPECT_EQ(records.getListSize(), 0);
}

// tests valid priority vals
TEST(RecordListTest, RejectInvalidPriority)
{
    std::remove("RecordDataFile.txt");
    RecordList records;
    Priority   invalidPriority = static_cast<Priority>(99);

    EXPECT_FALSE(
        records.addRecord("Complete assignment 10", invalidPriority, false));
    EXPECT_EQ(records.getListSize(), 0);
}

// checks to make sure "none" priority works
TEST(RecordListTest, AddRecordNonePriority)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    EXPECT_TRUE(records.addRecord("Complete assignment 10", None, false));
    EXPECT_EQ(records.getListSize(), 1);
}

// checks for duplicate records
TEST(RecordListTest, RejectDuplicate)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    EXPECT_TRUE(records.addRecord("Complete assignment 10", High, false));
    EXPECT_FALSE(records.addRecord("Complete assignment 10", High, false));
    EXPECT_EQ(records.getListSize(), 1);
}

// checks that records with same description but different priority/status can
// be added
TEST(RecordListTest, RecordsSameDesc)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    EXPECT_TRUE(records.addRecord("Complete assignment 10", High, false));
    EXPECT_TRUE(records.addRecord("Complete assignment 10", Low, false));
    EXPECT_TRUE(records.addRecord("Complete assignment 10", High, true));

    EXPECT_EQ(records.getListSize(), 3);
}

// search by description
TEST(RecordListTest, SearchDescription)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    records.addRecord("Complete assignment 10", High, false);

    const Record* result =
        records.searchRecord(std::string("Complete assignment 10"));

    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->getDescription(), "Complete assignment 10");
}

// searching for record by priority
TEST(RecordListTest, SearchPriority)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    records.addRecord("Complete assignment 10", High, false);

    const Record* result = records.searchRecord(High);

    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->getPriority(), High);
}

// search for record by done status
TEST(RecordListTest, SearchDoneStatus)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    records.addRecord("Complete assignment 10", High, true);

    const Record* result = records.searchRecord(true);

    ASSERT_NE(result, nullptr);
    EXPECT_TRUE(result->getDone());
}

// search for record that is absent (doesn't exist)
TEST(RecordListTest, SearchAbsentRecord)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    EXPECT_EQ(records.searchRecord("Missing task"), nullptr);
}

// tests to see if records are in the order they were inserted
TEST(RecordListTest, InsertedOrder)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    records.addRecord("Number 1", Low, false);
    records.addRecord("Number 2", High, true);
    records.addRecord("Number 3", Medium, false);

    std::vector<std::string> descriptions;

    for (auto it = records.begin(); it != records.end(); ++it) {
        descriptions.push_back(it->getDescription());
    }

    ASSERT_EQ(descriptions.size(), 3);
    EXPECT_EQ(descriptions[0], "Number 1");
    EXPECT_EQ(descriptions[1], "Number 2");
    EXPECT_EQ(descriptions[2], "Number 3");
}

// delete by description test
TEST(RecordListTest, DeleteByDesc)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    records.addRecord("Complete assignment 10", High, false);

    EXPECT_TRUE(records.deleteRecord("Complete assignment 10"));
    EXPECT_EQ(records.getListSize(), 0);
}

// tests that deleting partial desc removes all matches
TEST(RecordListTest, DeletePartialMatch)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    records.addRecord("Complete assignment 10", High, false);
    records.addRecord("Complete assignment 11", Medium, false);
    records.addRecord("Study for exam", High, false);

    EXPECT_TRUE(records.deleteRecord("assignment"));
    EXPECT_EQ(records.getListSize(), 1);
    EXPECT_NE(records.searchRecord(std::string("Study for exam")), nullptr);
}

TEST(RecordListTest, DeleteAbsentRecord)
{
    std::remove("RecordDataFile.txt");
    RecordList records;

    records.addRecord("Complete assignment 10", High, false);

    EXPECT_FALSE(records.deleteRecord("Missing task"));
    EXPECT_EQ(records.getListSize(), 1);
}

TEST(RecordListTest, SaveRecords)
{
    std::remove("RecordDataFile.txt");

    {
        RecordList records;

        EXPECT_TRUE(records.addRecord("Complete assignment 10", High, false));
        EXPECT_TRUE(records.addRecord("Study for exam", Medium, true));

        EXPECT_TRUE(records.saveRecords("test_save.txt"));
    }

    std::ifstream inputFile("test_save.txt");

    ASSERT_TRUE(inputFile.is_open());

    std::string description;
    int         priority;
    bool        done;

    ASSERT_TRUE(inputFile >> std::quoted(description) >> priority >> done);
    EXPECT_EQ(description, "Complete assignment 10");
    EXPECT_EQ(priority, High);
    EXPECT_FALSE(done);

    ASSERT_TRUE(inputFile >> std::quoted(description) >> priority >> done);
    EXPECT_EQ(description, "Study for exam");
    EXPECT_EQ(priority, Medium);
    EXPECT_TRUE(done);

    inputFile.close();

    std::remove("test_save.txt");
    std::remove("RecordDataFile.txt");
}

TEST(RecordListTest, LoadRecords)
{
    std::remove("RecordDataFile.txt");

    {
        std::ofstream outputFile("test_load.txt");

        ASSERT_TRUE(outputFile.is_open());

        outputFile << std::quoted("Complete assignment 10") << " "
                   << static_cast<int>(High) << " " << false << '\n';

        outputFile << std::quoted("Study for exam") << " "
                   << static_cast<int>(Medium) << " " << true << '\n';

        outputFile.close();

        RecordList records;

        EXPECT_TRUE(records.loadRecords("test_load.txt"));
        EXPECT_EQ(records.getListSize(), 2);

        const Record* firstRecord =
            records.searchRecord(std::string("Complete assignment 10"));

        ASSERT_NE(firstRecord, nullptr);
        EXPECT_EQ(firstRecord->getPriority(), High);
        EXPECT_FALSE(firstRecord->getDone());

        const Record* secondRecord =
            records.searchRecord(std::string("Study for exam"));

        ASSERT_NE(secondRecord, nullptr);
        EXPECT_EQ(secondRecord->getPriority(), Medium);
        EXPECT_TRUE(secondRecord->getDone());
    }

    std::remove("test_load.txt");
    std::remove("RecordDataFile.txt");
}

TEST(RecordListTest, LoadMissingFile)
{
    std::remove("RecordDataFile.txt");

    {
        RecordList records;

        EXPECT_FALSE(records.loadRecords("missing_file.txt"));
    }

    std::remove("RecordDataFile.txt");
}

/*
 * Record model unit tests
 */

#include <gtest/gtest.h>

#include "Record.h"

namespace {

TEST(RecordModel, Record_None_False)
{
    const Record record("Description", Priority::None, 0);

    EXPECT_EQ(std::string("Description"), record.getDescription());
    EXPECT_EQ(Priority::None, record.getPriority());
    EXPECT_EQ(false, record.getDone());
}

TEST(RecordModel, Record_Low_False)
{
    const Record record("Description", Priority::Low, 0);

    EXPECT_EQ(std::string("Description"), record.getDescription());
    EXPECT_EQ(Priority::Low, record.getPriority());
    EXPECT_EQ(false, record.getDone());
}

TEST(RecordModel, Record_Medium_True)
{
    const Record record("Description", Priority::Medium, 1);

    EXPECT_EQ(std::string("Description"), record.getDescription());
    EXPECT_EQ(Priority::Medium, record.getPriority());
    EXPECT_EQ(true, record.getDone());
}

TEST(RecordModel, Record_High_True)
{
    const Record record("Description", Priority::High, 1);

    EXPECT_EQ(std::string("Description"), record.getDescription());
    EXPECT_EQ(Priority::High, record.getPriority());
    EXPECT_EQ(true, record.getDone());
}

} // namespace

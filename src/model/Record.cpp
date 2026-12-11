//===========================================================
// Record.cpp
// Created by: Takumi Magoshi
//
//=========================================================

#include "Record.h"

Record::Record()
{
    description = "";
    priority = None;
    done = false;
}

Record::Record(const std::string& newDescription, const Priority& newPriority,
    const bool& newDone)
{
    description = newDescription;
    priority = newPriority;
    done = newDone;
}

void
Record::setDescription(const std::string& newDescription)
{
    description = newDescription;
}

void
Record::setPriority(const Priority& newPriority)
{
    priority = newPriority;
}

void
Record::setDone(const bool& newDone)
{
    done = newDone;
}

std::string
Record::getDescription() const
{
    return description;
}

Priority
Record::getPriority() const
{
    return priority;
}

bool
Record::getDone() const
{
    return done;
}

bool
Record::operator==(const Record& other) const
{
    return (description == other.getDescription() &&
            priority == other.getPriority() && done == other.getDone());
}

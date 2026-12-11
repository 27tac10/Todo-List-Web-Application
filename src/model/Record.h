//===========================================================
// Record.h
// Created by: Takumi Magoshi
//
//=========================================================

#ifndef RECORD_H
#define RECORD_H

#include <string>

enum Priority {
    None,
    Low,
    Medium,
    High
};

class Record {
    public:
        Record();
        Record(const std::string&, const Priority&, const bool&);
        void        setDescription(const std::string&);
        void        setPriority(const Priority&);
        void        setDone(const bool&);
        std::string getDescription() const;
        Priority    getPriority() const;
        bool        getDone() const;
        bool        operator==(const Record&) const;

    private:
        std::string description;
        Priority    priority;
        bool        done;
};

#endif // RECORD_H
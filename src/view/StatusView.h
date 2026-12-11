//===========================================================
// StatusView.h
// Created by: Takumi Magoshi
//
//=========================================================

#ifndef STATUSVIEW_H
#define STATUSVIEW_H

#include <string>

#include <Wt/WContainerWidget.h>

class StatusView : public Wt::WContainerWidget {
    public:
        StatusView(bool, const std::string&);

        bool getStatus() const;

    private:
        bool status;
};

#endif // STATUSVIEW_H
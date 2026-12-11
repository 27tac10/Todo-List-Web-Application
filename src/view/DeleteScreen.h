//----------------------------------------------------
// DeleteScreen.h
// Created By: Betsy Wilson
//----------------------------------------------------

#ifndef DELETESCREEN_H
#define DELETESCREEN_H

// #include<iostream>

#include <Wt/WContainerWidget.h>
#include <string>

class RecordList;

namespace Wt {
class WLineEdit;
class WText;
class WPushButton;
class WContainerWidget;
}

class DeleteScreen : public Wt::WContainerWidget {
    public:
        explicit DeleteScreen(RecordList* list);

    private:
        void searchRecords();
        void deleteRecords();

        RecordList* list;

        Wt::WLineEdit*        descriptionEdit;
        Wt::WText*            resultText;
        Wt::WContainerWidget* matchesContainer;

        Wt::WPushButton* searchButton;
        Wt::WPushButton* deleteButton;

        std::string searchDescription;
        bool        matchesFound;
};

#endif

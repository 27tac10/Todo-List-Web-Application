//===========================================================
// AddScreen.h
// Created by: Kadie Comi
//
//=========================================================

#ifndef ADDSCREEN_H
#define ADDSCREEN_H

#include <Wt/WContainerWidget.h>

#include "RecordList.h"

namespace Wt {
class WLineEdit;
class WComboBox;
class WCheckBox;
class WText;
class WPushButton;
}

class AddScreen : public Wt::WContainerWidget {
    public:
        AddScreen(RecordList*);

        Wt::Signal<>& actionSuccess() { return success; }
        Wt::Signal<>& actionFailure() { return failure; }

    private:
        void addNewRecord();

        RecordList* list;

        Wt::WLineEdit*   descriptionEdit;
        Wt::WComboBox*   priorityEdit;
        Wt::WCheckBox*   doneCheckBox;
        Wt::WText*       resultText;
        Wt::WPushButton* addButton;

        Wt::Signal<> success;
        Wt::Signal<> failure;
};

#endif /* ADDSCREEN_H */

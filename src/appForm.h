//===========================================================
// appForm.h
// Modified by: Takumi Magoshi
//
//=========================================================
#ifndef FORM_H
#define FORM_H

#include "RecordList.h"
#include <Wt/WApplication.h>

namespace Wt {
class WContainerWidget;
}

class TodoList : public Wt::WApplication {
    public:
        explicit TodoList(const Wt::WEnvironment&);

    private:
        // private members
        void onInternalPathChange();
        void createHeaderContainer();
        void createNavigationContainer();
        void showHomeScreen();
        void createFooterContainer();

        void addRecord();
        void viewRecord();
        void deleteRecord();

        void resultAddSuccess();
        void resultAddFailure();
        void resultDeleteSuccess();
        void resultDeleteFailure();
        void resetInternalPath();

        RecordList            list;
        std::string           appName;
        Wt::WContainerWidget* content;
};

#endif /* FORM_H */

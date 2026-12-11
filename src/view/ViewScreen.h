//---------------------------------------------------------------------
// File name: ViewScreen.h
// Created by: Betsy Wilson
//--------------------------------------------------------------------
#ifndef VIEWSCREEN_H
#define VIEWSCREEN_H
#include <Wt/WContainerWidget.h>

class RecordList;

namespace Wt {
class WContainerWidget;
}

class ViewScreen : public Wt::WContainerWidget {
    public:
        explicit ViewScreen(RecordList* list);

    private:
        RecordList*           list;
        Wt::WContainerWidget* recordsContainer;
};

#endif

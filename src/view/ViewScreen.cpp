
//===========================================================
// ViewScreen.cpp
// Created by: Betsy Wilson
//
//=========================================================

#include <memory>
#include <string>

#include <Wt/WBreak.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WText.h>

#include "Record.h"
#include "RecordList.h"
#include "ViewScreen.h"

using namespace Wt;

ViewScreen::ViewScreen(RecordList* newList)
{
    list = newList;

    addWidget(std::make_unique<WText>("Todo List"));
    addWidget(std::make_unique<WBreak>());

    recordsContainer = addWidget(std::make_unique<WContainerWidget>());

    if (list == nullptr || list->getListSize() == 0) {
        recordsContainer->addWidget(
            std::make_unique<WText>("There are no records to display."));
        return;
    }

    for (auto it = list->begin(); it != list->end(); ++it) {

        auto description = std::make_unique<WText>(it->getDescription());
        description->setTextFormat(Wt::TextFormat::Plain);
        recordsContainer->addWidget(std::move(description));

        recordsContainer->addWidget(std::make_unique<WBreak>());

        std::string priority;

        switch (it->getPriority()) {
            case 0:
                priority = "None";
                break;
            case 1:
                priority = "Low";
                break;
            case 2:
                priority = "Medium";
                break;
            case 3:
                priority = "High";
                break;
        }

        recordsContainer->addWidget(
            std::make_unique<WText>("Priority: " + priority));

        recordsContainer->addWidget(std::make_unique<WBreak>());

        std::string status = it->getDone() ? "Complete" : "Incomplete";

        recordsContainer->addWidget(
            std::make_unique<WText>("Status: " + status));

        recordsContainer->addWidget(std::make_unique<WBreak>());

        recordsContainer->addWidget(std::make_unique<WBreak>());
    }
}

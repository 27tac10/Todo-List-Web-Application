//=========================================================
// DeleteScreen.cpp
// Created by: Betsy Wilson
//========================================================
//

#include <memory>
#include <string>

#include <Wt/WBreak.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WLabel.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>

#include "DeleteScreen.h"
#include "Record.h"
#include "RecordList.h"

using namespace Wt;

DeleteScreen::DeleteScreen(RecordList* list) :
    list(list), searchDescription(""), matchesFound(false)
{
    addWidget(std::make_unique<WText>("Delete Todo Item"));
    addWidget(std::make_unique<WBreak>());

    auto label = addWidget(std::make_unique<WLabel>("Description to search:"));

    descriptionEdit = addWidget(std::make_unique<WLineEdit>());

    descriptionEdit->setFocus();
    label->setBuddy(descriptionEdit);

    addWidget(std::make_unique<WBreak>());

    searchButton = addWidget(std::make_unique<WPushButton>("Search"));

    searchButton->clicked().connect(this, &DeleteScreen::searchRecords);

    addWidget(std::make_unique<WBreak>());

    matchesContainer = addWidget(std::make_unique<WContainerWidget>());

    resultText = addWidget(std::make_unique<WText>(""));

    addWidget(std::make_unique<WBreak>());

    deleteButton =
        addWidget(std::make_unique<WPushButton>("Delete Matching Records"));

    deleteButton->clicked().connect(this, &DeleteScreen::deleteRecords);

    deleteButton->setDisabled(true);
}

void
DeleteScreen::searchRecords()
{
    searchDescription = descriptionEdit->text().toUTF8();

    if (searchDescription.find_first_not_of(" \t\n\r") == std::string::npos) {

        resultText->setText("Please enter a description to search.");
        matchesFound = false;
        deleteButton->setDisabled(true);
        matchesContainer->clear();
        return;
    }

    matchesContainer->clear();
    matchesFound = false;

    if (list == nullptr || list->getListSize() == 0) {
        resultText->setText("There are no records to search.");
        deleteButton->setDisabled(true);
        return;
    }

    unsigned int matchCount = 0;

    for (auto it = list->begin(); it != list->end(); ++it) {

        if (it->getDescription().find(searchDescription) != std::string::npos) {

            matchesFound = true;
            matchCount++;

            auto description = std::make_unique<WText>(it->getDescription());
            description->setTextFormat(Wt::TextFormat::Plain);
            matchesContainer->addWidget(std::move(description));

            matchesContainer->addWidget(std::make_unique<WBreak>());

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

            matchesContainer->addWidget(
                std::make_unique<WText>("Priority: " + priority));

            matchesContainer->addWidget(std::make_unique<WBreak>());

            std::string status = it->getDone() ? "Complete" : "Incomplete";

            matchesContainer->addWidget(
                std::make_unique<WText>("Status: " + status));

            matchesContainer->addWidget(std::make_unique<WBreak>());

            matchesContainer->addWidget(std::make_unique<WBreak>());
        }
    }

    if (matchesFound) {
        resultText->setText(
            std::to_string(matchCount) + " matching record(s) found.");

        deleteButton->setDisabled(false);
    } else {
        resultText->setText("No matching records found.");
        deleteButton->setDisabled(true);
    }
}

void
DeleteScreen::deleteRecords()
{
    if (!matchesFound || list == nullptr) {
        resultText->setText("No matching records to delete.");
        return;
    }

    bool deleted = list->deleteRecord(searchDescription);

    matchesContainer->clear();
    matchesFound = false;
    deleteButton->setDisabled(true);

    if (deleted) {
        resultText->setText("Successfully deleted matching records.");
    } else {
        resultText->setText("No records were deleted.");
    }
}

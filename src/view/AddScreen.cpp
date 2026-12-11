//===========================================================
// AddScreen.cpp
// Created by: Kadie Comi
//
//=========================================================

#include <memory>
#include <string>

#include <Wt/WBreak.h>
#include <Wt/WCheckBox.h>
#include <Wt/WComboBox.h>
#include <Wt/WLabel.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WText.h>

#include "AddScreen.h"

using namespace Wt;

// constructor
AddScreen::AddScreen(RecordList* l)
{
    list = l;

    auto lb1 = addWidget(std::make_unique<WLabel>("Description:"));

    descriptionEdit = addWidget(std::make_unique<WLineEdit>());
    descriptionEdit->setFocus();
    lb1->setBuddy(descriptionEdit);

    addWidget(std::make_unique<WBreak>());

    auto lb2 = addWidget(std::make_unique<WLabel>("Priority:"));
    priorityEdit = addWidget(std::make_unique<WComboBox>());

    priorityEdit->addItem("None");
    priorityEdit->addItem("Low");
    priorityEdit->addItem("Medium");
    priorityEdit->addItem("High");
    lb2->setBuddy(priorityEdit);

    addWidget(std::make_unique<WBreak>());

    doneCheckBox = addWidget(std::make_unique<WCheckBox>("Done"));

    addWidget(std::make_unique<WBreak>());

    addButton = addWidget(std::make_unique<WPushButton>("Add item"));

    addButton->clicked().connect(this, &AddScreen::addNewRecord);

    resultText = addWidget(std::make_unique<WText>(""));
}

void
AddScreen::addNewRecord()
{
    std::string description = descriptionEdit->text().toUTF8();
    Priority    priority = static_cast<Priority>(priorityEdit->currentIndex());
    bool        done = doneCheckBox->isChecked();

    if (description.length() < 2 || description.length() > 64) {
        resultText->setText("Description must be between 2 and 64 characters.");
    } else if (description.find_first_not_of(" \t\n\r") == std::string::npos) {
        resultText->setText("Description cannot contain only whitespace.");
    } else {
        if (list->addRecord(description, priority, done)) {
            resultText->setText("Record has been created.");
            descriptionEdit->setText("");
        } else {
            resultText->setText("Failed adding a record");
        }
    }
}

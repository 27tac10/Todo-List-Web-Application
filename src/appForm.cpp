//===========================================================
// appForm.cpp
// Modified by: Takumi Magoshi
//
//=========================================================
#include <memory>
#include <utility>

#include <Wt/WAnchor.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WText.h>

#include "AddScreen.h"
#include "DeleteScreen.h"
#include "Record.h"
#include "RecordList.h"
#include "StatusView.h"
#include "ViewScreen.h"
#include "appForm.h"

using namespace Wt;

TodoList::TodoList(const Wt::WEnvironment& env) :
    WApplication{env}, appName{"Todo List Application"}
{
    setTitle(appName);

    createHeaderContainer();
    createNavigationContainer();

    auto contentContainer = std::make_unique<WContainerWidget>();
    contentContainer->addStyleClass("content");
    content = contentContainer.get();
    root()->addWidget(std::move(contentContainer));
    showHomeScreen();

    createFooterContainer();

    internalPathChanged().connect(this, &TodoList::onInternalPathChange);
}

void
TodoList::onInternalPathChange()
{
    if (internalPath() == "/home") {
        showHomeScreen();
    } else if (internalPath() == "/add") {
        addRecord();
    } else if (internalPath() == "/view") {
        viewRecord();
    } else if (internalPath() == "/delete") {
        deleteRecord();
    }
}

void
TodoList::createHeaderContainer()
{
    auto header = std::make_unique<WContainerWidget>();
    header->addStyleClass("header");
    header->addWidget(std::make_unique<WText>("<h1>" + appName + "</h1>"));
    root()->addWidget(std::move(header));
}

void
TodoList::createNavigationContainer()
{
    auto nav = std::make_unique<WContainerWidget>();
    nav->setPadding(5);

    auto homeAnchor = nav->addNew<Wt::WAnchor>("/home", "Home");
    homeAnchor->setLink(Wt::WLink(Wt::LinkType::InternalPath, "/home"));
    nav->addNew<Wt::WText>(" | ");

    auto addAnchor = nav->addNew<Wt::WAnchor>("/add", "Add");
    addAnchor->setLink(Wt::WLink(Wt::LinkType::InternalPath, "/add"));
    nav->addNew<Wt::WText>(" | ");

    auto viewAnchor = nav->addNew<Wt::WAnchor>("/view", "View");
    viewAnchor->setLink(Wt::WLink(Wt::LinkType::InternalPath, "/view"));
    nav->addNew<Wt::WText>(" | ");

    auto deleteAnchor = nav->addNew<Wt::WAnchor>("/delete", "Delete");
    deleteAnchor->setLink(Wt::WLink(Wt::LinkType::InternalPath, "/delete"));

    root()->addWidget(std::move(nav));
}

void
TodoList::showHomeScreen()
{
    unsigned int listSize;

    assert(content != nullptr);
    content->clear();

    listSize = list.getListSize();

    if (listSize == 0) {
        auto text =
            std::make_unique<WText>("There is no record on the todo list.");
        content->addWidget(std::move(text));
    } else if (listSize == 1) {
        auto text =
            std::make_unique<WText>("There is 1 record on the todo list.");
        content->addWidget(std::move(text));
    } else {
        auto text =
            std::make_unique<WText>("There are " + std::to_string(listSize) +
                                    " records on the todo list.");
        content->addWidget(std::move(text));
    }
}

void
TodoList::createFooterContainer()
{
    auto footer = std::make_unique<WContainerWidget>();
    footer->addStyleClass("footer");
    footer->addWidget(
        std::make_unique<WText>("Developed by Betsy, Kadie, Takumi."));
    root()->addWidget(std::move(footer));
}

void
TodoList::addRecord()
{
    assert(content != nullptr);
    content->clear();

    auto record = std::make_unique<AddScreen>(&list);
    record->actionSuccess().connect(this, &TodoList::resultAddSuccess);
    record->actionFailure().connect(this, &TodoList::resultAddFailure);
    content->addWidget(std::move(record));
}

void
TodoList::viewRecord()
{
    assert(content != nullptr);
    content->clear();

    auto viewRecord = std::make_unique<ViewScreen>(&list);
    content->addWidget(std::move(viewRecord));
}

void
TodoList::deleteRecord()
{
    assert(content != nullptr);
    content->clear();

    auto deleteRecord = std::make_unique<DeleteScreen>(&list);
    content->addWidget(std::move(deleteRecord));
}

void
TodoList::resultAddSuccess()
{
    assert(content != nullptr);
    content->clear();

    content->addWidget(
        std::make_unique<StatusView>(true, "Success! Record added."));
    setInternalPath("/", true);
}

void
TodoList::resultAddFailure()
{
    assert(content != nullptr);
    content->clear();

    content->addWidget(
        std::make_unique<StatusView>(false, "Add failed, please try again."));
    setInternalPath("/", true);
}

void
TodoList::resultDeleteSuccess()
{
    assert(content != nullptr);
    content->clear();

    content->addWidget(
        std::make_unique<StatusView>(true, "Success! Record deleted."));
    setInternalPath("/", true);
}

void
TodoList::resultDeleteFailure()
{
    assert(content != nullptr);
    content->clear();

    content->addWidget(std::make_unique<StatusView>(
        false, "Delete failed, please try again."));
    setInternalPath("/", true);
}

void
TodoList::resetInternalPath()
{
    setInternalPath("/", true);
}

//===========================================================
// StatusView.cpp
// Created by: Takumi Magoshi
//
//=========================================================

#include <memory>
#include <string>

#include <Wt/WText.h>

#include "StatusView.h"

using namespace Wt;

StatusView::StatusView(bool s, const std::string& text)
{
    status = s;
    addWidget(std::make_unique<WText>(text));
}

bool
StatusView::getStatus() const
{
    return status;
}

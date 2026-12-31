#pragma once

#include <QWidget>
#include <functional>

class RulesPage : public QWidget
{
public:
    explicit RulesPage(QWidget *parent = nullptr);

    void setBackCallback(std::function<void()> callback);

private:
    std::function<void()> backCallback;
};
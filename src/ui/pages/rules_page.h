
#pragma once

#include <QWidget>
#include <QVector>
#include <functional>

#include "models/organization_profile.h"

class RulesPage : public QWidget
{
public:
    explicit RulesPage(QWidget *parent = nullptr);

    void setBackCallback(std::function<void()> callback);

private:
    std::function<void()> backCallback;

    QVector<OrganizationProfile> profiles;
};

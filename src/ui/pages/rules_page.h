#pragma once

#include <QWidget>
#include <QVector>
#include <memory>
#include <functional>

#include "models/organization_profile.h"

class RulesPage : public QWidget
{
public:
    explicit RulesPage(QWidget *parent = nullptr);

    void setBackCallback(std::function<void()> callback);

private:
    class HoverActionRow;

    std::function<void()> backCallback;
    std::shared_ptr<std::function<void(int)>> updatePresetDetails;

    QVector<OrganizationProfile> profiles;
};

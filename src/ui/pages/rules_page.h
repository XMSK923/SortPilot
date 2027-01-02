
#pragma once

#include <QWidget>
#include <QVector>
#include <memory>
#include <functional>

#include "models/organization_profile.h"

class ProfileService;

class RulesPage : public QWidget
{
public:
    explicit RulesPage(
        ProfileService& profileService,
        QWidget *parent = nullptr
    );

    void setBackCallback(std::function<void()> callback);

private:
    class HoverActionRow;

    ProfileService& profileService;

    std::function<void()> backCallback;
    std::shared_ptr<std::function<void(int)>> updatePresetDetails;

    QVector<OrganizationProfile> profiles;
};

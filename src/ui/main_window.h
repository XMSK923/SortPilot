
#pragma once

#include <QMainWindow>

#include "database/database_manager.h"
#include "profiles/profile_repository.h"
#include "profiles/profile_service.h"

class QStackedWidget;

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QStackedWidget *pageStack;

    DatabaseManager databaseManager;
    ProfileRepository profileRepository;
    ProfileService profileService;
};

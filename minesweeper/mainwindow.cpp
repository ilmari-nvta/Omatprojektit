#include "mainwindow.h"
#include "newgame.h"
#include <QGridLayout>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ongoing_(nullptr)
{
    QWidget* central = new QWidget(this);
    QGridLayout* mainlayout = new QGridLayout(central);

    QPushButton* homebtn = new QPushButton("Home", this);
    homebtn->setFixedWidth(50);
    connect(homebtn, &QPushButton::clicked, this, &MainWindow::gohome);
    QWidget* gamewindow = new QWidget(this);
    layout_ = new QStackedLayout(gamewindow);

    mainlayout->addWidget(gamewindow, 1, 0);
    mainlayout->addWidget(homebtn, 0, 1);

    menu_ = new MainMenu(this);
    connect(menu_, &MainMenu::play, this, &MainWindow::startgame);
    NewGame* newgamewindow = new NewGame(this);
    connect(newgamewindow, &NewGame::game, this, &MainWindow::newgame);
    layout_->addWidget(menu_);
    layout_->addWidget(newgamewindow);

    setCentralWidget(central);
}

void MainWindow::startgame(bool newgame)
{
    if (newgame){
        layout_->setCurrentIndex(1);
    } else {
        layout_->setCurrentIndex(2);
    }
}

void MainWindow::newgame(char difficulty)
{
    if (ongoing_) {
        layout_->removeWidget(ongoing_);
        delete ongoing_;
    }
    ongoing_ = new MineSweeper(this, difficulty);
    layout_->addWidget(ongoing_);
    layout_->setCurrentIndex(2);

    menu_->enablecontinue();
}

void MainWindow::gohome()
{
    layout_->setCurrentIndex(0);
}



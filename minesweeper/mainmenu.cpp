#include "mainmenu.h"
#include <QGridLayout>
#include <QLabel>

MainMenu::MainMenu(QWidget *parent)
    : QWidget{parent}
{
    QGridLayout* lout = new QGridLayout(this);

    QLabel* title = new QLabel("MineSweeper", this);
    title->setStyleSheet("font-size: 30px;"
                         "color: green;");
    title->setAlignment(Qt::AlignCenter);

    QPushButton* newgamebtn = new QPushButton("New Game", this);
    connect(newgamebtn, &QPushButton::clicked, this, [this](){emit play(true);});

    continue_ = new QPushButton("Continue", this);
    continue_->setDisabled(true);
    connect(continue_, &QPushButton::clicked, this, [this](){emit play(false);});

    lout->addWidget(title, 0, 0);
    lout->addWidget(newgamebtn, 1, 0);
    lout->addWidget(continue_, 2, 0);
}

void MainMenu::enablecontinue(bool done)
{
    continue_->setEnabled(done);
}




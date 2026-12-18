#include "newgame.h"
#include <QPushButton>
#include <QGridLayout>

NewGame::NewGame(QWidget *parent)
    : QWidget{parent}
{
    QGridLayout* lout = new QGridLayout(this);

    QPushButton* easybutton = new QPushButton("Easy", this);
    lout->addWidget(easybutton, 0, 0);
    connect(easybutton, &QPushButton::clicked, this, [this](){emit game('e');});

    QPushButton* normalbutton = new QPushButton("Normal", this);
    lout->addWidget(normalbutton, 1, 0);
    connect(normalbutton, &QPushButton::clicked, this, [this](){emit game('n');});

    QPushButton* hardbutton = new QPushButton("Hard", this);
    lout->addWidget(hardbutton, 2, 0);
    connect(hardbutton, &QPushButton::clicked, this, [this](){emit game('h');});
}

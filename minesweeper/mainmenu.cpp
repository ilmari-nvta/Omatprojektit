#include "mainmenu.h"
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>

MainMenu::MainMenu(QWidget *parent)
    : QWidget{parent}
{
    QGridLayout* lout = new QGridLayout(this);

    QLabel* title = new QLabel(this);
    title->setText("MineSweeper");
    title->setStyleSheet("font-size: 30px;"
                         "color: green;");
    title->setAlignment(Qt::AlignCenter);
    QPushButton* newgamebtn = new QPushButton(this);
    newgamebtn->setText("New Game");
    QPushButton* continuebtn = new QPushButton(this);
    continuebtn->setText("Continue");
    continuebtn->setDisabled(true);

    lout->addWidget(title, 0, 0);
    lout->addWidget(newgamebtn, 1, 0);
    lout->addWidget(continuebtn, 2, 0);

}

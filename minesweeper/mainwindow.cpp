#include "mainwindow.h"
#include "newgame.h"
#include <QGridLayout>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), min_(0), sec_(0), ongoing_(nullptr)
{
    QWidget* central = new QWidget(this);
    QGridLayout* mainlayout = new QGridLayout(central);

    // Kello:
    timer_ = new QTimer(this);
    connect(timer_, &QTimer::timeout, this, &MainWindow::update_time);
    time_label_ = new QLabel(this);
    time_label_->setAlignment(Qt::AlignCenter);
    time_label_->setStyleSheet("font-size: 30px;");
    // Kotiin -nappi:
    QPushButton* homebtn = new QPushButton("Home", this);
    homebtn->setFixedWidth(50);
    connect(homebtn, &QPushButton::clicked, this, &MainWindow::gohome);
    // Aloitusnäyttö:
    menu_ = new MainMenu(this);
    connect(menu_, &MainMenu::play, this, &MainWindow::startgame);
    // Uusi peli -ikkuna:
    NewGame* newgamewindow = new NewGame(this);
    connect(newgamewindow, &NewGame::game, this, &MainWindow::newgame);
    // Widget, jossa näkyvillä joko MainMenu, NewGame tai MineSweeper:
    QWidget* gamewindow = new QWidget(this);
    layout_ = new QStackedLayout(gamewindow);
    layout_->addWidget(menu_);
    layout_->addWidget(newgamewindow);
    // Flagmode nappi:
    flag_checkbox_ = new QCheckBox("Flag mode", this);

    mainlayout->addWidget(time_label_, 0, 0);
    mainlayout->addWidget(gamewindow, 1, 0, Qt::AlignCenter);
    mainlayout->addWidget(homebtn, 0, 1);
    mainlayout->addWidget(flag_checkbox_, 1, 1);
    time_label_->hide();
    flag_checkbox_->hide();
    setCentralWidget(central);
}

void MainWindow::startgame(bool newgame)
{
    if (newgame){
        // Mennään NewGame ikkunaan luomaan uusi peli.
        layout_->setCurrentIndex(1);
    } else {
        gotogame();
    }
}

void MainWindow::newgame(int difficulty)
{
    // Poistetaan vanha peli jos sellainen on jo.
    if (ongoing_) {
        layout_->removeWidget(ongoing_);
        delete ongoing_;
    }
    // Luodaan uusi peli annetulla vaikeustasolla.
    ongoing_ = new MineSweeper(this, difficulty);
    // Yhdistetään flagmode nykyiseen peliin.
    flag_checkbox_->setChecked(false);
    connect(flag_checkbox_, &QCheckBox::toggled,
            this, [this](bool checked){ongoing_->set_flag_mode(checked);});
    connect(ongoing_, &MineSweeper::stop_time, this, &MainWindow::stop_game);
    layout_->addWidget(ongoing_);
    menu_->enablecontinue(true);
    // Asetetaan kello alkutilaan uutta peliä varten.
    min_ = 0;
    sec_ = 0;
    time_label_->setText("00 : 00");
    gotogame();
}

void MainWindow::gotogame()
{
    // Kello takaisin päälle.
    timer_->start(1000);
    time_label_->show();
    // Flagmode nappi myös esiin.
    flag_checkbox_->show();
    // Mennään pelisivulle.
    layout_->setCurrentIndex(2);
}

void MainWindow::gohome()
{
    // Kello pois päältä.
    timer_->stop();
    time_label_->hide();
    // Flagmode nappi piiloon.
    flag_checkbox_->hide();
    // Mennään aloitusnäyttöön.
    layout_->setCurrentIndex(0);
}

void MainWindow::update_time()
{
    sec_ += 1;
    if (sec_ == 60) {
        min_ += 1;
        sec_ = 0;
    }
    QString time = QString("%1").arg(min_, 2, 10, QChar('0')) + " : ";
    time += QString("%1").arg(sec_, 2, 10, QChar('0'));
    time_label_->setText(time);
}

void MainWindow::stop_game()
{
    timer_->stop();
    menu_->enablecontinue(false);
}



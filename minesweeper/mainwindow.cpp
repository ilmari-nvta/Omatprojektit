#include "mainwindow.h"
#include "newgame.h"
#include <QGridLayout>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), min_(0), sec_(0), ongoing_(nullptr)
{
    QWidget* central = new QWidget(this);
    mainlayout_ = new QGridLayout(central);

    timer_ = new QTimer(this);
    connect(timer_, &QTimer::timeout, this, &MainWindow::update_time);
    time_label_ = new QLabel(this);
    time_label_->setAlignment(Qt::AlignCenter);
    time_label_->setStyleSheet("font-size: 30px;");
    mainlayout_->addWidget(time_label_, 0, 0);
    time_label_->hide();
    QPushButton* homebtn = new QPushButton("Home", this);
    homebtn->setFixedWidth(50);
    connect(homebtn, &QPushButton::clicked, this, &MainWindow::gohome);
    QWidget* gamewindow = new QWidget(this);
    layout_ = new QStackedLayout(gamewindow);
    flag_checkbox_ = new QCheckBox("Flag mode", this);
    flag_checkbox_->hide();

    mainlayout_->addWidget(flag_checkbox_, 1, 1);
    mainlayout_->addWidget(gamewindow, 1, 0);
    mainlayout_->addWidget(homebtn, 0, 1);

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
        timer_->start(1000);
        time_label_->show();
        flag_checkbox_->show();
    }
}

void MainWindow::newgame(int difficulty)
{
    if (ongoing_) {
        layout_->removeWidget(ongoing_);
        delete ongoing_;
    }
    ongoing_ = new MineSweeper(this, difficulty);
    flag_checkbox_->setChecked(false);
    connect(flag_checkbox_, &QCheckBox::toggled,
            this, [this](bool checked){ongoing_->set_flag_mode(checked);});
    connect(ongoing_, &MineSweeper::stop_time, this, &MainWindow::stop_game);
    layout_->addWidget(ongoing_);
    layout_->setCurrentIndex(2);

    menu_->enablecontinue(true);
    min_ = 0;
    sec_ = 0;
    timer_->start(1000);
    time_label_->setText("00 : 00");
    time_label_->show();
    flag_checkbox_->show();
}

void MainWindow::gohome()
{
    flag_checkbox_->hide();
    timer_->stop();
    time_label_->hide();
    layout_->setCurrentIndex(0);
}

void MainWindow::update_time()
{
    if (sec_ == 60) {
        min_ += 1;
        sec_ = 0;
    } else {
        sec_ += 1;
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



#include "mainwindow.h"
#include "mainmenu.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QWidget* central = new QWidget(this);
    layout_ = new QStackedLayout(central);
    MainMenu* menu = new MainMenu(this);
    //NewGame* newgame = new NewGame(this);
    //MineSweeper* game = new MineSweeper(this);
    layout_->addWidget(menu);

    setCentralWidget(central);
}

MainWindow::~MainWindow() = default;

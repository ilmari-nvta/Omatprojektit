#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedLayout>
#include "minesweeper.h"
#include "mainmenu.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void startgame(bool newgame);
    void newgame(char difficulty);
    void gohome();

private:
    QStackedLayout* layout_;
    MineSweeper* ongoing_;
    MainMenu* menu_;

};
#endif // MAINWINDOW_H

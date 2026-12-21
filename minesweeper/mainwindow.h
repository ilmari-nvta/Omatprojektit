#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedLayout>
#include <QLabel>
#include <QTimer>
#include <QCheckBox>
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
    void newgame(int difficulty);
    void gohome();
    void update_time();
    void stop_game();

private:
    QCheckBox* flag_checkbox_;
    QTimer* timer_;
    QLabel* time_label_;
    int min_;
    int sec_;
    QGridLayout* mainlayout_;
    QStackedLayout* layout_;
    MineSweeper* ongoing_;
    MainMenu* menu_;
};
#endif // MAINWINDOW_H

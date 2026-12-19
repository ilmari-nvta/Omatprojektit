#ifndef MINESWEEPER_H
#define MINESWEEPER_H

#include <QWidget>
#include <unordered_map>
#include <QPushButton>
#include <vector>
#include <QLabel>
#include "minesweeperlogic.h"

const std::unordered_map<char, std::pair<int, int>> BOARD_SIZES = {
    {'e', {9, 9}},
    {'n', {16, 16}},
    {'h', {30, 16}}
};
const std::unordered_map<char, int> BOARD_BOMBS = {
    {'e', 10},
    {'n', 40},
    {'h', 99}
};
const int BTN_SIZE = 30;
const std::unordered_map<int, QString> NUM_COLORS = {
    {0, ""},
    {1, "color: blue;"},
    {2, "color: green;"},
    {3, "color: red;"},
    {4, "color: purple;"},
    {5, "color: darkred;"},
    {6, "color: darkcyan;"},
    {7, "color: black;"},
    {8, "color: grey;"}
};


class MineSweeper : public QWidget
{
    Q_OBJECT
public:
    explicit MineSweeper(QWidget *parent, char difficulty);
    virtual ~MineSweeper() = default;

public slots:
    void opensquare();
    void handlesquare(int x, int y, int num);

private:
    QLabel* lost_screen_;
    std::pair<int,int> size_;
    MineSweeperLogic* logic_;
    std::vector<std::vector<QPushButton*>> squares_;
};

#endif // MINESWEEPER_H

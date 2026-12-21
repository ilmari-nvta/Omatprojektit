#ifndef MINESWEEPER_H
#define MINESWEEPER_H

#include <QWidget>
#include <QPushButton>
#include <vector>
#include <QLabel>
#include "minesweeperlogic.h"

constexpr std::array<std::pair<int, int>, 3> BOARD_SIZES = {{
    {9, 9}, {16, 16}, {30, 16}
}};
constexpr std::array<int, 3> BOARD_BOMBS = {10, 40, 99};
constexpr int BTN_SIZE = 30;
const std::array<QString, 9> NUM_COLORS = {
    "",
    "color: blue;",
    "color: green;",
    "color: red;",
    "color: purple;",
    "color: darkred;",
    "color: darkcyan;",
    "color: black;",
    "color: grey;"
};


class MineSweeper : public QWidget
{
    Q_OBJECT
public:
    explicit MineSweeper(QWidget *parent, int difficulty);
    virtual ~MineSweeper() = default;
    void set_flag_mode(bool done);

public slots:
    void opensquare();
    void handlesquare(int x, int y, int num);
    void set_ending(bool ok);

signals:
    void stop_time();

private:
    bool flag_mode_;
    QPixmap flag_pixmap_;
    QLabel* end_screen_;
    std::pair<int,int> size_;
    MineSweeperLogic* logic_;
    std::vector<std::vector<QPushButton*>> squares_;
};

#endif // MINESWEEPER_H

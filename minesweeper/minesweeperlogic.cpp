#include "minesweeperlogic.h"
#include <random>
#include <algorithm>
#include <numeric>

MineSweeperLogic::MineSweeperLogic(QObject *parent, int size_x, int size_y, int bombs)
    : QObject{parent}, size_x_(size_x), size_y_(size_y)
{
    std::vector<int> mines(size_x*size_y);
    std::iota(mines.begin(), mines.end(), 0);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(mines.begin(), mines.end(), gen);
    mines.resize(bombs);

    for (int i = 0; i < size_x; ++i) {
        squares_.push_back({});
        for (int j = 0; j < size_y; ++j) {
            int num = 0;
            if (std::find(mines.begin(), mines.end(),
                          (i*size_y + j)) != mines.end()) {
                num = -1;
            }
            squares_[i].push_back({num, false});
        }
    }

    for (int i = 0; i < size_x; ++i) {
        for (int j = 0; j < size_y; ++j) {
            if (squares_[i][j].first == -1) {
                add_to_neighbour(i, j);
            }
        }
    }
}

void MineSweeperLogic::make_move(int x, int y)
{
    emit handlesignal(x, y, squares_[x][y].first);
    squares_[x][y].second = true;
    if (squares_[x][y].first == 0) {
        clear_all_empty(x, y);
    }
}

void MineSweeperLogic::add_to_neighbour(int x, int y)
{
    for (int i = x - 1; i <= x + 1; ++i) {
        for (int j = y - 1; j <= y + 1; ++j) {
            if ((i >= 0 && i < size_x_) && (j >= 0 && j < size_y_)) {
                if (!(i == x && j == y) && squares_[i][j].first != -1)
                    squares_[i][j].first += 1;
            }
        }
    }
}

void MineSweeperLogic::clear_all_empty(int x, int y)
{
    for (int i = x - 1; i <= x + 1; ++i) {
        for (int j = y - 1; j <= y + 1; ++j) {
            if ((i >= 0 && i < size_x_) && (j >= 0 && j < size_y_)) {
                if (squares_[i][j].second == false) {
                    make_move(i, j);
                }
            }
        }
    }
}

#include "minesweeperlogic.h"
#include <random>
#include <algorithm>
#include <numeric>

MineSweeperLogic::MineSweeperLogic(QObject *parent, int size_x, int size_y, int bombs)
    : QObject{parent}, mines_(size_x*size_y), size_x_(size_x), size_y_(size_y),
    all_openable_(size_x * size_y - bombs)
{
    std::iota(mines_.begin(), mines_.end(), 0);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(mines_.begin(), mines_.end(), gen);
    mines_.resize(bombs);

    for (int i = 0; i < size_x; ++i) {
        squares_.push_back({});
        for (int j = 0; j < size_y; ++j) {
            int num = 0;
            if (std::find(mines_.begin(), mines_.end(),
                          (i*size_y + j)) != mines_.end()) {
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
    all_openable_ -= 1;
    if (squares_[x][y].first == -1) {
        emit game_end(false);
        reveal();
    } else if (all_openable_ == 0) {
        emit game_end(true);
        reveal();
    }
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

void MineSweeperLogic::reveal()
{
    for (int mine : mines_) {
        emit handlesignal(mine/size_y_, mine%size_y_, -1);
    }
}

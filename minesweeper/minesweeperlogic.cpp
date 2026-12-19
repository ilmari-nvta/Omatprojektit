#include "minesweeperlogic.h"

MineSweeperLogic::MineSweeperLogic(QObject *parent)
    : QObject{parent}
{

}

void MineSweeperLogic::make_move(int x, int y)
{
    emit handlesignal(x, y, 2, false);
}

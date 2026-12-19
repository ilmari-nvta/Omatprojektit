#ifndef MINESWEEPERLOGIC_H
#define MINESWEEPERLOGIC_H

#include <QObject>

class MineSweeperLogic : public QObject
{
    Q_OBJECT
public:
    explicit MineSweeperLogic(QObject *parent = nullptr);
    virtual ~MineSweeperLogic() = default;
    void make_move(int x, int y);

signals:
    void handlesignal(int x, int y, int num, bool bomb);
};

#endif // MINESWEEPERLOGIC_H

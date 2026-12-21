#ifndef MINESWEEPERLOGIC_H
#define MINESWEEPERLOGIC_H

#include <QObject>
#include <vector>

class MineSweeperLogic : public QObject
{
    Q_OBJECT
public:
    explicit MineSweeperLogic(QObject *parent,  int size_x, int size_y, int bombs);
    virtual ~MineSweeperLogic() = default;
    void make_move(int x, int y);

signals:
    void handlesignal(int x, int y, int num);
    void game_end(bool ok);

private:
    std::vector<int> mines_;
    int size_x_;
    int size_y_;
    int all_openable_;
    // Ei pommeja naapurissa = 0
    // Normi 1-8
    // Pommi = -1
    // bool käyty: true, ei käyty: false
    std::vector<std::vector<std::pair<int, bool>>> squares_;

    void add_to_neighbour(int x, int y);
    void clear_all_empty(int x, int y);
    void reveal();
};

#endif // MINESWEEPERLOGIC_H

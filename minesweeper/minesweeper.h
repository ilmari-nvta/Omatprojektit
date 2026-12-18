#ifndef MINESWEEPER_H
#define MINESWEEPER_H

#include <QWidget>

class MineSweeper : public QWidget
{
    Q_OBJECT
public:
    explicit MineSweeper(QWidget *parent, char difficulty);

signals:
};

#endif // MINESWEEPER_H

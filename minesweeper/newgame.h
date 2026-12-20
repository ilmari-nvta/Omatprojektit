#ifndef NEWGAME_H
#define NEWGAME_H

#include <QWidget>

class NewGame : public QWidget
{
    Q_OBJECT
public:
    explicit NewGame(QWidget *parent = nullptr);
    virtual ~NewGame() = default;

signals:
    void game(int difficulty);
    void start();
};

#endif // NEWGAME_H

// Kirjoittaja: Ilmari Niiniviita
// Uuden pelin aloitus, vaikeustason valinta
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
    /**
     * @brief Signaali uuden pelin rakentamiselle.
     * @param difficulty 0 = helppo, 1 = normaali, 2 = vaikea
     */
    void game(int difficulty);
};

#endif // NEWGAME_H

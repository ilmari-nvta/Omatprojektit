// Kirjoittaja: Ilmari Niiniviita
// Pelin logiikka
#ifndef MINESWEEPERLOGIC_H
#define MINESWEEPERLOGIC_H

#include <QObject>
#include <vector>

class MineSweeperLogic : public QObject
{
    Q_OBJECT
public:
    explicit MineSweeperLogic(QObject *parent,
                              int size_x, int size_y, int bombs);
    virtual ~MineSweeperLogic() = default;

    /**
     * @brief Tehdään siirto.
     * @param x, ruudun x koordinaatti
     * @param y, ruudun y koordinaatti
     */
    void make_move(int x, int y);

signals:
    /**
     * @brief Signaali ruudun ulkonäon muuttamiseen.
     * @param x, ruudun x koordinaatti
     * @param y, ruudun y koordinaatti
     * @param num, ruudussa oleva numero -1 = pommi tai 0-9
     */
    void handlesignal(int x, int y, int num);
    /**
     * @brief Pelin päättymissignaali.
     * @param won, true: voitto, false: häviö
     */
    void game_end(bool won);

private:
    // Miinojen indeksit ruudukossa.
    std::vector<int> mines_;
    // Kaikkien avattavien määrä (x * y - pommit).
    int all_openable_;
    // Pelilaudan koot.
    int size_x_;
    int size_y_;

    // std::pair<int, bool>, int = ruudun numero, bool = onko ruutu käyty
    // Ei pommeja naapurissa = 0
    // Numero, kuinka monta pommia naapurissa = 1-8
    // Pommi = -1
    std::vector<std::vector<std::pair<int, bool>>> squares_;

    /**
     * @brief Ruutu on pommi, lisää naapurien numeroihin yhden.
     * @param bomb_x, pommin x koordinaatti
     * @param bomb_y, pommin y koordinaatti
     */
    void add_to_neighbour(int bomb_x, int bomb_y);

    /**
     * @brief Jos avattu ruutu on tyhjä, avataan myös ympärillä olevat tyhjät.
     * @param empty_x, ruudun x koordinaatti
     * @param empty_y, ruudun x koordinaatti
     */
    void clear_next_to_empty(int empty_x, int empty_y);

    /**
     * @brief Paljastaa pommit pelin päättyessä.
     */
    void reveal();
};

#endif // MINESWEEPERLOGIC_H

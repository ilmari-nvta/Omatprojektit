// Kirjoittaja: Ilmari Niiniviita
// Peli-ikkuna
#ifndef MINESWEEPER_H
#define MINESWEEPER_H

#include <QWidget>
#include <QPushButton>
#include <vector>
#include <QLabel>
#include "minesweeperlogic.h"

// Lautojen koot ja pommien määrät 0 = helppo, 1 = normaali, 2 = vaikea.
constexpr std::array<std::pair<int, int>, 3> BOARD_SIZES = {{
    {9, 9}, {16, 16}, {30, 16}
}};
constexpr std::array<int, 3> BOARD_BOMBS = {10, 40, 99};
// Yksittäisen miinaharavaruudun koko.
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
    /**
     * @brief Flagmode päälle tai pois
     * @param on, true: päälle, false: pois
     */
    void set_flag_mode(bool on);

public slots:
    /**
     * @brief Käsittelee painetun ruudun, eli joko flagaa sen tai tekee siirron.
     */
    void opensquare();

    /**
     * @brief Muuttaa ruudun tyylin oikeanlaiseksi painettaessa.
     * @param x, ruudun x koordinaatti
     * @param y, ruudun y koordinaatti
     * @param num, ruudussa oleva numero, -1 = pommi, 0 = tyhjä, 1-8 = pommien
     * määrä naapureissa
     */
    void handlesquare(int x, int y, int num);

    /**
     * @brief Asettaa pelin päätökseensä.
     * @param won, true: voitettiin, false: hävittiin
     */
    void set_ending(bool won);

signals:
    /**
     * @brief Pääikkunalle lähetettävä pelin päättymissignaali.
     */
    void stop_time();

private:
    bool flag_mode_;
    QPixmap flag_pixmap_;
    QLabel* end_screen_;
    // Pelilaudan koko (x, y).
    std::pair<int,int> size_;
    MineSweeperLogic* logic_;
    std::vector<std::vector<QPushButton*>> squares_;
};

#endif // MINESWEEPER_H

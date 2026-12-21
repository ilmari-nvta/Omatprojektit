#include "minesweeperlogic.h"
#include <random>
#include <algorithm>
#include <numeric>

MineSweeperLogic::MineSweeperLogic(QObject *parent, int size_x, int size_y, int bombs)
    : QObject{parent}, mines_(size_x*size_y), all_openable_(size_x * size_y - bombs),
    size_x_(size_x), size_y_(size_y)
{
    // Luodaan satunnaistamalla pommien paikat laudalla.
    // Ruutujen indeksit:
    std::iota(mines_.begin(), mines_.end(), 0);
    std::random_device rd;
    std::mt19937 gen(rd());
    // Sekoitetaan indeksit ja otetaan listan alusta tarvittava määrä pommeja.
    std::shuffle(mines_.begin(), mines_.end(), gen);
    mines_.resize(bombs);

    // Luodaan ruudut:
    for (int x = 0; x < size_x; ++x) {
        squares_.push_back({});
        for (int y = 0; y < size_y; ++y) {
            // Ruudut ovat alussa kaikki nollia.
            int num = 0;
            // Jos pommilistalta löytyy tämä ruutu, merkitään se pommiksi = -1
            if (std::find(mines_.begin(), mines_.end(),
                          (x*size_y + y)) != mines_.end()) {
                num = -1;
            }
            // False = ruutua ei ole käyty läpi.
            squares_[x].push_back({num, false});
        }
    }
    // Muokataan ruutujen numerot oikeiksi:
    for (int x = 0; x < size_x; ++x) {
        for (int y = 0; y < size_y; ++y) {
            if (squares_[x][y].first == -1) {
                add_to_neighbour(x, y);
            }
        }
    }
}

void MineSweeperLogic::make_move(int x, int y)
{
    // Lähetetään signaali ruudun ulkonäön muuttamiseksi.
    emit handlesignal(x, y, squares_[x][y].first);
    // Ruutu on nyt käyty, merkitään.
    squares_[x][y].second = true;
    // Vähennetään käyty myös kaikista avattavista.
    all_openable_ -= 1;
    if (squares_[x][y].first == -1) {
        // Avattiin miinaruutu, peli on hävitty, signaloidaan.
        emit game_end(false);
        reveal();
    } else if (all_openable_ == 0) {
        // Kaikki mahdolliset on nyt avattu, eli peli on voitettu, signaloidaan.
        emit game_end(true);
        reveal();
    }
    // Jos ruutu on tyhjä, avataan myös viereiset.
    if (squares_[x][y].first == 0) {
        clear_next_to_empty(x, y);
    }
}

void MineSweeperLogic::add_to_neighbour(int bomb_x, int bomb_y)
{
    for (int x = bomb_x - 1; x <= bomb_x + 1; ++x) {
        for (int y = bomb_y - 1; y <= bomb_y + 1; ++y) {
            // Tarkistetaan, että ollaan pelilaudan sisällä.
            if ((x >= 0 && x < size_x_) && (y >= 0 && y < size_y_)) {
                // Jos ruutu ei ole pommi, lisätään ruudun numeroon yksi.
                // (tämä mukaanlukee myös (bomb_x, bomb_y) ruudun)
                if (squares_[x][y].first != -1)
                    squares_[x][y].first += 1;
            }
        }
    }
}

void MineSweeperLogic::clear_next_to_empty(int empty_x, int empty_y)
{
    for (int x = empty_x - 1; x <= empty_x + 1; ++x) {
        for (int y = empty_y - 1; y <= empty_y + 1; ++y) {
            // Tarkistetaan, että ollaan pelilaudan sisällä.
            if ((x >= 0 && x < size_x_) && (y >= 0 && y < size_y_)) {
                // Jos ruutussa ei ole vielä käyty, käydään se läpi.
                if (squares_[x][y].second == false) {
                    make_move(x, y);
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

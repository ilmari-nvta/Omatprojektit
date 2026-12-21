// Kirjoittaja: Ilmari Niiniviita
// Minesweeper pelin alkunäyttö, eli "main menu"
#ifndef MAINMENU_H
#define MAINMENU_H

#include <QWidget>
#include <QPushButton>

class MainMenu : public QWidget
{
    Q_OBJECT
public:
    explicit MainMenu(QWidget *parent = nullptr);
    virtual ~MainMenu() = default;

    /**
     * @brief Asettaa menun continue -napin päälle tai pois päältä.
     * @param on, true: päällä, false: pois päältä.
     */
    void enablecontinue(bool on);

signals:
    /**
     * @brief Signaali pelin aloittamiseen.
     * @param newgame, true: uusi peli, false: jatketaan vahnaa.
     */
    void play(bool newgame);

private:
    // Pelin jatkamisnappi.
    QPushButton* continue_;
};

#endif // MAINMENU_H

// Kirjoittaja: Ilmari Niiniviita
// Ohjelman pääikkuna
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedLayout>
#include <QLabel>
#include <QTimer>
#include <QCheckBox>
#include "minesweeper.h"
#include "mainmenu.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    /**
     * @brief Jatkaa tai aloittaa uuden pelin parametrin perusteella.
     * @param newgame, true: uusi peli, false: jatketaan vahnaa.
     */
    void startgame(bool newgame);

    /**
     * @brief Rakennuttaa uuden pelin NewGame -ikkunan lähettämän signaalin
     * perusteella.
     * @param difficulty, 0 = helppo, 1 = normaali, 2 = vaikea
     */
    void newgame(int difficulty);

    /**
     * @brief Kasvattaa kellon aikaa sekunnilla.
     */
    void update_time();

    /**
     * @brief Siirrytään alkunäyttöön.
     */
    void gohome();

    /**
     * @brief Siirrytään pelinäyttöön.
     */
    void gotogame();

    /**
     * @brief Asettaa nykyisen pelin päättyneeksi.
     */
    void stop_game();

private:
    // Flagmode nappi.
    QCheckBox* flag_checkbox_;

    // Kello:
    QTimer* timer_;
    QLabel* time_label_;
    int min_;
    int sec_;

    // Ohjelman eri sivut.
    QStackedLayout* layout_;

    // Tämänhetkinen peli (nullptr jos sellaista ei ole).
    MineSweeper* ongoing_;

    // Ohjelman alkunäyttö.
    MainMenu* menu_;
};
#endif // MAINWINDOW_H

/* Kirjoittaja:
 *  GitHub: ilmari-nvta
 *  Nimi: Ilmari Niiniviita
 *
 * Ohjelman kuvaus:
 *  Ohjelma on klassinen miinaharavapeli varustettuna kolmella eri
 *  vaikeustasolla.
 *
 * Huomioita toteutuksesta:
 *  MainWindow omistaa kellon ja flagmode -checkboxin skaalautuvuussyistä,
 *  vaikka ne sopisivat luonteeltaan paremmin MineSweeperille.
 *
 * LLM:
 *  Olen käyttänyt projektissa apunani Microsoft Copilotia (GPT-6 reasoning).
 *  Olen hyödyntänyt sitä lähinnä syntaksin selvittämiseen, työkalujen
 *  etsimiseen, sekä debuggaamiseen enkä ole generoinut projektiini suoraan
 *  mitään oman oppimiseni vahvistamiseksi.
 */

#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}

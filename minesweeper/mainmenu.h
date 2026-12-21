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
    void enablecontinue(bool done);

signals:
    void play(bool newgame);

private:
    QPushButton* continue_;
};

#endif // MAINMENU_H

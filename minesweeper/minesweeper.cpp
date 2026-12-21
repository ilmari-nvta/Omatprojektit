#include "minesweeper.h"
#include <QGridLayout>

MineSweeper::MineSweeper(QWidget *parent, int difficulty)
    : QWidget{parent}, flag_mode_(false)
{
    // Haetaan vaikeustasoa vastaava koko.
    size_ = BOARD_SIZES.at(difficulty);
    QGridLayout* lout = new QGridLayout(this);
    lout->setSpacing(0);
    setFixedSize(QSize(size_.first*BTN_SIZE, size_.second*BTN_SIZE));
    // Pelin päättymisruutu:
    end_screen_ = new QLabel(this);
    end_screen_->setAlignment(Qt::AlignCenter);
    end_screen_->setFixedSize(this->size());
    // Flag -ikoni:
    flag_pixmap_ = QPixmap(":/images/flag.png");
    logic_ = new MineSweeperLogic(this, size_.first, size_.second,
                                  BOARD_BOMBS.at(difficulty));
    connect(logic_, &MineSweeperLogic::handlesignal,
            this, &MineSweeper::handlesquare);
    connect(logic_, &MineSweeperLogic::game_end,
            this, &MineSweeper::set_ending);
    // Luodaan kaikki ruudut minesweeperiin.
    for (int x = 0; x < size_.first; ++x) {
        squares_.push_back({});
        for (int y = 0; y < size_.second; ++y) {
            QPushButton* button = new QPushButton(this);
            button->setSizePolicy(QSizePolicy::Expanding,
                                  QSizePolicy::Expanding);
            button->setStyleSheet("background-color: green;");
            // addWidget ottaa ensin rivin, eli y:n ja sitten sarakkeen, eli x:n
            lout->addWidget(button, y, x);
            squares_[x].push_back(button);
            // Yhdistetään kaikki napit samaan käsittelijään.
            connect(button, &QPushButton::clicked,
                    this, &MineSweeper::opensquare);
        }
    }
    end_screen_->raise();
    end_screen_->hide();
}

void MineSweeper::set_flag_mode(bool on)
{
    flag_mode_ = on;
}

void MineSweeper::opensquare()
{
    for (int x = 0; x < size_.first; ++x) {
        for (int y = 0; y < size_.second; ++y) {
            if (squares_[x][y] == sender()) {
                // Nyt ollaan painetussa ruudussa (x, y).
                // Katsotaan onko ruutu flagged (onko ruudulla ikoni).
                bool flagged = !squares_[x][y]->icon().isNull();
                if (flag_mode_) {
                    // Flag modessa vain joko lisätään ruutu tai poistetaan se.
                    if (not flagged) {
                        squares_[x][y]->setIcon(flag_pixmap_);
                    } else {
                        squares_[x][y]->setIcon(QIcon());
                    }
                } else {
                    // Jos ruutu ei ole flagged, voidaan tehdä siirto.
                    if (not flagged) {
                        logic_->make_move(x, y);
                    }
                }
            }
        }
    }
}

void MineSweeper::handlesquare(int x, int y, int num)
{
    // Poistetaan mahdollinen flagged tila ruudusta:
    squares_[x][y]->setIcon(QIcon());
    if (num == -1) {
        // Pommi: muunnetaan ruutu punaiseksi.
        squares_[x][y]->setStyleSheet("background-color: indianred;");
    } else {
        // Normaali ruudun avaus:
        squares_[x][y]->setDisabled(true);
        QString style = "background-color: lightgreen;"
                        "font-weight: bold;" + NUM_COLORS.at(num);
        // Ei kirjoiteta nollaruutuihin mitään.
        if (num != 0) {
            squares_[x][y]->setText(QString::number(num));
        }
        squares_[x][y]->setStyleSheet(style);
    }
}

void MineSweeper::set_ending(bool won)
{
    QString stylesheet = "font-size: 50px; "
                         "background-color: rgba(0, 0, 0, 100);";
    if (won) {
        end_screen_->setStyleSheet(stylesheet + "color: lime;");
        end_screen_->setText("You won!");
    } else {
        end_screen_->setStyleSheet(stylesheet + "color: crimson;");
        end_screen_->setText("You lost.");
    }
    emit stop_time();
    end_screen_->show();
}

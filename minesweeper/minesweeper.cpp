#include "minesweeper.h"
#include <QGridLayout>

MineSweeper::MineSweeper(QWidget *parent, char difficulty)
    : QWidget{parent}
{
    size_ = BOARD_SIZES.at(difficulty);

    QGridLayout* lout = new QGridLayout(this);
    lout->setContentsMargins(0, 0, 0, 0);
    setFixedSize(QSize(size_.first*BTN_SIZE, size_.second*BTN_SIZE));
    lost_screen_ = new QLabel("You Lost", this);
    lost_screen_->setStyleSheet("color: red;"
                                "font-size: 50px");
    lost_screen_->setAlignment(Qt::AlignCenter);
    lost_screen_->setFixedSize(this->size());
    lost_screen_->hide();

    logic_ = new MineSweeperLogic(this, size_.first, size_.second, BOARD_BOMBS.at(difficulty));
    connect(logic_, &MineSweeperLogic::handlesignal, this, &MineSweeper::handlesquare);

    for (int i = 0; i < size_.first; ++i) {
        squares_.push_back({});
        for (int j = 0; j < size_.second; ++j) {
            QPushButton* button = new QPushButton(this);
            button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            button->setStyleSheet("background-color: green;");
            lout->addWidget(button, j, i);
            squares_[i].push_back(button);
            connect(button, &QPushButton::clicked, this, &MineSweeper::opensquare);
        }
    }
    lost_screen_->raise();
}

void MineSweeper::opensquare()
{
    for (int i = 0; i < size_.first; ++i) {
        for (int j = 0; j < size_.second; ++j) {
            if (squares_[i][j] == sender()) {
                logic_->make_move(i, j);
            }
        }
    }
}

void MineSweeper::handlesquare(int x, int y, int num)
{
    if (num == -1) {
        squares_[x][y]->setStyleSheet("background-color: red;");
        lost_screen_->show();
    } else {
        squares_[x][y]->setDisabled(true);
        QString style = "background-color: lightgreen; font-weight: bold;" + NUM_COLORS.at(num);
        if (num != 0) {
            squares_[x][y]->setText(QString::number(num));
        }
        squares_[x][y]->setStyleSheet(style);
    }
}

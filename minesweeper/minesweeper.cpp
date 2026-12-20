#include "minesweeper.h"
#include <QGridLayout>

MineSweeper::MineSweeper(QWidget *parent, int difficulty)
    : QWidget{parent}
{
    size_ = BOARD_SIZES.at(difficulty);

    QGridLayout* lout = new QGridLayout(this);
    lout->setSpacing(0);
    setFixedSize(QSize(size_.first*BTN_SIZE, size_.second*BTN_SIZE));
    end_screen_ = new QLabel( this);
    end_screen_->setAlignment(Qt::AlignCenter);
    end_screen_->setFixedSize(this->size());
    end_screen_->hide();

    logic_ = new MineSweeperLogic(this, size_.first, size_.second, BOARD_BOMBS.at(difficulty));
    connect(logic_, &MineSweeperLogic::handlesignal, this, &MineSweeper::handlesquare);
    connect(logic_, &MineSweeperLogic::victory, this, &MineSweeper::set_ending);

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
    end_screen_->raise();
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
        squares_[x][y]->setStyleSheet("background-color: indianred;");
    } else {
        squares_[x][y]->setDisabled(true);
        QString style = "background-color: lightgreen; font-weight: bold;" + NUM_COLORS.at(num);
        if (num != 0) {
            squares_[x][y]->setText(QString::number(num));
        }
        squares_[x][y]->setStyleSheet(style);
    }
}

void MineSweeper::set_ending(bool ok)
{
    QString stylesheet = "font-size: 50px;";
    if (ok) {
        end_screen_->setStyleSheet(stylesheet + "color: green;");
        end_screen_->setText("You won!");
    } else {
        end_screen_->setStyleSheet(stylesheet + "color: firebrick;");
        end_screen_->setText("You lost.");
    }
    emit stop_time();
    end_screen_->show();
}

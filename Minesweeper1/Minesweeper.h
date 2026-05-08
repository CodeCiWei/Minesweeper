#pragma once

#include <QtWidgets/QMainWindow>
#include "MinesweeperModel.h"
#include "MinesweeperView.h"
#include "MinesweeperDelegate.h"
#include "MainButton.h"
#include <QTimer>
#include <QLabel>

class Minesweeper : public QMainWindow
{
    Q_OBJECT

public:
    enum Level {
        Simple,
        Moderate,
        Difficulty
    };
    Minesweeper(QWidget *parent = nullptr);
    ~Minesweeper();

private:
    QWidget* m_center;
    MinesweeperModel* m_model;
    MinesweeperView* m_view;
    MinesweeperDelegate* m_delegate;
    MainButton* m_button;
    QLabel* m_timerLabel;
    QTimer* m_timer;
    int m_elapsedSeconds;
    Level m_level;
    QAction* act_simple;
    QAction* act_moderate;
    QAction* act_difficulty;
    void initUI();
    void setupSignals();
    void adjustToFitSize();
};


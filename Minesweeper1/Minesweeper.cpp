#include "Minesweeper.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QMenuBar>

Minesweeper::Minesweeper(QWidget *parent)
    : QMainWindow(parent)
{
    initUI();
}

Minesweeper::~Minesweeper()
{}

void Minesweeper::initUI()
{

    // 设置菜单栏
    QMenuBar* bar = menuBar();
    QMenu* optionMenu = bar->addMenu("Option");
    act_simple = new QAction("simple", this);
    act_moderate = new QAction("moderate", this);
    act_difficulty = new QAction("difficulty", this);
    optionMenu->addAction(act_simple);
    optionMenu->addAction(act_moderate);
    optionMenu->addAction(act_difficulty);
    
    m_center = new QWidget(this);
    setCentralWidget(m_center);

    // 主按钮和计时显示
    m_button = new MainButton(this);
    m_timerLabel = new QLabel("000", this);
    m_timerLabel->setAlignment(Qt::AlignRight);
    QFont font = m_timerLabel->font();
    font.setBold(true);
    font.setPointSize(14);
    m_timerLabel->setFont(font);
    m_timerLabel->setStyleSheet("color: red;");
    QHBoxLayout* hLayout = new QHBoxLayout();
    hLayout->addStretch(1);
    hLayout->addWidget(m_button, 0);
    hLayout->addWidget(m_timerLabel, 1);
    hLayout->setContentsMargins(0, 0, 0, 0);
    hLayout->setSpacing(0);

    // 定时器
    m_timer = new QTimer(this);
    m_elapsedSeconds = 0;
    m_timer->start(1000);

    // view
    m_model = new MinesweeperModel(9, 9, 10, m_center);
    m_delegate = new MinesweeperDelegate(this);
    m_view = new MinesweeperView(this);
    m_view->setModel(m_model);
    m_view->setItemDelegate(m_delegate);
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->addLayout(hLayout);
    vLayout->addWidget(m_view);
    vLayout->setContentsMargins(0, 0, 0, 0);
    vLayout->setSpacing(0);

    m_center->setLayout(vLayout);
    // 设置信号槽
    setupSignals();
    // 调整view和窗口大小
    adjustToFitSize();
}

void Minesweeper::setupSignals()
{
    connect(m_model, &MinesweeperModel::startGame, this, [this]() {
        m_button->setState(MainButton::Playing);
        m_view->setEnabled(true);

        m_elapsedSeconds = 0;
        m_timerLabel->setText("000");
        m_timer->start(1000);
    });
    connect(m_model, &MinesweeperModel::gameWin, this, [this]() {
        m_button->setState(MainButton::Successed);
        m_view->setEnabled(false);
        m_timer->stop();
    });
    connect(m_model, &MinesweeperModel::gameOver, this, [this]() {
        m_button->setState(MainButton::Failed);
        m_view->setEnabled(false);
        m_timer->stop();
    });
    connect(m_button, &MainButton::clicked, this, [this]() {
        m_model->init();
    });
    connect(act_simple, &QAction::triggered, this, [this]() {
        m_model->configModel(9, 9, 10);
        adjustToFitSize();
    });
    connect(act_moderate, &QAction::triggered, this, [this]() {
        m_model->configModel(15, 15, 30);
        adjustToFitSize();
    });
    connect(act_difficulty, &QAction::triggered, this, [this]() {
        m_model->configModel(30, 30, 100);
        adjustToFitSize();
    });
    connect(m_timer, &QTimer::timeout, this, [this]() {
        ++m_elapsedSeconds;
        m_timerLabel->setText(QString("%1").arg(m_elapsedSeconds, 3, 10, QChar('0')));
    });
}

void Minesweeper::adjustToFitSize()
{
    int w = m_model->columnCount(QModelIndex()) * 20;
    int h = m_model->rowCount(QModelIndex()) * 20 + menuBar()->height();
    m_view->resize(w, h);
    setFixedSize(m_view->width(), m_view->height() + m_button->height());
}



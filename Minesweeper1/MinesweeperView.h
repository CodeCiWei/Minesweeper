#pragma once
#include <QTableView>

class MinesweeperView : public QTableView
{
	Q_OBJECT
public:
	explicit MinesweeperView(QWidget* parent = nullptr);

protected:
	void mousePressEvent(QMouseEvent* ev) override;
};
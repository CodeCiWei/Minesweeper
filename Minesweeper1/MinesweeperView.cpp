#include "MinesweeperView.h"
#include "MinesweeperModel.h"
#include <QMouseEvent>
#include <QHeaderView>

MinesweeperView::MinesweeperView(QWidget* parent)
	:QTableView(parent)
{
	setSelectionMode(NoSelection);
	setEditTriggers(NoEditTriggers);
	horizontalHeader()->hide();
	verticalHeader()->hide();
	horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
	verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
	horizontalHeader()->setDefaultSectionSize(20);
	verticalHeader()->setDefaultSectionSize(20);
	setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	setShowGrid(false);
	setIconSize(QSize(20, 20));
}

void MinesweeperView::mousePressEvent(QMouseEvent* ev)
{
	QModelIndex index = indexAt(ev->pos());
	if (!index.isValid()) return;
	MinesweeperModel* m = qobject_cast<MinesweeperModel*>(model());
	if (!m) return;
	if (ev->button() == Qt::LeftButton)
	{
		m->revealCell(index);
	}
	else if (ev->button() == Qt::RightButton)
	{
		m->toggleFlag(index);
	}
}

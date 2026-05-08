#include "MinesweeperDelegate.h"
#include "MinesweeperModel.h"
#include <QPainter>

MinesweeperDelegate::MinesweeperDelegate(QObject* parent)
	:QStyledItemDelegate(parent)
{
}

void MinesweeperDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
	MinesweeperModel::CellState state = (MinesweeperModel::CellState)index.data(Qt::UserRole).toInt();
	bool hasMine = index.data(Qt::UserRole + 1).toBool();
	int adj = index.data(Qt::UserRole + 2).toInt();

	QColor hiddenColor(200, 200, 200);
	QColor revealedColor(235, 235, 235);
	QColor borderDark(120, 120, 120);
	QColor borderLight(255, 255, 255);

	QRect r = option.rect;

	painter->setRenderHint(QPainter::Antialiasing);
	painter->save();

	if (state == MinesweeperModel::Hidden)
	{
		painter->fillRect(r, hiddenColor);

		painter->setPen(borderLight);
		painter->drawLine(r.topLeft(), r.topRight());
		painter->drawLine(r.topLeft(), r.bottomLeft());

		painter->setPen(borderDark);
		painter->drawLine(r.topRight(), r.bottomRight());
		painter->drawLine(r.bottomLeft(), r.bottomRight());
	}
	else if (state == MinesweeperModel::Revealed)
	{
		painter->fillRect(r, revealedColor);
		painter->setPen(Qt::gray);
		painter->drawRect(r.adjusted(0, 0, -1, -1));
	}
	else if (state == MinesweeperModel::Flagged)
	{
		painter->fillRect(r, hiddenColor);
		painter->drawPixmap(r, QPixmap(":/icons/flag.png"));
	}
	painter->restore();

	// draw mine
	if (state == MinesweeperModel::Revealed && hasMine)
	{
		painter->drawPixmap(r, QPixmap(":/icons/mine.png"));
	}

	// draw number
	if (state == MinesweeperModel::Revealed && adj > 0)
	{
		static const QColor numberColor[9] = {
			Qt::transparent,
			QColor(0,0,255),   //1
			QColor(0,128,0),   //2
			QColor(255,0,0),   //3
			QColor(0,0,128),   //4
			QColor(128,0,0),   //5
			QColor(0,128,128), //6
			QColor(0,0,0),     //7
			QColor(128,128,128)//8
		};

		painter->setPen(numberColor[adj]);
		painter->drawText(r, Qt::AlignCenter, QString::number(adj));
	}
	painter->restore();
}

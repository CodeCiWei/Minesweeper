#pragma once
#include <QStyledItemDelegate>

class MinesweeperDelegate : public QStyledItemDelegate
{
	Q_OBJECT
public:
	explicit MinesweeperDelegate(QObject* parent = nullptr);

	void paint(QPainter* painter,
		const QStyleOptionViewItem& option,
		const QModelIndex& index) const override;
};
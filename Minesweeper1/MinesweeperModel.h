#pragma once
#include <QAbstractTableModel>
class MinesweeperModel : public QAbstractTableModel
{
	Q_OBJECT
public:
	enum CellState {
		Hidden,
		Revealed,
		Flagged
	};
	struct Cell {
		bool hasMine; // 是否有地雷
		int adjacentMines; // 周围地雷数
		CellState state;
	};
	explicit MinesweeperModel(int rows, int columns, int mines = 10, QObject *parent = nullptr);
	void configModel(int rows, int columns, int mines);
	void init();
	void revealCell(const QModelIndex& index); // 展开单元格
	void toggleFlag(const QModelIndex& index); // 切换旗帜状态
	
	int rowCount(const QModelIndex& parent = QModelIndex()) const override;
	int columnCount(const QModelIndex& parent = QModelIndex()) const override;
	QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
	Qt::ItemFlags flags(const QModelIndex& index) const override;
	
signals:
	void gameWin();
	void gameOver();
	void startGame();
private:
	QVector<QVector<Cell>> m_grid;
	int m_rows; // 行数
	int m_columns; // 列数
	int m_mines; // 地雷数
	int m_revealedCount; // 排雷数

	void placeMines();
};
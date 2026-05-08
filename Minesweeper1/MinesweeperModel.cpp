#include "MinesweeperModel.h"
#include <QRandomGenerator>
#include <algorithm>

MinesweeperModel::MinesweeperModel(int rows, int columns, int mines, QObject* parent)
	:QAbstractTableModel(parent), m_rows(rows), m_columns(columns), m_mines(mines)
{
	init();
}

void MinesweeperModel::configModel(int rows, int columns, int mines)
{
	beginResetModel();
	m_rows = rows;
	m_columns = columns;
	m_mines = mines;
	init();
	endResetModel();
}

void MinesweeperModel::init()
{
	m_revealedCount = 0;
	// 初始化网格大小
	m_grid.resize(m_rows);
	for (QVector<Cell>& row : m_grid)
	{
		row.resize(m_columns);
	}
	// 初始化所有格子
	for (QVector<Cell>& row : m_grid)
	{
		for (Cell& cell : row)
		{
			cell.hasMine = false;
			cell.adjacentMines = 0;
			cell.state = Hidden;
		}
	}

	// 随机放置地雷
	placeMines();

	//计算周围雷数
	for (int r = 0; r < m_rows; ++r)
	{
		for (int c = 0; c < m_columns; ++c)
		{
			if (m_grid[r][c].hasMine) continue;

			int count = 0;
			for (int dr = -1; dr <= 1; ++dr)
			{
				for (int dc = -1; dc <= 1; ++dc)
				{
					if (dr == 0 && dc == 0) continue;

					int nr = r + dr;
					int nc = c + dc;

					if (nr >= 0 && nr < m_rows &&
						nc >= 0 && nc < m_columns &&
						m_grid[nr][nc].hasMine)
					{
						++count;
					}
				}
			}
			m_grid[r][c].adjacentMines = count;
		}
	}

	emit dataChanged(createIndex(0, 0), createIndex(m_rows - 1, m_columns - 1));
	emit startGame();
}

void MinesweeperModel::revealCell(const QModelIndex& index)
{
	if (!index.isValid()) return;

	Cell &cell = m_grid[index.row()][index.column()];

	if (cell.state == Revealed || cell.state == Flagged)
	{
		return;
	}

	cell.state = Revealed;
	emit dataChanged(index, index);

	if (cell.hasMine)
	{
		emit gameOver();
		return;
	}
	else
	{
		m_revealedCount += 1;
	}

	
	// 没有数字，递归展开8邻域
	if (cell.adjacentMines == 0)
	{
		int r = index.row();
		int c = index.column();
		for (int dr = -1; dr <= 1; ++dr)
		{
			for (int dc = -1; dc <= 1; ++dc)
			{
				if (dr == 0 && dc == 0) continue;
				int nr = r + dr;
				int nc = c + dc;
				if (nr >= 0 && nr < m_rows &&
					nc >= 0 && nc < m_columns)
				{
					QModelIndex neighbor = createIndex(r + dr, c + dc);
					revealCell(neighbor);
				}
			}
		}
	}

	// 判断是否胜利
	if (m_revealedCount + m_mines == m_rows * m_columns)
	{
		emit gameWin();
		// 将剩余未展开的Cell插上旗帜
		for (int r = 0; r < m_rows; ++r)
		{
			for (int c = 0; c < m_columns; ++c)
			{
				if (m_grid[r][c].state == Hidden)
				{
					m_grid[r][c].state = Flagged;
				}
			}
		}
		emit dataChanged(createIndex(0, 0), createIndex(m_rows - 1, m_columns - 1));
	}
}

void MinesweeperModel::toggleFlag(const QModelIndex& index)
{
	if (!index.isValid()) return;
	Cell &cell = m_grid[index.row()][index.column()];
	if (cell.state == Revealed) return;
	if (cell.state == Hidden)
	{
		cell.state = Flagged;
	}
	else if (cell.state == Flagged)
	{
		cell.state = Hidden;
	}
	emit dataChanged(index, index);
}

int MinesweeperModel::rowCount(const QModelIndex& parent) const
{
	return m_rows;
}

int MinesweeperModel::columnCount(const QModelIndex& parent) const
{
	return m_columns;
}

QVariant MinesweeperModel::data(const QModelIndex& index, int role) const
{
	if (!index.isValid()) return QVariant();


	const Cell &cell = m_grid[index.row()][index.column()];
	if (role == Qt::UserRole)
	{
		return cell.state;	
	}
	else if (role == Qt::UserRole + 1)
	{
		return cell.hasMine;
	}
	else if (role == Qt::UserRole + 2)
	{
		return cell.adjacentMines;
	}
	return QVariant();
}

Qt::ItemFlags MinesweeperModel::flags(const QModelIndex& index) const
{
	if (!index.isValid()) return Qt::NoItemFlags;
	// 可选中、可响应鼠标事件，但不支持编辑
	return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

void MinesweeperModel::placeMines()
{
	QVector<QPair<int, int>> cells;
	for (int r = 0; r < m_rows; ++r)
	{
		for (int c = 0; c < m_columns; ++c)
		{
			cells.append({r, c});
		}
	}
	// 随机排列
	std::shuffle(cells.begin(), cells.end(), *QRandomGenerator::global());
	// 放置地雷
	for (int i = 0; i < m_mines; ++i)
	{
		auto [r,c] = cells[i];
		m_grid[r][c].hasMine = true;
	}
}

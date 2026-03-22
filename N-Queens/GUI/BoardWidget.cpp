#include "BoardWidget.h"

#include <QPainter>

BoardWidget::BoardWidget(QWidget* parent) : QWidget(parent), m_queenPixmap(QPixmap("crown.png")) {
	ClearBoard(4);
}

void BoardWidget::SetBoard(const Board& board) {
	m_board = board;
	update();
}

void BoardWidget::ClearBoard(int numQueens) {
	m_board.assign(numQueens, std::vector<bool>(numQueens, false));
	update();
}

void BoardWidget::paintEvent(QPaintEvent* event) {
	if (m_board.empty())
		return;

	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing);

	int cellSize = std::min(width(), height()) / m_board.size();
	int offsetX = (width() - cellSize * m_board.size()) / 2;
	int offsetY = (height() - cellSize * m_board.size()) / 2;

	for (int row = 0; row < m_board.size(); row++) {
		for (int column = 0; column < m_board.size(); column++) {
			QRect cellRect(offsetX + column * cellSize, offsetY + row * cellSize, cellSize, cellSize);

			bool isLight = (row + column) % 2 == 0;
			painter.fillRect(cellRect, isLight ? QColor(240, 217, 181) : QColor(181, 136, 99));

			painter.setPen(QPen(Qt::black, 1));
			painter.drawRect(cellRect);

			if (m_board[row][column]) {
				int margin = cellSize / 5;
				QRect queenRect = cellRect.adjusted(margin, margin, -margin, -margin);
				painter.drawPixmap(queenRect, m_queenPixmap);
			}
		}
	}
}

#pragma once

#include <QWidget>
#include <QPixmap>

#include "SatTypes.h"

class BoardWidget : public QWidget {
	Q_OBJECT

public:
	explicit BoardWidget(QWidget* parent = nullptr);
	void SetBoard(const Board& board);
	void ClearBoard(int numQueens);

protected:
	void paintEvent(QPaintEvent* event) override;

private:
	Board m_board;
	QPixmap m_queenPixmap;
};


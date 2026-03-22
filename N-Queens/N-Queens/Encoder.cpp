#include "Encoder.h"

Encoder::Encoder(int numQueens) : m_numQueens(numQueens) {}

CNF Encoder::Encode() {
	CNF cnf;

	AddRowConstraints(cnf);
	AddColumnConstraints(cnf);
	AddPrincipalDiagonalConstraints(cnf);
	AddSecondaryDiagonalConstraints(cnf);

	return cnf;
}

int Encoder::GetCellId(int row, int column) const {
	return row * m_numQueens + column + 1;
}

void Encoder::AddRowConstraints(CNF& cnf) {
	for (int row = 0; row < m_numQueens; row++) {
		Clause atLeastOneClause(m_numQueens);
		for (int column = 0; column < m_numQueens; column++)
			atLeastOneClause[column] = GetCellId(row, column);
		cnf.push_back(atLeastOneClause);
		
		for (int column1 = 0; column1 < m_numQueens; column1++) {
			for (int column2 = column1 + 1; column2 < m_numQueens; column2++) {
				cnf.push_back({ -GetCellId(row, column1), -GetCellId(row, column2)});
			}
		}
	}
}

void Encoder::AddColumnConstraints(CNF& cnf) {
	for (int column = 0; column < m_numQueens; column++) {
		Clause atLeastOneClause(m_numQueens);
		for (int row = 0; row < m_numQueens; row++)
			atLeastOneClause[row] = GetCellId(row, column);
		cnf.push_back(atLeastOneClause);

		for (int row1 = 0; row1 < m_numQueens; row1++) {
			for (int row2 = row1 + 1; row2 < m_numQueens; row2++) {
				cnf.push_back({ -GetCellId(row1, column), -GetCellId(row2, column) });
			}
		}
	}
}

void Encoder::AddPrincipalDiagonalConstraints(CNF& cnf) {
	for (int row1 = 0; row1 < m_numQueens; row1++)
		for (int column1 = 0; column1 < m_numQueens; column1++)
			for (int row2 = row1 + 1; row2 < m_numQueens; row2++)
				for (int column2 = column1 + 1; column2 < m_numQueens; column2++)
					if ((row1 - column1) == (row2 - column2))
						cnf.push_back({ -GetCellId(row1, column1), -GetCellId(row2, column2) });
}

void Encoder::AddSecondaryDiagonalConstraints(CNF& cnf) {
	for (int row1 = 0; row1 < m_numQueens; row1++)
		for (int column1 = 0; column1 < m_numQueens; column1++)
			for (int row2 = row1 + 1; row2 < m_numQueens; row2++)
				for (int column2 = 0; column2 < column1; column2++)
					if ((row1 + column1) == (row2 + column2))
						cnf.push_back({ -GetCellId(row1, column1), -GetCellId(row2, column2) });
}
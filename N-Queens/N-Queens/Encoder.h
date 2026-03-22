#pragma once

#include "SatTypes.h"

class Encoder {
public:
	Encoder(int numQueens);
	
	CNF Encode();
	int GetCellId(int row, int column) const;

private:
	void AddRowConstraints(CNF& cnf);
	void AddColumnConstraints(CNF& cnf);
	void AddPrincipalDiagonalConstraints(CNF& cnf);
	void AddSecondaryDiagonalConstraints(CNF& cnf);

private:
	int m_numQueens;
};


#include "DimacsWriter.h"

#include <fstream>

void DimacsWriter::Write(int numVariables, const CNF& cnf, const std::string& fileName) {
	std::ofstream file(fileName);

	file << "p cnf " << numVariables << " " << cnf.size() << std::endl;

	for (int i = 0; i < cnf.size(); i++) {
		for (int j = 0; j < cnf[i].size(); j++)
			file << cnf[i][j] << " ";
		file << 0 << std::endl;
	}

	file.close();
}

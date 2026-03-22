#pragma once

#include <string>
#include "SatTypes.h"

class DimacsWriter {
public:
	DimacsWriter() = delete;

	static void Write(int numVariables, const CNF& cnf, const std::string& fileName);
};

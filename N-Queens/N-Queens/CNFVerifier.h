#pragma once

#include "SatTypes.h"

class CNFVerifier {
public:
	CNFVerifier() = delete;

	static bool Verify(const CNF& cnf, const Model& model, int numVariables);
};

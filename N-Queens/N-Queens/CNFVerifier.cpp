#include "CNFVerifier.h"

#include <unordered_set>

bool CNFVerifier::Verify(const CNF& cnf, const Model& model, int numVariables) {
	if (model.size() != numVariables)
		return false;
	
	std::unordered_set<int> trueLiterals(model.begin(), model.end());

	for (const Clause& clause: cnf) {
		bool clauseIsTrue = false;
		
		for (int literal : clause) {
			if (trueLiterals.count(literal)) {
				clauseIsTrue = true;
				break;
			}
		}

		if (!clauseIsTrue)
			return false;
	}

	return true;
}
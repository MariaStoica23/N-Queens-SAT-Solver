#pragma once
#include "SatTypes.h"
#include <string>

struct SolverResult {
    bool isSat;
    Model model;
};

class SATSolver {
public:
    SATSolver() = delete;
    static SolverResult Solve(const std::string& dimacsFile);
};
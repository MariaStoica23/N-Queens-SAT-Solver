#include "SATSolver.h"

#include <fstream>
#include <cstdlib>

SolverResult SATSolver::Solve(const std::string& dimacsFile) {
    std::string outputFile = "solver_output.txt";

    std::string command = "minisat " + dimacsFile + " " + outputFile + " > nul 2>&1";
    system(command.c_str());

    std::ifstream file(outputFile);
    std::string result;
    file >> result;

    if (result == "UNSAT" || result == "UNSATISFIABLE")
        return { false, {} };

    Model model;
    int literal;
    while (file >> literal && literal != 0)
        model.push_back(literal);

    return { true, model };
}
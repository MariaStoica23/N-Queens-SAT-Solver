#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>

#include "Encoder.h"
#include "DimacsWriter.h"
#include "SATSolver.h"
#include "Decoder.h"
#include "CNFVerifier.h"

void PrintSeparator() {
    std::cout << "------------------------------------------\n";
}

void PrintSection(const std::string& title) {
    std::cout << "\n";
    PrintSeparator();
    std::cout << title << "\n";
    PrintSeparator();
}

void PrintBoard(const Board& board) {
    int n = board.size();
    std::string separator = "+";
    for (int i = 0; i < n; i++)
        separator += "---+";

    for (int row = 0; row < n; row++) {
        std::cout << separator << "\n";
        std::cout << "|";
        for (int col = 0; col < n; col++)
            std::cout << (board[row][col] ? " Q |" : "   |");
        std::cout << "\n";
    }
    std::cout << separator << "\n";
}

void PrintModel(const Model& model, int n) {
    std::cout << "Model:";
    for (int i = 0; i < (int)model.size(); i++) {
        std::cout << std::setw(4) << model[i];
        if ((i + 1) % n == 0 && i + 1 < (int)model.size())
            std::cout << "\n      ";
    }
    std::cout << "\n";
}

void PrintDecoding(const Model& model, int n) {
    for (int literal : model) {
        if (literal > 0) {
            int row = (literal - 1) / n + 1;
            int col = (literal - 1) % n + 1;
            std::cout << "  Variable " << std::setw(2) << literal << "  -> Queen at (row " << row << ", col " << col << ")\n";
        }
    }
}

void SolveForN(int n) {
    PrintSection("ENCODE");
    Encoder encoder(n);
    CNF cnf = encoder.Encode();
    std::cout << "Generating CNF... OK\n";
    std::cout << "  Variables : " << n * n << "\n";
    std::cout << "  Clauses   : " << cnf.size() << "\n";
    std::string fileName = "nqueens_" + std::to_string(n) + ".cnf";
    DimacsWriter::Write(n * n, cnf, fileName);
    std::cout << "Writing DIMACS file... OK -> " << fileName << "\n";

    PrintSection("SOLVE");
    SolverResult result = SATSolver::Solve(fileName);
    std::cout << "Running SAT solver... OK\n";
    if (!result.isSat) {
        std::cout << "Result: UNSAT - no solution exists for N=" << n << "\n";
        std::cout << "==========================================\n";
        return;
    }
    std::cout << "Result: SAT\n";
    PrintModel(result.model, n);

    PrintSection("DECODE");
    PrintDecoding(result.model, n);

    PrintSection("VERIFY");
    std::cout << "Checking model against CNF... ";
    if (!CNFVerifier::Verify(cnf, result.model, n * n)) {
        std::cout << "FAILED - model does not satisfy the CNF!\n";
        std::cout << "==========================================\n";
        return;
    }
    std::cout << "OK\n";
    Board board = Decoder::Decode(result.model, n);
    std::cout << "Board (N=" << n << "):\n";
    PrintBoard(board);
    std::cout << "==========================================\n";
}

void Run() {
    while (true) {
        std::cout << "  === N-Queens SAT Solver ===\n\n";

        int n = 0;
        std::cout << "Enter the number of queens: ";
        while (!(std::cin >> n) || n <= 0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a positive integer: ";
        }
        std::cin.ignore();

        SolveForN(n);

        std::cout << "\nPress Enter to test for another number of queens...\n\n";
        std::cin.get();
        system("CLS");
    }
}

int main() {
    Run();
    return 0;
}
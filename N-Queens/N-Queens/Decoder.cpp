#include "Decoder.h"

Board Decoder::Decode(const Model& model, int numQueens) {
	Board board(numQueens, std::vector<bool>(numQueens, false));

	for (int i = 0; i < model.size(); i++) {
		if (model[i] > 0) {
			int row = (model[i] - 1) / numQueens;
			int column = (model[i] - 1) % numQueens;
			board[row][column] = true;
		}
	}

	return board;
}

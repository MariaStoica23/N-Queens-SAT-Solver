#pragma once

#include "SatTypes.h"

class Decoder {
public:
	Decoder() = delete;

	static Board Decode(const Model& model, int numQueens);
};

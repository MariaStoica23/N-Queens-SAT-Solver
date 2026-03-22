#pragma once

#include <vector>

using Clause = std::vector<int>;
using CNF    = std::vector<Clause>;
using Model  = std::vector<int>;
using Board  = std::vector<std::vector<bool>>;
#pragma once

#include "ChessEngine.h"
#include "../chess.h"

class Board;

class v1_RandomMoves : public ChessEngine {
private:
public:
    Move get_best_engine_move(Board* board) override;
};
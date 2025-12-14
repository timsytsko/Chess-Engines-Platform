#pragma once
#include "../ChessTools.h"

class Board;

class ChessEngine {
protected:
public:
    virtual Move get_best_engine_move(Board* board);
    virtual ~ChessEngine() = default;
};
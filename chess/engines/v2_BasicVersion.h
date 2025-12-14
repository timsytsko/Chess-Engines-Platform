#pragma once

#include "ChessEngine.h"
#include "../chess.h"

class Board;

class v2_BasicVersion : public ChessEngine {
private:
    int INF = 1e9;
    int INIT_DEPTH = 2;
    std::map<Piece, int> PIECE_VALUE = {
        {PIECE::pawn, 100},
        {PIECE::knight, 300},
        {PIECE::bishop, 320},
        {PIECE::rook, 500},
        {PIECE::queen, 900},
        {PIECE::king, 400},
    };

    int search(Board* board, int depth, int alpha, int beta);

    int evaluate_position(Board* board);
public:
    Move get_best_engine_move(Board* board) override;
};
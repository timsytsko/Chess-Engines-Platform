#include "v1_RandomMoves.h"

Move v1_RandomMoves::get_best_engine_move(Board* board) {
    auto lm = board->get_legal_moves();

    return lm[rand() % lm.size()];
}
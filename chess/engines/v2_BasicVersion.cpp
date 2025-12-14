#include "v2_BasicVersion.h"

int v2_BasicVersion::evaluate_position(Board* board) {
    if (board->is_stalemate()) return 0;
    if (board->is_checkmate()) return -INF;
    int res = 0;
    for (int i = 0; i < 64; i++) {
        if (board->board[i] == 0) continue;
        int color = board->board[i] & (COLOR::black | COLOR::white);
        if (color == board->move_color) {
            res += PIECE_VALUE[board->board[i] ^ color];
        } else {
            res -= PIECE_VALUE[board->board[i] ^ color];
        }
    }
    return res;
}

int get_move_rank(Board* board, Move& move) {
    if (board->board[move.finish_square] != 0) {
        return 1;
    }
    return 0;
}

bool cmp(std::pair<Move, int> a, std::pair<Move, int> b) {
    return a.second > b.second;
}

vector<Move> sort_moves(Board* board, std::vector<Move>& moves) {
    vector<std::pair<Move, int>> x(moves.size());
    for (int i = 0; i < moves.size(); i++) x[i] = {moves[i], get_move_rank(board, moves[i])};
    sort(x.begin(), x.end(), cmp);
    vector<Move> res(x.size());
    for (int i = 0; i < x.size(); i++) {
        res[i] = x[i].first;
    }
    return res;
}

int v2_BasicVersion::search(Board* board, int depth, int alpha, int beta) {
    if (depth == 0) return evaluate_position(board);

    int res = -INF;
    auto lm = board->get_legal_moves();
    lm = sort_moves(board, lm);
    for (Move move : lm) {
        board->push_move(move);
        int score = -search(board, depth - 1, -beta, -alpha);
        board->pop_move();

        res = std::max(res, score);
        alpha = std::max(alpha, res);

        if (alpha >= beta) break;
    }

    return res;
}


Move v2_BasicVersion::get_best_engine_move(Board* board) {
    auto lm = board->get_legal_moves();
    lm = sort_moves(board, lm);

    int res = -INF;
    Move ans_move;

    for (Move move : lm) {
        board->push_move(move);
        int cur = -search(board, INIT_DEPTH, -INF, INF);
        if (cur >= res) {
            res = cur;
            ans_move = move;
        }
        board->pop_move();
    }

    return ans_move;
}
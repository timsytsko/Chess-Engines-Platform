#pragma once

#include "engines/ChessEngine.h"
#include "engines/v1_RandomMoves.h"
#include "engines/v2_BasicVersion.h"

#include <emscripten/bind.h>

class Board {
public:
    void test();
    void make_best_engine_move();
    char get_piece_char_at(int x, int y);
    string get_str();
    string get_fen_pos();
    void set_position_from_fen(string fen_str);
    void push_move(Move move);
    void pop_move();
    bool try_push_move(string move_str);
    vector<Move> generate_king_moves(int i);
    vector<Move> generate_pawn_moves(int i);
    vector<Move> generate_knight_moves(int i);
    vector<Move> generate_sliding_piece_moves(int i);
    vector<Move> genereate_pseudo_legal_moves();
    bool is_attacked(int i, vector<Move>& pseudo_legal_moves);
    emscripten::val get_legal_target_squares_by_start_square(int i);
    vector<Move> get_legal_moves();
    bool is_stalemate();
    bool is_checkmate();
    ll count_moves(int depth);
    Board(string fen_str);
    
    Piece board[64];
    int move_color = 0;
    vector<bool> can_white_castle_kingside = {false};
    vector<bool> can_white_castle_queenside = {false};
    vector<bool> can_black_castle_kingside = {false};
    vector<bool> can_black_castle_queenside = {false};
    vector<vector<Square>> en_passant_targets = {{}};
    vector<int> halfmoves_since_capture_or_pawn_move_count = {0};
    int fullmove_count = 0;
    
    vector<Move> moves;
    ChessEngine* engine;
};

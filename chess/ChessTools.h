#pragma once
#include <iostream>
#include <ctype.h>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <chrono>

using ll = long long;

using std::string;
using std::vector;
using std::cout;

using Piece = int;
using Square = int;

enum COLOR {
    black = 1024,
    white = 2048,
};

enum PIECE {
    pawn = 1,
    knight = 2,
    bishop = 3,
    rook = 4,
    queen = 5,
    king = 6,
};

struct Move {
    Square start_square = 0;
    Square finish_square = 0;
    int castling_type = 0; // 0 - no castle, 1 - short castle, 2 - long castle
    Piece piece_taken = 0;
    Piece piece_promoting_to = 0;
    int move_color = 0;
    bool is_en_passant = false;
    bool operator==(const Move& other);
};


vector<string> split(string s, char sep);

bool includes(string s, char c);
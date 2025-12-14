#include "ChessTools.h"

bool Move::operator==(const Move& other) {
    return start_square == other.start_square && finish_square == other.finish_square && castling_type == other.castling_type &&
    piece_taken == other.piece_taken && piece_promoting_to == other.piece_promoting_to && move_color == other.move_color && is_en_passant == other.is_en_passant;
}

vector<string> split(string s, char sep) {
    vector<string> res;
    string cur;
    for (char c : s) {
        if (c == sep) {
            res.push_back(cur);
            cur = "";
        } else {
            cur.push_back(c);
        }
    }
    if (cur != "") res.push_back(cur);
    return res;
}

bool includes(string s, char c) {
    for (char x : s) if (x == c) return true;
    return false;
}
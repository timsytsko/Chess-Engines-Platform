#include "chess.h"

void Board::test() {
    cout << "Chess engine is working" << std::endl;
}

void Board::make_best_engine_move() {
    auto lm = get_legal_moves();
    if (lm.size() == 0) return;

    auto start_time = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    Move best_engine_move = engine->get_best_engine_move(this);

    auto finish_time = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    cout << "Computer played: " << best_engine_move.start_square << " to " << best_engine_move.finish_square << " in " << finish_time - start_time << " ms" << std::endl; 
    push_move(best_engine_move);
}

char Board::get_piece_char_at(int x, int y) {
    Piece piece = board[x * 8 + y];
    if (piece & COLOR::white) {
        int piece_type = piece ^ COLOR::white;
        if (piece_type == PIECE::pawn) return 'P';
        else if (piece_type == PIECE::knight) return 'N';
        else if (piece_type == PIECE::bishop) return 'B';
        else if (piece_type == PIECE::rook) return 'R';
        else if (piece_type == PIECE::queen) return 'Q';
        else if (piece_type == PIECE::king) return 'K';
    } else {
        int piece_type = piece ^ COLOR::black;
        if (piece_type == PIECE::pawn) return 'p';
        else if (piece_type == PIECE::knight) return 'n';
        else if (piece_type == PIECE::bishop) return 'b';
        else if (piece_type == PIECE::rook) return 'r';
        else if (piece_type == PIECE::queen) return 'q';
        else if (piece_type == PIECE::king) return 'k';
    }
    return '.';
}

string Board::get_str() {
    string res;
    for (int i = 0; i < 64; i++) {
        res.push_back(get_piece_char_at(i / 8, i % 8));
        if (i % 8 == 7) {
            res.push_back('\n');
        } else {
            res.push_back(' ');
        }
    }
    return res;
}

string Board::get_fen_pos() {
    string res;
    int empty = 0;
    for (int i = 0; i < 64; i++) {
        char c = get_piece_char_at(i / 8, i % 8);
        if (c == '.') {
            empty++;
        } else {
            if (empty > 0) res.push_back('0' + empty);
            empty = 0;
            res.push_back(c);
        }
        if (i % 8 == 7) {
            if (empty > 0) res.push_back('0' + empty);
            res.push_back('/');
            empty = 0;
        }
    }
    if (empty > 0) res.push_back(empty);
    return res;
}

void Board::set_position_from_fen(string fen_str) {
    for (int i = 0; i < 64; i++) board[i] = 0;

    vector<string> fen = split(fen_str, ' ');

    int x = 0, y = 0;
    for (char c : fen[0]) {
        if (c == '/') {
            x++;
            y = 0;
        } else if (isdigit(c)) {
            y += (c - '0');
        } else {
            int i = x * 8 + y;
            if (c == 'p') board[i] = PIECE::pawn | COLOR::black;
            else if (c == 'n') board[i] = PIECE::knight | COLOR::black;
            else if (c == 'b') board[i] = PIECE::bishop | COLOR::black;
            else if (c == 'r') board[i] = PIECE::rook | COLOR::black;
            else if (c == 'q') board[i] = PIECE::queen | COLOR::black;
            else if (c == 'k') board[i] = PIECE::king | COLOR::black;
            else if (c == 'P') board[i] = PIECE::pawn | COLOR::white;
            else if (c == 'N') board[i] = PIECE::knight | COLOR::white;
            else if (c == 'B') board[i] = PIECE::bishop | COLOR::white;
            else if (c == 'R') board[i] = PIECE::rook | COLOR::white;
            else if (c == 'Q') board[i] = PIECE::queen | COLOR::white;
            else if (c == 'K') board[i] = PIECE::king | COLOR::white;
            y++;
        }
    }

    move_color = fen[1] == "w" ? COLOR::white : COLOR::black;

    can_white_castle_kingside = {includes(fen[2], 'K')};
    can_white_castle_queenside = {includes(fen[2], 'Q')};
    can_black_castle_kingside = {includes(fen[2], 'k')};
    can_black_castle_queenside = {includes(fen[2], 'q')};

    if (fen[3] == "-") {
        en_passant_targets = {{}};
    } else {
        int x = fen[3][0] - 'a';
        int y = fen[3][1] - '1';
        en_passant_targets = {{x * 8 + y}};
    }

    halfmoves_since_capture_or_pawn_move_count = {std::stoi(fen[4])};

    fullmove_count = std::stoi(fen[5]);
}

void Board::push_move(Move move) {
    can_white_castle_kingside.push_back(can_white_castle_kingside.back());
    can_white_castle_queenside.push_back(can_white_castle_queenside.back());
    can_black_castle_kingside.push_back(can_black_castle_kingside.back());
    can_black_castle_queenside.push_back(can_black_castle_queenside.back());
    en_passant_targets.push_back({});
    halfmoves_since_capture_or_pawn_move_count.push_back(halfmoves_since_capture_or_pawn_move_count.back());

    halfmoves_since_capture_or_pawn_move_count.back()++;
    if (move_color == COLOR::black) fullmove_count++;

    if (move.castling_type == -1) {
        moves.push_back(move);
        move_color = move_color == COLOR::white ? COLOR::black : COLOR::white;
        return;
    }

    Piece piece = board[move.start_square];
    if (move.castling_type == 1) {
        if (move_color == COLOR::white) {
            board[63] = 0;
            board[62] = PIECE::king | COLOR::white;
            board[61] = PIECE::rook | COLOR::white;
            board[60] = 0;
            can_white_castle_kingside.back() = false;
            can_white_castle_queenside.back() = false;
        } else {
            board[7] = 0;
            board[6] = PIECE::king | COLOR::black;
            board[5] = PIECE::rook | COLOR::black;
            board[4] = 0;
            can_black_castle_kingside.back() = false;
            can_black_castle_queenside.back() = false;
        }
    } else if (move.castling_type == 2) {
        if (move_color == COLOR::white) {
            board[56] = 0;
            board[58] = PIECE::king | COLOR::white;
            board[59] = PIECE::rook | COLOR::white;
            board[60] = 0;
            can_white_castle_kingside.back() = false;
            can_white_castle_queenside.back() = false;
        } else {
            board[0] = 0;
            board[2] = PIECE::king | COLOR::black;
            board[3] = PIECE::rook | COLOR::black;
            board[4] = 0;
            can_black_castle_kingside.back() = false;
            can_black_castle_queenside.back() = false;
        }
    } else {
        if (board[move.finish_square] != 0) halfmoves_since_capture_or_pawn_move_count.back() = 0;
        if (piece == (move_color | PIECE::pawn)) halfmoves_since_capture_or_pawn_move_count.back() = 0;
        board[move.start_square] = 0;
        if (move.is_en_passant && move_color == COLOR::white) board[move.finish_square + 8] = 0;
        if (move.is_en_passant && move_color == COLOR::black) board[move.finish_square - 8] = 0;
        board[move.finish_square] = piece;
        if (move.piece_promoting_to != 0) board[move.finish_square] = move_color | move.piece_promoting_to;
        if (move_color == COLOR::white && piece == (COLOR::white | PIECE::king)) {
            can_white_castle_kingside.back() = false;
            can_white_castle_queenside.back() = false;
        }
        if (move_color == COLOR::black && piece == (COLOR::black | PIECE::king)) {
            can_black_castle_kingside.back() = false;
            can_black_castle_queenside.back() = false;
        }
        if (move.start_square == 0 || move.finish_square == 0) can_black_castle_queenside.back() = false;
        if (move.start_square == 7 || move.finish_square == 7) can_black_castle_kingside.back() = false;
        if (move.start_square == 56 || move.finish_square == 56) can_white_castle_queenside.back() = false;
        if (move.start_square == 63 || move.finish_square == 63) can_white_castle_kingside.back() = false;
        if (piece == (PIECE::pawn | move_color) && abs(move.finish_square - move.start_square) == 16) {
            if (move_color == COLOR::white) {
                en_passant_targets.back() = {move.finish_square + 8};
            } else {
                en_passant_targets.back() = {move.finish_square - 8};
            }
        }
    }

    moves.push_back(move);
    move_color = move_color == COLOR::white ? COLOR::black : COLOR::white;
}

void Board::pop_move() {
    if (moves.size() == 0) return;

    Move move = moves.back();

    move_color = move_color == COLOR::white ? COLOR::black : COLOR::white;
    can_white_castle_kingside.pop_back();
    can_white_castle_queenside.pop_back();
    can_black_castle_kingside.pop_back();
    can_black_castle_queenside.pop_back();
    en_passant_targets.pop_back();
    halfmoves_since_capture_or_pawn_move_count.pop_back();
    moves.pop_back();

    if (move.castling_type == -1) return;

    if (move.castling_type == 1) {
        if (move.move_color == COLOR::white) {
            board[61] = 0;
            board[60] = PIECE::king | COLOR::white;
            board[63] = PIECE::rook | COLOR::white;
            board[62] = 0;
        } else {
            board[5] = 0;
            board[4] = PIECE::king | COLOR::black;
            board[7] = PIECE::rook | COLOR::black;
            board[6] = 0;
        }
    } else if (move.castling_type == 2) {
        if (move.move_color == COLOR::white) {
            board[58] = 0;
            board[60] = PIECE::king | COLOR::white;
            board[56] = PIECE::rook | COLOR::white;
            board[59] = 0;
        } else {
            board[2] = 0;
            board[0] = PIECE::rook | COLOR::black;
            board[4] = PIECE::king | COLOR::black;
            board[3] = 0;
        }
    } else {
        board[move.start_square] = board[move.finish_square];
        if (move.piece_promoting_to != 0) board[move.start_square] = move.move_color | PIECE::pawn;
        if (move.is_en_passant) {
            if (move.move_color == COLOR::white) {
                board[move.finish_square + 8] = move.piece_taken;
            } else {
                board[move.finish_square - 8] = move.piece_taken;
            }
            board[move.finish_square] = 0;
        } else {
            board[move.finish_square] = move.piece_taken;
        }
    }
}

bool Board::try_push_move(string move_str) {
    Move move;

    if (move_str == "O-O") {
        move = {
            .start_square = 0,
            .finish_square = 0,
            .castling_type = 1,
            .piece_taken = 0,
            .piece_promoting_to = 0,
            .move_color = move_color,
            .is_en_passant = false,
        };
    } else if (move_str == "O-O-O") {
        move = {
            .start_square = 0,
            .finish_square = 0,
            .castling_type = 2,
            .piece_taken = 0,
            .piece_promoting_to = 0,
            .move_color = move_color,
            .is_en_passant = false,
        };
    } else {
        Square start_square = (move_str[0] - 'a') + (7 - (move_str[1] - '1')) * 8;
        Square finish_square = (move_str[2] - 'a') + (7 - (move_str[3] - '1')) * 8;
        move.start_square = start_square;
        move.finish_square = finish_square;
        move.castling_type = 0;
        move.move_color = move_color;
        move.piece_taken = board[finish_square];
        if (board[start_square] == (move_color | PIECE::pawn) && board[finish_square] == 0 && start_square % 8 != finish_square % 8) {
            move.is_en_passant = true;
            if (move_color == COLOR::white) {
                move.piece_taken = board[finish_square + 8];
            } else {
                move.piece_taken = board[finish_square - 8];
            }
        }
        if (includes(move_str, '=')) {
            char c = move_str[5];
            switch (c) {
                case 'p':
                    move.piece_promoting_to = PIECE::pawn;
                    break;
                case 'n':
                    move.piece_promoting_to = PIECE::knight;
                    break;
                case 'b':
                    move.piece_promoting_to = PIECE::bishop;
                    break;
                case 'r':
                    move.piece_promoting_to = PIECE::rook;
                    break;
                case 'q':
                    move.piece_promoting_to = PIECE::queen;
                    break;
                case 'k':
                    move.piece_promoting_to = PIECE::king;
                    break;
            }
        }
    }

    vector<Move> legal_moves = get_legal_moves();
    int cnt = 0;
    for (Move x : legal_moves) {
        if (x == move) {
            cnt++;
            break;
        }
    }
    if (cnt == 0) return false;

    cout << "Human played: " << move_str << std::endl;

    push_move(move);
    return true;
}

vector<Move> Board::generate_king_moves(int i) {
    vector<Move> res;
    int x = i / 8, y = i % 8;
    int dx[8] = {-1, -1, -1, 0, 1, 1, 1, 0};
    int dy[8] = {-1, 0, 1, 1, 1, 0, -1, -1};
    for (int c = 0; c < 8; c++) {
        int nx = x + dx[c];
        int ny = y + dy[c];
        if (nx < 0 || nx >= 8 || ny < 0 || ny >= 8) continue;
        if ((board[nx * 8 + ny] & (COLOR::white | COLOR::black)) == move_color) continue;
        res.push_back({
            .start_square = i,
            .finish_square = nx * 8 + ny,
            .castling_type = 0,
            .piece_taken = board[nx * 8 + ny], .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
        });
    }
    if (move_color == COLOR::white) {
        if (can_white_castle_kingside.back() && board[61] == 0 && board[62] == 0) {
            res.push_back({
                .start_square = 0,
                .finish_square = 0,
                .castling_type = 1,
                .piece_taken = 0, .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
            });
        }
        if (can_white_castle_queenside.back() && board[57] == 0 && board[58] == 0 && board[59] == 0) {
            res.push_back({
                .start_square = 0,
                .finish_square = 0,
                .castling_type = 2,
                .piece_taken = 0, .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
            });
        }
    } else {
        if (can_black_castle_kingside.back() && board[5] == 0 && board[6] == 0) {
            res.push_back({
                .start_square = 0,
                .finish_square = 0,
                .castling_type = 1,
                .piece_taken = 0, .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
            });
        }
        if (can_black_castle_queenside.back() && board[1] == 0 && board[2] == 0 && board[3] == 0) {
            res.push_back({
                .start_square = 0,
                .finish_square = 0,
                .castling_type = 2,
                .piece_taken = 0, .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
            });
        }
    }
    return res;
}

vector<Move> Board::generate_pawn_moves(int i) {
    vector<Move> res;
    if (move_color == COLOR::white) {
        if (board[i - 8] == 0) {
            if (i / 8 == 1) {
                for (int promotion : {PIECE::queen, PIECE::rook, PIECE::knight, PIECE::bishop}) {
                    res.push_back({
                        .start_square = i,
                        .finish_square = i - 8,
                        .castling_type = 0,
                        .piece_taken = 0, .piece_promoting_to = promotion, .move_color = move_color, .is_en_passant = false
                    });
                }
            } else {
                res.push_back({
                    .start_square = i,
                    .finish_square = i - 8,
                    .castling_type = 0,
                    .piece_taken = 0, .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
                });
            }
        }
        if (i / 8 == 6 && board[i - 8] == 0 && board[i - 16] == 0) {
            res.push_back({
                .start_square = i,
                .finish_square = i - 16,
                .castling_type = 0,
                .piece_taken = 0, .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
            });
        }
        if (i % 8 != 0 && board[i - 9] != 0 && (board[i - 9] & (COLOR::white | COLOR::black)) != move_color) {
            if (i / 8 == 1) {
                for (int promotion : {PIECE::queen, PIECE::rook, PIECE::knight, PIECE::bishop}) {
                    res.push_back({
                        .start_square = i,
                        .finish_square = i - 9,
                        .castling_type = 0,
                        .piece_taken = board[i - 9], .piece_promoting_to = promotion, .move_color = move_color, .is_en_passant = false
                    });
                }
            } else {
                res.push_back({
                    .start_square = i,
                    .finish_square = i - 9,
                    .castling_type = 0,
                    .piece_taken = board[i - 9], .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
                });
            }
        }
        if (i % 8 != 0 && en_passant_targets.back().size() > 0 && en_passant_targets.back()[0] == i - 9) {
            res.push_back({
                .start_square = i,
                .finish_square = i - 9,
                .castling_type = 0,
                .piece_taken = board[i - 1], .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = true
            });
        }
        if (i % 8 != 7 && board[i - 7] != 0 && (board[i - 7] & (COLOR::white | COLOR::black)) != move_color) {
            if (i / 8 == 1) {
                for (int promotion : {PIECE::queen, PIECE::rook, PIECE::knight, PIECE::bishop}) {
                    res.push_back({
                        .start_square = i,
                        .finish_square = i - 7,
                        .castling_type = 0,
                        .piece_taken = board[i - 7], .piece_promoting_to = promotion, .move_color = move_color, .is_en_passant = false
                    });
                }
            } else {
                res.push_back({
                    .start_square = i,
                    .finish_square = i - 7,
                    .castling_type = 0,
                    .piece_taken = board[i - 7], .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
                });
            }
        }
        if (i % 8 != 7 && en_passant_targets.back().size() > 0 && en_passant_targets.back()[0] == i - 7) {
            res.push_back({
                .start_square = i,
                .finish_square = i - 7,
                .castling_type = 0,
                .piece_taken = board[i + 1], .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = true
            });
        }
    } else {
        if (board[i + 8] == 0) {
            if (i / 8 == 6) {
                for (int promotion : {PIECE::queen, PIECE::rook, PIECE::knight, PIECE::bishop}) {
                    res.push_back({
                        .start_square = i,
                        .finish_square = i + 8,
                        .castling_type = 0,
                        .piece_taken = 0, .piece_promoting_to = promotion, .move_color = move_color, .is_en_passant = false
                    });
                }
            } else {
                res.push_back({
                    .start_square = i,
                    .finish_square = i + 8,
                    .castling_type = 0,
                    .piece_taken = 0, .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
                });
            }
        }
        if (i / 8 == 1 && board[i + 8] == 0 && board[i + 16] == 0) {
            res.push_back({
                .start_square = i,
                .finish_square = i + 16,
                .castling_type = 0,
                .piece_taken = 0, .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
            });
        }
        if (i % 8 != 0 && board[i + 7] != 0 && (board[i + 7] & (COLOR::white | COLOR::black)) != move_color) {
            if (i / 8 == 6) {
                for (int promotion : {PIECE::queen, PIECE::rook, PIECE::knight, PIECE::bishop}) {
                    res.push_back({
                        .start_square = i,
                        .finish_square = i + 7,
                        .castling_type = 0,
                        .piece_taken = board[i + 7], .piece_promoting_to = promotion, .move_color = move_color, .is_en_passant = false
                    });
                }
            } else {
                res.push_back({
                    .start_square = i,
                    .finish_square = i + 7,
                    .castling_type = 0,
                    .piece_taken = board[i + 7], .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
                });
            }
        }
        if (i % 8 != 0 && en_passant_targets.back().size() > 0 && en_passant_targets.back()[0] == i + 7) {
            res.push_back({
                .start_square = i,
                .finish_square = i + 7,
                .castling_type = 0,
                .piece_taken = board[i - 1], .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = true
            });
        }
        if (i % 8 != 7 && board[i + 9] != 0 && (board[i + 9] & (COLOR::white | COLOR::black)) != move_color) {
            if (i / 8 == 6) {
                for (int promotion : {PIECE::queen, PIECE::rook, PIECE::knight, PIECE::bishop}) {
                    res.push_back({
                        .start_square = i,
                        .finish_square = i + 9,
                        .castling_type = 0,
                        .piece_taken = board[i + 9], .piece_promoting_to = promotion, .move_color = move_color, .is_en_passant = false
                    });
                }
            } else {
                res.push_back({
                    .start_square = i,
                    .finish_square = i + 9,
                    .castling_type = 0,
                    .piece_taken = board[i + 9], .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
                });
            }
        }
        if (i % 8 != 7 && en_passant_targets.back().size() > 0 && en_passant_targets.back()[0] == i + 9) {
            res.push_back({
                .start_square = i,
                .finish_square = i + 9,
                .castling_type = 0,
                .piece_taken = board[i + 1], .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = true
            });
        }
    }
    return res;
}

vector<Move> Board::generate_knight_moves(int i) {
    vector<Move> res;
    int x = i / 8, y = i % 8;
    int dx[8] = {-2, -2, -1, 1, 2, 2, 1, -1};
    int dy[8] = {-1, 1, 2, 2, 1, -1, -2, -2};
    for (int c = 0; c < 8; c++) {
        int nx = x + dx[c];
        int ny = y + dy[c];
        if (nx < 0 || nx >= 8 || ny < 0 || ny >= 8) continue;
        if ((board[nx * 8 + ny] & (COLOR::white | COLOR::black)) == move_color) continue;
        res.push_back({
            .start_square = i,
            .finish_square = nx * 8 + ny,
            .castling_type = 0,
            .piece_taken = board[nx * 8 + ny], .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
        });
    }
    return res;
}

vector<Move> Board::generate_sliding_piece_moves(int i) {
    vector<Move> res;
    int dx[8] = {-1, -1, 1, 1, -1, 0, 1, 0};
    int dy[8] = {-1, 1, 1, -1, 0, 1, 0, -1};
    int start = 0, finish = 7;
    if (board[i] == (PIECE::bishop | move_color)) finish = 3;
    if (board[i] == (PIECE::rook | move_color)) start = 4;
    for (int c = start; c <= finish; c++) {
        int x = i / 8, y = i % 8;
        x += dx[c];
        y += dy[c];
        while (true) {
            if (x < 0 || x >= 8 || y < 0 || y >= 8) break;
            int color = board[x * 8 + y] & (COLOR::black | COLOR::white);
            if (board[x * 8 + y] != 0 && color == move_color) break;
            res.push_back({
                .start_square = i,
                .finish_square = x * 8 + y,
                .castling_type = 0,
                .piece_taken = board[x * 8 + y], .piece_promoting_to = 0, .move_color = move_color, .is_en_passant = false
            });
            if (board[x * 8 + y] != 0 && color != move_color) break;
            x += dx[c];
            y += dy[c];
        }
    }
    return res;
}

vector<Move> Board::genereate_pseudo_legal_moves() {
    vector<Move> res;
    for (int i = 0; i < 64; i++) {
        int color = board[i] & (COLOR::white | COLOR::black);
        if (color == move_color) {
            int type = board[i] ^ color;
            vector<Move> cur;
            if (type == PIECE::pawn) cur = generate_pawn_moves(i);
            else if (type == PIECE::knight) cur = generate_knight_moves(i);
            else if (type == PIECE::bishop || type == PIECE::rook || type == PIECE::queen) cur = generate_sliding_piece_moves(i);
            else if (type == PIECE::king) cur = generate_king_moves(i);
            for (Move move : cur) res.push_back(move);
        }
    }
    return res;
}

bool Board::is_attacked(int i, vector<Move>& pseudo_legal_moves) {
    for (Move move : pseudo_legal_moves) {
        if (move.finish_square == i) {
            return true;
        }
    }
    return false;
}

emscripten::val Board::get_legal_target_squares_by_start_square(int i) {
    auto lm = get_legal_moves();
    vector<int> res;
    for (Move move : lm) {
        if (move.start_square == i) res.push_back(move.finish_square);
    }
    emscripten::val js_array = emscripten::val::array();
    for (size_t i = 0; i < res.size(); ++i) {
        js_array.set(i, emscripten::val(res[i]));
    }
    return js_array;
}

vector<Move> Board::get_legal_moves() {
    vector<Move> pseudo_legal_moves = genereate_pseudo_legal_moves();
    vector<Move> legal_moves;

    for (Move move : pseudo_legal_moves) {
        int prev_color = move_color;
        if (move.castling_type == 1) {
            push_move(move);
            auto pslm = genereate_pseudo_legal_moves();
            if (prev_color == COLOR::white) {
                if (!is_attacked(60, pslm) && !is_attacked(61, pslm) && !is_attacked(62, pslm)) legal_moves.push_back(move);
            } else {
                if (!is_attacked(4, pslm) && !is_attacked(5, pslm) && !is_attacked(6, pslm)) legal_moves.push_back(move);
            }
            pop_move();
        } else if (move.castling_type == 2) {
            push_move(move);
            auto pslm = genereate_pseudo_legal_moves();
            if (prev_color == COLOR::white) {
                if (!is_attacked(60, pslm) && !is_attacked(59, pslm) && !is_attacked(58, pslm)) legal_moves.push_back(move);
            } else {
                if (!is_attacked(4, pslm) && !is_attacked(3, pslm) && !is_attacked(2, pslm)) legal_moves.push_back(move);
            }
            pop_move();
        } else {
            push_move(move);
            Square king_pos = -1;
            for (int i = 0; i < 64; i++) if (board[i] == (prev_color | PIECE::king)) king_pos = i;
            auto pslm = genereate_pseudo_legal_moves();
            if (!is_attacked(king_pos, pslm)) legal_moves.push_back(move);
            pop_move();
        }
    }

    return legal_moves;
}

bool Board::is_stalemate() {
    auto lm = get_legal_moves();
    Square king_pos = -1;
    for (int i = 0; i < 64; i++) if (board[i] == (move_color | PIECE::king)) king_pos = i;
    Move x;
    x.castling_type = -1;
    push_move(x);
    auto pslm = genereate_pseudo_legal_moves();
    pop_move();
    return lm.size() == 0 && !is_attacked(king_pos, pslm);
}

bool Board::is_checkmate() {
    auto lm = get_legal_moves();
    Square king_pos = -1;
    for (int i = 0; i < 64; i++) if (board[i] == (move_color | PIECE::king)) king_pos = i;
    Move x;
    x.castling_type = -1;
    push_move(x);
    auto pslm = genereate_pseudo_legal_moves();
    pop_move();
    return lm.size() == 0 && is_attacked(king_pos, pslm);
}

ll Board::count_moves(int depth=0) {
    if (depth == 0) return 1;
    ll res = 0;
    auto moves = get_legal_moves();
    // if (moves.size() == 0) res = 1;
    for (Move move : moves) {
        push_move(move);
        ll cur = count_moves(depth - 1);
        res += cur;
        pop_move();
    }
    return res;
}

Board::Board(string fen_str) {
    set_position_from_fen(fen_str);
    engine = new v2_BasicVersion();
}


EMSCRIPTEN_BINDINGS(chess_cpp) {
    emscripten::class_<Board>("Board")
    .constructor<string>()
    .function("test", &Board::test)
    .function("get_piece_char_at", &Board::get_piece_char_at)
    .function("get_str", &Board::get_str)
    .function("set_position_from_fen", &Board::set_position_from_fen)
    .function("get_fen_pos", &Board::get_fen_pos)
    .function("try_push_move", &Board::try_push_move)
    .function("pop_move", &Board::pop_move)
    .function("is_checkmate", &Board::is_checkmate)
    .function("is_stalemate", & Board::is_stalemate)
    .function("get_legal_target_squares_by_start_square", &Board::get_legal_target_squares_by_start_square)
    .function("make_best_engine_move", &Board::make_best_engine_move)
    ;
}
import init from './chess/chess.js';

const start_fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

const LIGHT = '#f0d9b5';
const DARK = '#b58863';

const canvas = document.getElementById("board");
const ctx = canvas.getContext("2d");

const rows = 8;
const cols = 8;
const square_size = canvas.width / cols;

const images = {};

const Pieces = {
    PAWN: "pawn",
    KNIGHT: "knight",
    BISHOP: "bishop",
    ROOK: "rook",
    QUEEN: "queen",
    KING: "king",
    NO_PIECE: "",
}

const Colors = {
    WHITE: "w",
    BLACK: "b",
    NO_COLOR: "",
}

class Piece {
    constructor(type=Pieces.NO_PIECE, color=Colors.NO_COLOR) {
        this.type = type;
        this.color = color;
    }
}

let selected_square_x = -1, selected_square_y = -1;
function draw_board() {
    let js_board = load_from_fen(board.get_fen_pos());
    let possible_moves = [];
    if (selected_square_x != -1) possible_moves = board.get_legal_target_squares_by_start_square(selected_square_x * 8 + selected_square_y); 
    for (let i = 0; i < rows; i++) {
        for (let j = 0; j < cols; j++) {
            if ((i + j) % 2 === 0) {
                ctx.fillStyle = LIGHT;
            } else {
                ctx.fillStyle = DARK;
            }
            ctx.fillRect(j * square_size, i * square_size, square_size, square_size);
            if (i == selected_square_x && j == selected_square_y) {
                ctx.fillStyle = "rgba(0, 0, 255, 0.2)";
                ctx.fillRect(j * square_size, i * square_size, square_size, square_size);
            }
            if (possible_moves.includes(i * 8 + j)) {
                if ((i == 0 || i == 7) && [80, 112].includes(board.get_piece_char_at(selected_square_x, selected_square_y))) {
                    ctx.drawImage(pawn_promotion_img, j * square_size, i * square_size, square_size, square_size);
                } else {
                    ctx.fillStyle = "rgba(255, 255, 0, 0.3)";
                    ctx.fillRect(j * square_size, i * square_size, square_size, square_size);
                }
            }
            if (js_board[i][j].type != Pieces.NO_PIECE) {
                let name = `${js_board[i][j].type}-${js_board[i][j].color}`;
                ctx.drawImage(images[name], j * square_size, i * square_size, square_size, square_size);
            }
        }
    }
}

function load_from_fen(fen) {
    let board = Array.from({ length: 8 }, () =>
        Array.from({ length: 8 }, () => new Piece())
    );
    let i = 0, j = 0;
    for (let c = 0; c < fen.length; c++) {
        if (fen[c] == '/') {
            j = 0;
            i++;
        } else if ("1234567890".includes(fen[c])) {
            j += parseInt(fen[c]);
        } else {
            switch (fen[c]) {
                case 'p':
                    board[i][j] = new Piece(Pieces.PAWN, Colors.BLACK);
                    break;
                case 'n':
                    board[i][j] = new Piece(Pieces.KNIGHT, Colors.BLACK);
                    break;
                case 'b':
                    board[i][j] = new Piece(Pieces.BISHOP, Colors.BLACK);
                    break;
                case 'r':
                    board[i][j] = new Piece(Pieces.ROOK, Colors.BLACK);
                    break;
                case 'q':
                    board[i][j] = new Piece(Pieces.QUEEN, Colors.BLACK);
                    break;
                case 'k':
                    board[i][j] = new Piece(Pieces.KING, Colors.BLACK);
                    break;
                case 'P':
                    board[i][j] = new Piece(Pieces.PAWN, Colors.WHITE);
                    break;
                case 'N':
                    board[i][j] = new Piece(Pieces.KNIGHT, Colors.WHITE);
                    break;
                case 'B':
                    board[i][j] = new Piece(Pieces.BISHOP, Colors.WHITE);
                    break;
                case 'R':
                    board[i][j] = new Piece(Pieces.ROOK, Colors.WHITE);
                    break;
                case 'Q':
                    board[i][j] = new Piece(Pieces.QUEEN, Colors.WHITE);
                    break;
                case 'K':
                    board[i][j] = new Piece(Pieces.KING, Colors.WHITE);
                    break;
            }
            j++;
        }
    }
    return board;
}

async function start() {
    selected_square_x = -1;
    selected_square_y = -1;

    board = new Chess.Board(start_fen);
    board.test();

    draw_board();
};

const Chess = await init();
let board = new Chess.Board(start_fen);

const pawn_promotion_img = new Image();
pawn_promotion_img.src = 'pieces/promotion.png';

const ps = ["pawn-b", "rook-b", "bishop-b", "queen-b", "king-b", "knight-b", "pawn-w", "rook-w", "bishop-w", "queen-w", "king-w", "knight-w"];
ps.forEach(name => {
    const img = new Image();
    img.src = `pieces/${name}.png`;
    images[name] = img;
});

canvas.addEventListener("mousedown", function (e) {
    const rect = canvas.getBoundingClientRect();
    const x = e.clientY - rect.top;
    const y = e.clientX - rect.left;

    if (selected_square_x == -1) {
        selected_square_x = Math.floor(x / square_size);
        selected_square_y = Math.floor(y / square_size);
    } else {
        let final_x = Math.floor(x / square_size);
        let final_y = Math.floor(y / square_size);
        let move = String.fromCharCode(97 + selected_square_y, 49 + 7 - selected_square_x, 97 + final_y, 49 + 7 - final_x);
        
        let selected_square_quater = -1;
        let inside_x = x - final_x * square_size;
        let inside_y = y - final_y * square_size;
        if (inside_x < square_size / 2 && inside_y < square_size / 2) {
            selected_square_quater = 0;
        } else if (inside_x >= square_size / 2 && inside_y < square_size / 2) {
            selected_square_quater = 2;
        } else if (inside_x < square_size / 2 && inside_y >= square_size / 2) {
            selected_square_quater = 1;
        } else {
            selected_square_quater = 3;
        }

        if (board.get_piece_char_at(selected_square_x, selected_square_y) == 112 && final_x == 7) {
            if (selected_square_quater == 0) {
                move += "=q";
            } else if (selected_square_quater == 1) {
                move += "=r";
            } else if (selected_square_quater == 2) {
                move += "=b";
            } else {
                move += "=n";
            }
        }

        if (board.get_piece_char_at(selected_square_x, selected_square_y) == 80 && final_x == 0) {
            if (selected_square_quater == 0) {
                move += "=q";
            } else if (selected_square_quater == 1) {
                move += "=r";
            } else if (selected_square_quater == 2) {
                move += "=b";
            } else {
                move += "=n";
            }
        }

        if (board.get_piece_char_at(final_x, final_y) == 82 && board.get_piece_char_at(selected_square_x, selected_square_y) == 75
        && final_x == 7 && final_y == 7) {
            move = "O-O";
        }
        if (board.get_piece_char_at(final_x, final_y) == 144 && board.get_piece_char_at(selected_square_x, selected_square_y) == 107
        && final_x == 0 && final_y == 7) {
            move = "O-O";
        }
        if (board.get_piece_char_at(final_x, final_y) == 82 && board.get_piece_char_at(selected_square_x, selected_square_y) == 75
        && final_x == 7 && final_y == 0) {
            move = "O-O-O";
        }
        if (board.get_piece_char_at(final_x, final_y) == 114 && board.get_piece_char_at(selected_square_x, selected_square_y) == 107
        && final_x == 0 && final_y == 0) {
            move = "O-O-O";
        }

        let success = board.try_push_move(move);
        draw_board();
        if (success) {
            if (board.is_checkmate()) alert("Checkmate");
            if (board.is_stalemate()) alert("Stalemate");
            
            board.make_best_engine_move();
            draw_board();

            if (board.is_checkmate()) alert("Checkmate");
            if (board.is_stalemate()) alert("Stalemate");
        }

        selected_square_x = -1;
        selected_square_y = -1;
    }

    draw_board();
});

document.getElementById('start-button').addEventListener('click', start);
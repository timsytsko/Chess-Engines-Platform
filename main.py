import os

emcc_cmd = """emcc --bind -std=c++14 \
            chess/chess.cpp chess/ChessTools.cpp chess/engines/ChessEngine.cpp chess/engines/v1_RandomMoves.cpp -o chess/chess.js \
            -s MODULARIZE=1 -s EXPORT_ES6=1 -s ENVIRONMENT=web -O3 \
            -sMODULARIZE -s DISABLE_EXCEPTION_CATCHING=0 \
            -s ERROR_ON_UNDEFINED_SYMBOLS=0 \
            -s EXPORTED_RUNTIME_METHODS=['ccall','cwrap','UTF8ToString','lengthBytesUTF8','stringToUTF8']"""


python_cmd = 'python3 -m http.server 8000'

os.system(emcc_cmd)
os.system(python_cmd)
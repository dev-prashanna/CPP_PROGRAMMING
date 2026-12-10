#include <array>
#include <functional>
#include <iostream>

using Board = std::array<std::array<int, 9>, 9>;

// Zero marks an empty cell. Invalid or unsatisfiable boards return false.
// Failed searches restore the original board. Worst-case time is exponential.
bool solveSudoku(Board& board) {
    std::array<int, 9> rows{};
    std::array<int, 9> columns{};
    std::array<int, 9> boxes{};
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            const int digit = board[row][col];
            if (digit < 0 || digit > 9) {
                return false;
            }
            if (digit == 0) {
                continue;
            }
            const int box = (row / 3) * 3 + col / 3;
            const int bit = 1 << digit;
            if ((rows[row] | columns[col] | boxes[box]) & bit) {
                return false;
            }
            rows[row] |= bit;
            columns[col] |= bit;
            boxes[box] |= bit;
        }
    }
    std::function<bool(int)> search = [&](int cell) {
        if (cell == 81) {
            return true;
        }
        const int row = cell / 9;
        const int col = cell % 9;
        if (board[row][col] != 0) {
            return search(cell + 1);
        }
        const int box = (row / 3) * 3 + col / 3;
        for (int digit = 1; digit <= 9; ++digit) {
            const int bit = 1 << digit;
            if ((rows[row] | columns[col] | boxes[box]) & bit) {
                continue;
            }
            board[row][col] = digit;
            rows[row] |= bit;
            columns[col] |= bit;
            boxes[box] |= bit;
            if (search(cell + 1)) {
                return true;
            }
            rows[row] ^= bit;
            columns[col] ^= bit;
            boxes[box] ^= bit;
            board[row][col] = 0;
        }
        return false;
    };
    return search(0);
}

int main() {
    Board board{{
        {{5, 3, 0, 0, 7, 0, 0, 0, 0}},
        {{6, 0, 0, 1, 9, 5, 0, 0, 0}},
        {{0, 9, 8, 0, 0, 0, 0, 6, 0}},
        {{8, 0, 0, 0, 6, 0, 0, 0, 3}},
        {{4, 0, 0, 8, 0, 3, 0, 0, 1}},
        {{7, 0, 0, 0, 2, 0, 0, 0, 6}},
        {{0, 6, 0, 0, 0, 0, 2, 8, 0}},
        {{0, 0, 0, 4, 1, 9, 0, 0, 5}},
        {{0, 0, 0, 0, 8, 0, 0, 7, 9}}
    }};
    if (!solveSudoku(board)) {
        std::cout << "no solution\n";
        return 0;
    }
    for (const auto& row : board) {
        for (std::size_t col = 0; col < row.size(); ++col) {
            std::cout << (col == 0 ? "" : " ") << row[col];
        }
        std::cout << '\n';
    }
    return 0;
}

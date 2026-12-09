#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// Enumerate solutions row by row, pruning occupied columns and diagonals.
// Exponential time; intended for small boards. n=0 has one empty solution.
std::vector<std::vector<std::string>> solveNQueens(int count) {
    if (count < 0) {
        throw std::invalid_argument("Negative board size");
    }
    if (count == 0) {
        return {{}};
    }
    std::vector<std::vector<std::string>> solutions;
    std::vector<std::string> board(count, std::string(count, '.'));
    std::vector<bool> column(count);
    std::vector<bool> descending(2 * count - 1);
    std::vector<bool> ascending(2 * count - 1);
    std::function<void(int)> search = [&](int row) {
        if (row == count) {
            solutions.push_back(board);
            return;
        }
        for (int col = 0; col < count; ++col) {
            const int down = row - col + count - 1;
            const int up = row + col;
            if (column[col] || descending[down] || ascending[up]) {
                continue;
            }
            board[row][col] = 'Q';
            column[col] = descending[down] = ascending[up] = true;
            search(row + 1);
            column[col] = descending[down] = ascending[up] = false;
            board[row][col] = '.';
        }
    };
    search(0);
    return solutions;
}

int main() {
    const auto solutions = solveNQueens(4);
    std::cout << "solutions: " << solutions.size() << '\n';
    for (const auto& board : solutions) {
        for (const auto& row : board) {
            std::cout << row << '\n';
        }
        std::cout << '\n';
    }
    return 0;
}

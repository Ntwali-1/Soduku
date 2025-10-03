#include <iostream>
#include <vector>

using namespace std;

using Board = vector<vector<int>>;

void printBoard(const Board &b) {
    cout << "   ";
    for (int c = 0; c < 9; ++c) {
        cout << " " << (c + 1) << (c % 3 == 2 && c != 8 ? "  " : " ");
    }
    cout << "\n  +-------+-------+-------+\n";
    for (int r = 0; r < 9; ++r) {
        cout << (r + 1) << " |";
        for (int c = 0; c < 9; ++c) {
            if (b[r][c] == 0) cout << " .";
            else cout << " " << b[r][c];
            if (c % 3 == 2) cout << " |";
        }
        cout << "\n";
        if (r % 3 == 2) cout << "  +-------+-------+-------+\n";
    }
}

bool isSafe(const Board &board, int row, int col, int val) {
    for (int c = 0; c < 9; ++c)
        if (board[row][c] == val) return false;
    for (int r = 0; r < 9; ++r)
        if (board[r][col] == val) return false;
    int boxRow = (row / 3) * 3, boxCol = (col / 3) * 3;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[boxRow + r][boxCol + c] == val) return false;
    return true;
}

Board samplePuzzle() {
    return Board{
        {0,0,0,2,6,0,7,0,1},
        {6,8,0,0,7,0,0,9,0},
        {1,9,0,0,0,4,5,0,0},
        {8,2,0,1,0,0,0,4,0},
        {0,0,4,6,0,2,9,0,0},
        {0,5,0,0,0,3,0,2,8},
        {0,0,9,3,0,0,0,7,4},
        {0,4,0,0,5,0,0,3,6},
        {7,0,3,0,1,8,0,0,0}
    };
}

int main() {
    Board board = samplePuzzle();
    Board original = board;

    printBoard(board);

    while (true) {
        int r, c, v;
        cout << "Enter row (1-9, 0 to quit): ";
        cin >> r;
        if (r == 0) break;
        cout << "Enter column (1-9): ";
        cin >> c;
        cout << "Enter value (1-9): ";
        cin >> v;

        if (r < 1 || r > 9 || c < 1 || c > 9 || v < 1 || v > 9) {
            cout << "Row, column, or value out of range.\n";
            continue;
        }
        if (original[r-1][c-1] != 0) {
            cout << "Cannot change a fixed cell.\n";
            continue;
        }
        if (!isSafe(board, r-1, c-1, v)) {
            cout << "Move violates Sudoku rules.\n";
            continue;
        }

        board[r-1][c-1] = v;
        printBoard(board);
    }

    cout << "Exiting Sudoku. Goodbye!\n";
    return 0;
}

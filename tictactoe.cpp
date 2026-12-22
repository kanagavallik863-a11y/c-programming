// Tic-Tac-Toe - two-player console game (3x3)
// Features: board display with row/column numbers, move validation,
// win check (3 rows, 3 columns, 2 diagonals), draw check, scoreboard, replay.
#include <iostream>
#include <limits>
using namespace std;

char board[3][3];

void resetBoard() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = ' ';
}

void printBoard() {
    cout << "\n     1   2   3\n";
    for (int i = 0; i < 3; i++) {
        cout << "  " << i + 1 << "  ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "    ---+---+---\n";
    }
    cout << "\n";
}

bool checkWin(char p) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p) return true;  // rows
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p) return true;  // columns
    }
    if (board[0][0] == p && board[1][1] == p && board[2][2] == p) return true;      // diagonal
    if (board[0][2] == p && board[1][1] == p && board[2][0] == p) return true;      // anti-diagonal
    return false;
}

bool isFull() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ') return false;
    return true;
}

// returns false only if input ended (EOF)
bool readMove(char player, int &r, int &c) {
    while (true) {
        cout << "Player " << player << ", enter row and column (1-3): ";
        if (!(cin >> r >> c)) {
            if (cin.eof()) return false;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter two numbers, e.g. 2 3.\n";
            continue;
        }
        if (r < 1 || r > 3 || c < 1 || c > 3) {
            cout << "Outside the board. Use numbers 1 to 3.\n";
            continue;
        }
        if (board[r - 1][c - 1] != ' ') {
            cout << "That square is already taken. Choose another.\n";
            continue;
        }
        return true;
    }
}

int main() {
    int scoreX = 0, scoreO = 0, draws = 0;
    char again = 'y';

    cout << "===== TIC-TAC-TOE =====\n";
    while (again == 'y' || again == 'Y') {
        resetBoard();
        char player = 'X';
        bool finished = false;

        while (!finished) {
            printBoard();
            int r, c;
            if (!readMove(player, r, c)) return 0;
            board[r - 1][c - 1] = player;

            if (checkWin(player)) {
                printBoard();
                cout << "*** Player " << player << " wins! ***\n";
                if (player == 'X') scoreX++; else scoreO++;
                finished = true;
            } else if (isFull()) {
                printBoard();
                cout << "*** It's a draw! ***\n";
                draws++;
                finished = true;
            } else {
                player = (player == 'X') ? 'O' : 'X';
            }
        }

        cout << "\nSCORE -> X: " << scoreX << " | O: " << scoreO << " | Draws: " << draws << "\n";
        cout << "Play again? (y/n): ";
        cin >> again;
    }
    cout << "Thanks for playing!\n";
    return 0;
}

#include <iostream>
using namespace std;

char board[3][3];

void initialiseBoard() {
    char num = '1';
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            board[i][j] = num++;
        }
    }
}

void displayBoard() {
    cout << "\n";
    for(int i = 0; i < 3; i++) {
        cout << " ";
        for(int j = 0; j < 3; j++) {
            cout << board[i][j];
            if(j < 2) cout << " | ";
        }
        cout << "\n";
        if(i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

bool isValidMove(int row, int col) {
    return board[row][col] != 'X' && board[row][col] != 'O';
}

char switchPlayer(char currentPlayer) {
    return (currentPlayer == 'X') ? 'O' : 'X';
}

char checkWinner() {
    for(int i = 0; i < 3; i++)
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
    for(int j = 0; j < 3; j++)
        if(board[0][j] == board[1][j] && board[1][j] == board[2][j])
            return board[0][j];
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if(board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];
    return ' ';
}

int main() {
    char playAgain;
    do {
        initialiseBoard();
        char currentPlayer = 'X';
        int move;

        for(int turn = 0; turn < 9; turn++) {
            displayBoard();
            cout << "Player " << currentPlayer << ", enter your move (1-9): ";
            cin >> move;

            int row = (move - 1) / 3;
            int col = (move - 1) % 3;

            if(isValidMove(row, col)) {
                board[row][col] = currentPlayer;

                char winner = checkWinner();
                if(winner != ' ') {
                    displayBoard();
                    cout << "Player " << winner << " wins! 🎉\n";
                    break;
                }

                currentPlayer = switchPlayer(currentPlayer);
            } else {
                cout << "Invalid move! Try again.\n";
                turn--;
            }
        }

        if(checkWinner() == ' ')
            displayBoard(), cout << "It's a draw! 🤝\n";

        cout << "Do you want to play again? (y/n): ";
        cin >> playAgain;

    } while(playAgain == 'y' || playAgain == 'Y');

    cout << "Thanks for playing! 👋\n";
    return 0;
}

#include <iostream>
using namespace std;

char board[3][3]; // 3x3 Tic-Tac-Toe board

// Initialize the board with numbers 1-9
void initialiseBoard() {
    char num = '1'; // start with character '1'
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            board[i][j] = num++; // fill board
        }
    }
}

// Display the board nicely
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

// Check if the board cell is free
bool isValidMove(int row, int col) {
    return board[row][col] != 'X' && board[row][col] != 'O';
}

// Switch player from X to O or O to X
char switchPlayer(char currentPlayer) {
    return (currentPlayer == 'X') ? 'O' : 'X';
}

// Check if a player has won
char checkWinner() {
    //rows
    for(int i = 0; i < 3; i++)
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];

    //columns
    for(int j = 0; j < 3; j++)
        if(board[0][j] == board[1][j] && board[1][j] == board[2][j])
            return board[0][j];

    //diagonals
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if(board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];

    return ' '; // no winner yet
}

int main() {
    initialiseBoard(); 
    char currentPlayer = 'X'; 
    int move;

    for(int turn = 0; turn < 9; turn++) {
        displayBoard();
        cout << "Player " << currentPlayer << ", enter your move (1-9): ";
        cin >> move;

        // Convert move to row & column
        int row = (move - 1) / 3;
        int col = (move - 1) % 3;

        // Validate move
        if(isValidMove(row, col)) {
            board[row][col] = currentPlayer; 

            char winner = checkWinner();
            if(winner != ' ') {
                displayBoard();
                cout << "Player " << winner << " wins! 🎉\n";
                return 0; // end game
            }

            currentPlayer = switchPlayer(currentPlayer); // switch turn
        } else {
            cout << "Invalid move! Try again.\n";
            turn--;
        }
    }

    displayBoard();
    cout << "It's a draw! 🤝\n"; 
    return 0;
}

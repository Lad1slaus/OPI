#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>
using namespace std;

void setupConsole() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, "ru");
}

int board[9];
bool gameActive;
int playerSymbol;
int botSymbol;

void displayBoard() {
    cout << "\n";
    cout << "   +---+---+---+\n";
    for (int i = 0; i < 3; i++) {
        cout << "   |";
        for (int j = 0; j < 3; j++) {
            int index = i * 3 + j;
            if (board[index] == 0) {
                cout << " " << index << " |";
            }
            else if (board[index] == 1) {
                cout << " X |";
            }
            else {
                cout << " O |";
            }
        }
        cout << "\n";
        if (i < 2) cout << "   +---+---+---+\n";
    }
    cout << "   +---+---+---+\n\n";
}

bool checkWinner(int player) {
    if (board[0] == player && board[1] == player && board[2] == player) return true;
    if (board[3] == player && board[4] == player && board[5] == player) return true;
    if (board[6] == player && board[7] == player && board[8] == player) return true;
    if (board[0] == player && board[3] == player && board[6] == player) return true;
    if (board[1] == player && board[4] == player && board[7] == player) return true;
    if (board[2] == player && board[5] == player && board[8] == player) return true;
    if (board[0] == player && board[4] == player && board[8] == player) return true;
    if (board[2] == player && board[4] == player && board[6] == player) return true;
    return false;
}

bool isBoardFull() {
    for (int i = 0; i < 9; i++) {
        if (board[i] == 0) return false;
    }
    return true;
}

void playerMove() {
    int position;
    bool validMove = false;

    while (!validMove) {
        cout << "Введите позицию (0-8): ";
        cin >> position;

        if (position < 0 || position > 8) {
            cout << "Ошибка! Введите число от 0 - 8\n";
        }
        else if (board[position] != 0) {
            cout << "Эта клетка занята\n";
        }
        else {
            board[position] = playerSymbol;
            validMove = true;
        }
    }
}

void botMove() {
    int index;

    for (int i = 0; i < 9; i++) {
        if (board[i] == 0) {
            board[i] = botSymbol;
            if (checkWinner(botSymbol)) {
                return;
            }
            board[i] = 0;
        }
    }

    for (int i = 0; i < 9; i++) {
        if (board[i] == 0) {
            board[i] = playerSymbol;
            if (checkWinner(playerSymbol)) {
                board[i] = botSymbol;
                return;
            }
            board[i] = 0;
        }
    }

    if (board[4] == 0) {
        board[4] = botSymbol;
        return;
    }

    do {
        index = rand() % 9;
    } while (board[index] != 0);

    board[index] = botSymbol;
}

void play() {
    displayBoard();

    while (gameActive) {
        cout << ">>> Ваш ход (" << (playerSymbol == 1 ? "X" : "O") << "):\n";
        playerMove();
        displayBoard();

        if (checkWinner(playerSymbol)) {
            cout << "============================\n";
            cout << "      ВЫ ВЫИГРАЛИ!         \n";
            cout << "============================\n";
            gameActive = false;
            return;
        }

        if (isBoardFull()) {
            cout << "============================\n";
            cout << "         НИЧЬЯ!           \n";
            cout << "============================\n";
            gameActive = false;
            return;
        }

        cout << ">>> Ход компьютера...\n";
        botMove();
        displayBoard();

        if (checkWinner(botSymbol)) {
            cout << "============================\n";
            cout << "   Компьютер выиграл!      \n";
            cout << "============================\n";
            gameActive = false;
            return;
        }

        if (isBoardFull()) {
            cout << "============================\n";
            cout << "         НИЧЬЯ!           \n";
            cout << "============================\n";
            gameActive = false;
            return;
        }
    }
}

void chooseSymbol() {
    char choice;
    bool validChoice = false;

    while (!validChoice) {
        cout << "Выберите символ (X/O): ";
        cin >> choice;

        if (choice == 'X' || choice == 'x' || choice == 'Х' || choice == 'х') {
            playerSymbol = 1;
            botSymbol = 2;
            validChoice = true;
        }
        else if (choice == 'O' || choice == 'o' || choice == 'О' || choice == 'о' || choice == '0') {
            playerSymbol = 2;
            botSymbol = 1;
            validChoice = true;
        }
        else {
            cout << "Ошибка! Введите X или O\n";
        }
    }
}

int main() {
    setupConsole();
    srand(time(0));

    cout << "============================\n";
    cout << "    КРЕСТИКИ И НОЛИКИ       \n";
    cout << "============================\n\n";

    chooseSymbol();

    cout << "\nВы играете за: " << (playerSymbol == 1 ? "X" : "O") << "\n";
    cout << "Компьютер играет за: " << (botSymbol == 1 ? "X" : "O") << "\n";

    for (int i = 0; i < 9; i++) {
        board[i] = 0;
    }
    gameActive = true;

    play();

    return 0;
}
#include <cstdlib>
#include <iostream>
#include <limits>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

class TicTacToe {
private:
    char m_board[9];
    int m_currentPlayer;

    void clearScreen() const {
#ifdef _WIN32
        std::system("cls");
#else
        std::system("clear");
#endif
    }

    void printBoard() const {
        clearScreen();
        std::cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        std::cout << "Player 1 (X)  -  Player 2 (O)\n\n";

        for (int row = 0; row < 3; ++row) {
            int i = row * 3;
            std::cout << "     ██     ██     \n";
            std::cout << "  " << m_board[i] << "  ██  "
                      << m_board[i + 1] << "  ██  "
                      << m_board[i + 2] << "  \n";
            std::cout << "     ██     ██     \n";
            if (row < 2) {
                std::cout << "███████████████████\n";
            }
        }
        std::cout << "\n";
    }

    bool makeMove(int choice) {
        if (choice < 1 || choice > 9) {
            return false;
        }
        int idx = choice - 1;
        if (m_board[idx] == 'X' || m_board[idx] == 'O') {
            return false;
        }
        m_board[idx] = (m_currentPlayer == 1) ? 'X' : 'O';
        return true;
    }

    // 回傳值：1 表示有人獲勝，0 表示和局，-1 表示遊戲繼續
    int checkStatus() const {
        const int winLines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},  // 橫列
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},  // 直行
            {0, 4, 8}, {2, 4, 6}              // 對角線
        };

        for (int i = 0; i < 8; ++i) {
            int a = winLines[i][0];
            int b = winLines[i][1];
            int c = winLines[i][2];
            if (m_board[a] == m_board[b] && m_board[b] == m_board[c]) {
                return 1;
            }
        }

        for (int i = 0; i < 9; ++i) {
            if (m_board[i] != 'X' && m_board[i] != 'O') {
                return -1;
            }
        }

        return 0;
    }

public:
    TicTacToe() : m_currentPlayer(1) {
        for (int i = 0; i < 9; ++i) {
            m_board[i] = static_cast<char>('1' + i);
        }
    }

    void run() {
        int status = -1;
        int choice = 0;

        while (status == -1) {
            printBoard();
            std::cout << "Player " << m_currentPlayer
                      << ", 請輸入『1~9』的數字：";

            if (!(std::cin >> choice) || !makeMove(choice)) {
                if (std::cin.eof()) {
                    return;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "請重新輸入下一步\n";
                std::cin.get();
                continue;
            }

            status = checkStatus();
            if (status == -1) {
                m_currentPlayer = (m_currentPlayer == 1) ? 2 : 1;
            }
        }

        printBoard();
        if (status == 1) {
            std::cout << "==>Player " << m_currentPlayer << " win\n";
        } else {
            std::cout << "==>Game draw\n";
        }
    }
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    TicTacToe game;
    game.run();
    return 0;
}

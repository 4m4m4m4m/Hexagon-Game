#include "hex.h"
#include <iostream>
#include <fstream>
#include <string>

    std::ofstream outputFile;

    void printBoth(const std::string& text) {
        std::cout << text;
        if (outputFile.is_open()) {
            outputFile << text;
        }
    }

int main(int argc, char *argv[]) {

    // Проверка на количество аргументов
    if (argc < 2) {
        std::cout << "Usage: "  << "<output_file_name>" << std::endl;
        std::cout << "Example: "  << "game_log.txt" << std::endl;
        return 1;
    }

    // Получаем название файла вывода
    std::string filename = argv[1];

    // Открываем файл и кидаем ошибку если не открылся
    outputFile.open(filename);
    if (!outputFile.is_open()) {
        std::cout << "Error: " << filename << " did'n open" << std::endl;
        return 1;
    }

    HexGame game(11); // Доска 11x11
    int size = 11;

    // Человек vs AI
    char human = 'X';
    char ai = 'O';

    int moveCount = 0;

    while (true) {

        moveCount++;

        std::string boardStr;

        // Ход человека
        game.printBoard();

        outputFile << "After move " << moveCount << ":\n";
        outputFile << "  ";
        for (int i = 0; i < game.getSize(); i++) {
            outputFile << i << "   ";
        }
        outputFile << std::endl;
        for (int i = 0; i < game.getSize(); i++) {
            outputFile << i << " ";
            for (int j = 0; j < game.getSize(); j++) {
                outputFile << game.getCell(i, j);
                if (j < game.getSize() - 1) outputFile << " - ";
            }
            outputFile << std::endl;
        }
        outputFile << std::endl;

        int row, col;
        std::cout << "Your move (row col): ";
        std::cin >> row >> col;

        std::string moveInput = "User entered: " + std::to_string(row) + " " + std::to_string(col) + "\n";
        printBoth(moveInput);

        if (std::cin.fail()) {
            printBoth("Invalud input!");
            break;
        }

        if (row >= 0 && row < size && col >= 0 && col < size) {
            game.makeMove(row, col, human);
        }
        else {
            std::cout << "Imposible move!" << std::endl;
            continue;
        }

        if (game.checkWin(human)) {
            printBoth("You won!");
            break;
        }

        // Ход AI
        printBoth("Move AI...");
        Move aiMove = findBestMove(game, 2, ai);

        if (aiMove.row != -1) {
            game.makeMove(aiMove.row, aiMove.col, ai);
            std::cout << "AI moved: " << aiMove.row << " " << aiMove.col << std::endl;
            std::string aiMoveStr = "AI moved: " + std::to_string(aiMove.row) + " " + std::to_string(aiMove.col) + "\n";
        }

        if (game.checkWin(ai)) {
            game.printBoard();
            printBoth("AI win!");
            break;
        }
    }

    return 0;
}
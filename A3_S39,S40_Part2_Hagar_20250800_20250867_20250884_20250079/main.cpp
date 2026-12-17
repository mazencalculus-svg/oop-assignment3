#include "BoardGame_Framework.h"

#include "InfGame.h"
#include "NumGame.h"
#include "PyrGame.h"
#include "MemGame.h"
#include "WordGame.h"
#include "DiaGame.h"
#include "SusBoard.h"
#include "FBFGame.h"
#include "FourInARowGame.h"
#include "FiveByFiveGame.h"
#include "MisGame.h"
#include <iostream>


void play_num() {
    auto ui = std::make_shared<NumConsoleUI>();
    auto board = std::make_shared<NumBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void play_inf() {
    auto ui = std::make_shared<InfConsoleUI>();
    auto board = std::make_shared<InfBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_pyr() {
    auto ui = std::make_shared<PyrConsoleUI>();
    auto board = std::make_shared<PyrBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_mem() {
    auto ui = std::make_shared<MemConsoleUI>();
    auto board = std::make_shared<MemBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_dia() {
    auto ui = std::make_shared<DiaConsoleUI>();
    auto board = std::make_shared<DiaBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_fbf() {
    auto ui = std::make_shared<FBFConsoleUI>();
    auto board = std::make_shared<FBFBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_mis() {
    auto ui = std::make_shared<MisConsoleUI>();
    auto board = std::make_shared<MisBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_sus() {
    auto ui = std::make_shared<SusConsoleUI>();
    auto board = std::make_shared<SusBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_five() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_word() {
    try {
        auto ui = std::make_shared<WordConsoleUI>();
        auto board = std::make_shared<WordBoard>();
        auto players = ui->setup_players();

        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    }
    catch (const std::exception& e) {
        std::cout << e.what() << "\n";
    }
}
void play_four() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. sus gmae\n"
            << "2. four in a row\n"
            << "3. 5x5 tic tac toe\n"
            << "4. word x-o\n"
            << "5. misere x-o\n"
            << "6. dimond x-o\n"
            << "7. 4x4 x-o)\n"
            << "8. Pyramide x-o\n"
            << "9. numurical x-o\n"
            << "11. infinity xo\n"
            << "13. memory xo\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) { 
             if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1 :
         play_sus();
            break;
        case 2:
            play_four();
            break;
       case 3 :
            play_five();
            break;
        case 4 :
            play_word();
            break;
        case 5:
             play_mis();
            break;
       case 6 :
        play_dia();
            break;
        case 7 :
            play_fbf();
             break;
       case 8 :
            play_pyr();
             break;
        case 9 :
            play_num();
            break;
        case 11 :
            play_inf();
            break;
        case 13 :
            play_mem();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        } }
    return 0;
}

#include "BoardGame_Framework.h"

#include "InfGame.h"
#include "NumGame.h"
#include "PyrGame.h"
#include "MemGame.h"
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
int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "8. Pyramide x-o\n"
            << "9. numurical x-o\n"
            << "11. infinity xo)\n"
            << "13. memory xo xo)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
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
        }
    }
    return 0;
}
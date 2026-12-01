// Project UNO: starts a single round of the game

#include <cstdlib>
#include <ctime>

#include "Game.h"
#include "UserInterface.h"

int main()
{
    // Seed the random numbers once so each game is shuffled differently
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    UserInterface ui;
    Game game(ui.chooseNumPlayers());

    game.setup();    // build, shuffle, and deal
    game.run();      // returns once a player wins

    return 0;
}

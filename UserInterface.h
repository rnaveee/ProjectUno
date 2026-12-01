#ifndef USERINTERFACE_H
#define USERINTERFACE_H

#include "Player.h"

#include <iostream>
#include <string>

class UserInterface {
public:
    // Constructors and Destructors
    UserInterface();
    // Postcondition: Creates an interface that is ready to show Turn 1.

    ~UserInterface();
    // Postcondition: The interface is destroyed.

    // Ask how many people are playing
    int chooseNumPlayers();
    // Postcondition: Returns a number from 2 to 4 entered by the user.

    // Let a player look at their starting hand during setup
    void previewHand(const Player& player, bool lastPlayer);
    // Precondition: lastPlayer is true if no other player still has to
    // preview their hand.
    // Postcondition: The hand has been shown if the player asked for it,
    // and the screen has been cleared.

    // Display the menu every round
    int showMenu();
    // Precondition: showPlayerInfo has been called for the current player.
    // Postcondition: Returns 1 to play a card, 2 to draw, or 3 to view
    // cards. The user types 0, 1, or 2.

    // Display the turn number and the top card of the discard pile
    void showPlayerInfo(const Player& player, const Card& topCard, int otherCardCount);
    // Postcondition: The discard pile has been shown. The turn heading is
    // also shown if this is the start of a turn.

    // Display the hand of a player
    void showHand(const Player& player);
    // Postcondition: If the player has drawn cards since showPlayerInfo, the
    // number received is shown and the player is asked whether to see their
    // hand. Otherwise the hand is shown. The screen is cleared after a hand
    // has been shown.

    // Prompt the user to choose a card
    int chooseCard(const Player& player);
    // Postcondition: Returns the 1-based card number entered by the user,
    // or 0 if the input is not the number of a card in the hand.

    // Move on to the next turn
    void passTurn(const std::string& nextPlayerName);
    // Postcondition: The next call to showPlayerInfo starts a new turn.

    // Announce the winner
    void showWinner(const Player& player);
    // Postcondition: The winner and the end of the game have been shown.

    // Display an error or game message
    void showMessage(const std::string& message);
    // Postcondition: message has been shown.

    // Prompt the user for the colour after a Wild card
    cardColor chooseColor(const Player& player);
    // Postcondition: Returns RED, BLUE, GREEN, or YELLOW.

private:
    void clearScreen();
    void waitForEnter(const std::string& prompt);

    int turnNumber;       // number of the turn being played
    bool newTurn;         // true if the turn heading has not been shown yet
    bool screenCleared;   // true if the discard pile is no longer on screen
    int cardsAtMenu;      // hand size when the discard pile was last shown
    Card lastTopCard;     // discard pile card that was last shown
    std::string currentName;   // name of the player at the menu
};

#endif

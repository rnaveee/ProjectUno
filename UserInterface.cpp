#include "UserInterface.h"

#include <cstdlib>

namespace
{
    const int MIN_PLAYERS = 2;
    const int MAX_PLAYERS = 4;

    // Handles one line of input, and exits the game if the input stream gets closed
    std::string readLine()
    {
        std::string line;
        if (!std::getline(std::cin, line))
        {
            std::cout << "\nInput closed. Exiting game." << std::endl;
            std::exit(EXIT_FAILURE);
        }
        return line;
    }

    // Reads a single whole number as input, and sends -1 to handle bad inputs
    int readNumber()
    {
        // Skip leading spaces so that a blank line can be detected
        while (std::cin.peek() == ' ' || std::cin.peek() == '\t' ||
               std::cin.peek() == '\r')
            std::cin.get();

        if (std::cin.peek() == '\n')
        {
            readLine();    // remove the blank line
            return -1;
        }

        int number = 0;
        bool gotNumber = static_cast<bool>(std::cin >> number);

        if (!gotNumber)
            std::cin.clear(); // rerun the cin

        // Remove the rest of the line
        std::string rest = readLine();

        if (!gotNumber || rest != "")
            return -1;

        return number;
    }

    // Repeats the prompt until the user enters a number from low to high
    int askNumber(const std::string& prompt, int low, int high)
    {
        while (true)
        {
            std::cout << prompt << ": ";
            int number = readNumber();

            if (number >= low && number <= high)
                return number;

            std::cout << "Error: Please enter a number from " << low
                      << " to " << high << "\n";
        }
    }

    // Return a colour name
    std::string colorName(cardColor color)
    {
        switch (color)
        {
            case cardColor::RED:    return "Red";
            case cardColor::BLUE:   return "Blue";
            case cardColor::GREEN:  return "Green";
            case cardColor::YELLOW: return "Yellow";
            case cardColor::WILD:   return "Wild";
        }
        return "Unknown";
    }

    // Prints a card. A Wild card that has been given a colour is shown
    // with both its name and the chosen colour.
    void printCard(const Card& card)
    {
        bool isWild = card.getType() == cardType::WILD ||
                      card.getType() == cardType::DRAW_FOUR;

        if (isWild && card.getColor() != cardColor::WILD)
        {
            if (card.getType() == cardType::DRAW_FOUR)
                std::cout << "Wild Draw Four";
            else
                std::cout << "Wild Card";

            std::cout << " (colour: " << colorName(card.getColor()) << ")";
        }
        else
            std::cout << card;
    }

    // Prints a hand on one line, with the cards numbered from 1
    void printCards(const Player& player)
    {
        std::cout << "\nYour cards are: ";
        for (int i = 0; i < player.getNumCards(); i++)
        {
            if (i > 0)
                std::cout << ", ";
            std::cout << "(" << i + 1 << ") ";
            printCard(player.getCard(i));
        }
        std::cout << "\n";
    }
}

UserInterface::UserInterface()
    : turnNumber(0), newTurn(true), screenCleared(false), cardsAtMenu(0) {}

UserInterface::~UserInterface() {}

int UserInterface::chooseNumPlayers()
{
    int numPlayers = askNumber("How many players? (2-4)",
                               MIN_PLAYERS, MAX_PLAYERS);
    clearScreen();
    return numPlayers;
}

void UserInterface::previewHand(const Player& player, bool lastPlayer)
{
    int choice = askNumber(player.getName() +
                           ": Display cards? (0 - no / 1 - yes)", 0, 1);
    if (choice == 1)
        printCards(player);

    if (lastPlayer)
        waitForEnter("Move on to game (enter)");
    else
        waitForEnter("Move on to next player (enter)");

    clearScreen();
}

int UserInterface::showMenu()
{
    // Game numbers the actions from 1, the screen numbers them from 0
    return askNumber(currentName + " - Play a card (0) Draw a card (1) "
                     "View cards (2)", 0, 2) + 1;
}

void UserInterface::showPlayerInfo(const Player& player, const Card& topCard,
                                   int /* otherCardCount: not shown */)
{
    if (newTurn)
    {
        turnNumber++;
        newTurn = false;

        std::string dashes(30, '-');
        std::cout << "\n" << dashes << " Turn " << turnNumber << " "
                  << dashes << "\n";
    }

    lastTopCard = topCard;
    currentName = player.getName();
    cardsAtMenu = player.getNumCards();
    screenCleared = false;

    std::cout << "Discard pile: ";
    printCard(topCard);
    std::cout << "\n";
}

void UserInterface::showHand(const Player& player)
{
    // A larger hand than at the menu means the player has just drawn
    int received = player.getNumCards() - cardsAtMenu;

    if (received > 0)
    {
        cardsAtMenu = player.getNumCards();
        std::cout << "\n" << player.getName() << " - Cards received: "
                  << received << "\n";

        if (askNumber("Display cards? (0 - no / 1 - yes)", 0, 1) == 0)
            return;
    }

    printCards(player);
    waitForEnter("Move on to turn (enter)");
    clearScreen();
}

int UserInterface::chooseCard(const Player& player)
{
    if (screenCleared)
    {
        std::cout << "Discard pile: ";
        printCard(lastTopCard);
        std::cout << "\n";
        screenCleared = false;
    }

    std::cout << "\n" << player.getName() << " - Play a card (";
    for (int i = 1; i <= player.getNumCards(); i++)
    {
        if (i > 1)
            std::cout << ", ";
        std::cout << i;
    }
    std::cout << "): ";

    // Game displays the error if the card does not exist or cannot be played
    int number = readNumber();
    if (number < 1 || number > player.getNumCards())
        return 0;

    return number;
}

void UserInterface::passTurn(const std::string& /* nextPlayerName */)
{
    // Hands are already cleared after viewing, so there is nothing to hide
    newTurn = true;
}

void UserInterface::showWinner(const Player& player)
{
    std::string dashes(29, '-');
    std::cout << "\n" << player.getName() << " wins!\n\n"
              << dashes << " Game End " << dashes << std::endl;
}

void UserInterface::showMessage(const std::string& message)
{
    std::cout << "\n" << message << "\n";
}

cardColor UserInterface::chooseColor(const Player& player)
{
    int choice = askNumber(player.getName() + " - Choose a colour: Red (1) "
                           "Blue (2) Green (3) Yellow (4)", 1, 4);
    switch (choice)
    {
        case 1:  return cardColor::RED;
        case 2:  return cardColor::BLUE;
        case 3:  return cardColor::GREEN;
        default: return cardColor::YELLOW;
    }
}

void UserInterface::clearScreen()
{
#ifdef _WIN32
    std::system("cls");
#else
    // ANSI codes: clear the screen and scrollback, then move to the top
    std::cout << "\033[2J\033[3J\033[H" << std::flush;
#endif
    screenCleared = true;
}

void UserInterface::waitForEnter(const std::string& prompt)
{
    std::cout << prompt << std::flush;
    readLine();
}

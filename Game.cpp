#include "Game.h"

Game::Game()
{
    numPlayers = 2;
    currentPlayer = 0;
    direction = 1;

    // create the players and name them Player 1, Player 2, ...
    players = new Player[numPlayers];
    for (int i = 0; i < numPlayers; i++)
    {
        std::string name = "Player ";
        name = name + char('1' + i);
        players[i].setName(name);
    }
}

Game::Game(int n)
{
    numPlayers = n;
    currentPlayer = 0;
    direction = 1;

    players = new Player[numPlayers];
    for (int i = 0; i < numPlayers; i++)
    {
        std::string name = "Player ";
        name = name + char('1' + i);
        players[i].setName(name);
    }
}

Game::Game(const Game& other)
{
    numPlayers = other.numPlayers;
    currentPlayer = other.currentPlayer;
    direction = other.direction;
    drawPile = other.drawPile;
    discardPile = other.discardPile;
    ui = other.ui;

    // deep copy of the players
    players = new Player[numPlayers];
    for (int i = 0; i < numPlayers; i++)
        players[i] = other.players[i];
}

Game& Game::operator=(const Game& other)
{
    if (this != &other)
    {
        delete [] players;

        numPlayers = other.numPlayers;
        currentPlayer = other.currentPlayer;
        direction = other.direction;
        drawPile = other.drawPile;
        discardPile = other.discardPile;
        ui = other.ui;

        players = new Player[numPlayers];
        for (int i = 0; i < numPlayers; i++)
            players[i] = other.players[i];
    }
    return *this;
}

Game::~Game()
{
    delete [] players;
}

void Game::setup()
{
    drawPile.buildDeck();
    drawPile.shuffle();

    // deal STARTING_HAND_SIZE cards to each player
    for (int i = 0; i < STARTING_HAND_SIZE; i++)
    {
        for (int p = 0; p < numPlayers; p++)
            players[p].drawCard(drawPile.drawTopCard());
    }

    // flip the starting card, it must be a number card
    Card first = drawPile.drawTopCard();
    while (first.getType() != cardType::NUMBER)
    {
        drawPile.addCard(first);   // put it back and reshuffle
        drawPile.shuffle();
        first = drawPile.drawTopCard();
    }
    discardPile.addCard(first);
}

void Game::run()
{
    bool gameOver = false;

    while (!gameOver)
    {
        takeTurn();

        if (checkWinner())
        {
            ui.showWinner(players[currentPlayer]);
            gameOver = true;
        }
        else
        {
            advanceTurn(0);
            ui.passTurn(players[currentPlayer].getName());
        }
    }
}

void Game::takeTurn()
{
    // count the cards held by the other players
    int otherCardCount = 0;
    for (int i = 0; i < numPlayers; i++)
    {
        if (i != currentPlayer)
            otherCardCount = otherCardCount + players[i].getNumCards();
    }

    bool turnOver = false;
    while (!turnOver)
    {
        ui.showPlayerInfo(players[currentPlayer], discardPile.viewTopCard(),
                          otherCardCount);
        int choice = ui.showMenu();

        if (choice == 1)            // play a card
        {
            int index = ui.chooseCard(players[currentPlayer]) - 1;

            if (index < 0 || index >= players[currentPlayer].getNumCards())
                ui.showMessage("Error: That card does not exist. Please take your turn again");
            else if (!isValidPlay(players[currentPlayer].getCard(index)))
                ui.showMessage("Error: Card is unplayable. Please take your turn again");
            else
            {
                playCard(index);
                turnOver = true;
            }
        }
        else if (choice == 2)       // draw a card
        {
            drawUntilPlayable();
            turnOver = true;
        }
        else if (choice == 3)       // view cards, turn does not end
            ui.showHand(players[currentPlayer]);
        else
            ui.showMessage("Error: Please choose 1, 2, or 3");
    }
}

bool Game::isValidPlay(Card card)
{
    Card topCard = discardPile.viewTopCard();

    // must match the top card by colour, number, or symbol, or be a Wild
    if (!card.isValid(topCard))
        return false;

    // Wild Draw Four only if the player has no card of the current colour
    if (card.getType() == cardType::DRAW_FOUR)
    {
        if (players[currentPlayer].hasColor(topCard.getColor()))
            return false;
    }

    return true;
}

void Game::playCard(int cardIndex)
{
    Card played = players[currentPlayer].playCard(cardIndex);
    discardPile.addCard(played);

    // if that was the last card the player wins, so its effect is not applied
    if (players[currentPlayer].hasWon())
        return;

    applyCardEffect(played);
}

void Game::drawUntilPlayable()
{
    bool found = false;
    bool outOfCards = false;

    while (!found && !outOfCards)
    {
        // refill the draw pile from the discard pile if it is empty
        if (drawPile.isEmpty() && discardPile.getNumCards() > 1)
            reshuffleDiscardPile();

        if (drawPile.isEmpty())
            outOfCards = true;
        else
        {
            Card drawn = drawPile.drawTopCard();
            players[currentPlayer].drawCard(drawn);

            if (isValidPlay(drawn))
                found = true;
        }
    }

    if (found)
    {
        // the player now has a playable card, so prompt them to play
        ui.showHand(players[currentPlayer]);

        bool played = false;
        while (!played)
        {
            int index = ui.chooseCard(players[currentPlayer]) - 1;

            if (index < 0 || index >= players[currentPlayer].getNumCards())
                ui.showMessage("Error: That card does not exist. Please choose again");
            else if (!isValidPlay(players[currentPlayer].getCard(index)))
                ui.showMessage("Error: Card is unplayable. Please choose again");
            else
            {
                playCard(index);
                played = true;
            }
        }
    }
    else
        ui.showMessage("There are no cards left to draw. Your turn ends");
}

void Game::applyCardEffect(Card card)
{
    cardType type = card.getType();
    bool skipNext = false;

    if (type == cardType::SKIP)
        skipNext = true;
    else if (type == cardType::REVERSE)
    {
        direction = -direction;
        if (numPlayers == 2)        // acts as a Skip with 2 players
            skipNext = true;
    }
    else if (type == cardType::DRAW_TWO)
    {
        forceDraw(2);
        skipNext = true;
    }
    else if (type == cardType::WILD || type == cardType::DRAW_FOUR)
    {
        // the player chooses a new colour, saved on the top discard card
        cardColor newColor = ui.chooseColor();
        Card top = discardPile.drawTopCard();
        top.setColor(newColor);
        discardPile.addCard(top);

        if (type == cardType::DRAW_FOUR)
        {
            forceDraw(4);
            skipNext = true;
        }
    }
    // number cards have no effect

    // moving onto the skipped player here means run() then moves past them
    if (skipNext)
    {
        int next = (currentPlayer + direction + numPlayers) % numPlayers;
        ui.showMessage(players[next].getName() + " loses their turn");
        advanceTurn(0);
    }
}

void Game::forceDraw(int numCards)
{
    // the next player in the current direction draws the cards
    int next = (currentPlayer + direction + numPlayers) % numPlayers;

    for (int i = 0; i < numCards; i++)
    {
        if (drawPile.isEmpty() && discardPile.getNumCards() > 1)
            reshuffleDiscardPile();

        if (!drawPile.isEmpty())
            players[next].drawCard(drawPile.drawTopCard());
    }
}

void Game::reshuffleDiscardPile()
{
    // keep the top card of the discard pile in place
    Card topCard = discardPile.drawTopCard();

    // move every other card to the draw pile
    while (!discardPile.isEmpty())
    {
        Card c = discardPile.drawTopCard();

        // a Wild goes back to having no colour
        if (c.getType() == cardType::WILD || c.getType() == cardType::DRAW_FOUR)
            c.setColor(cardColor::WILD);

        drawPile.addCard(c);
    }

    drawPile.shuffle();
    discardPile.addCard(topCard);
}

void Game::advanceTurn(int skips)
{
    // move one player per step, wrapping around the players
    for (int i = 0; i <= skips; i++)
        currentPlayer = (currentPlayer + direction + numPlayers) % numPlayers;
}

bool Game::checkWinner()
{
    return players[currentPlayer].hasWon();
}
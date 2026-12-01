#include "UnoDeck.h"
#include <iostream>
#include <new>
#include <cstdlib>
using namespace std;

Deck::Deck() {
    numCards = 0;
    head = nullptr;
}

Deck::Deck(const Deck& d) {
    // start empty, then copy the cards in the same order
    numCards = 0;
    head = nullptr;

    NodePtr tail = nullptr;
    for (NodePtr curr = d.head; curr != nullptr; curr = curr->link) {
        NodePtr n = new Node;
        n->card = curr->card;
        n->link = nullptr;

        if (head == nullptr) {
            head = n;
        }
        else {
            tail -> link = n;
        }

        tail = n;
        numCards++;
    }
}

Deck::~Deck() {
    while (head != nullptr) {
        NodePtr temp = head;
        head = head->link;
        delete temp;
    }
    numCards = 0;
}

Deck& Deck::operator=(const Deck& d) {
    if (this != &d) {
        while (head != nullptr) {
            NodePtr temp = head;
            head = head->link;
            delete temp;
        }
        numCards = 0;

        NodePtr tail = nullptr;
        for (NodePtr curr = d.head; curr != nullptr; curr = curr->link) {
            NodePtr n = new Node;
            n->card = curr->card;
            n->link = nullptr;

            if (head == nullptr) {
                head = n;
            }
            else {
                tail -> link = n;
            }
            tail = n;
            numCards++;
        }
    }
    return *this;
}

int Deck::getNumCards() const {
    return numCards;
}

Card Deck::viewTopCard() const {
    if (head == nullptr) {
        return Card();
    }
    return head->card;
}

Card Deck::drawTopCard () {
    if (head == nullptr) {
        return Card();
    }
    NodePtr temp = head;
    Card top = head->card;
    head = head->link;
    numCards--;
    delete temp;
    return top;
}

bool Deck::addCard (Card c) {
    NodePtr n = new (nothrow) Node;
    if (n == nullptr) {
        return false;
    }

    n -> card = c;
    n -> link = head;

    head = n;
    numCards++;
    return true;
}

bool Deck::isEmpty() const {
    return numCards == 0;
}

void Deck::buildDeck () {
    // start from an empty deck
    while (head != nullptr) {
        NodePtr temp = head;
        head = head->link;
        delete temp;
    }
    numCards = 0;

    cardColor colours [4] = {cardColor::RED, cardColor::BLUE,
                             cardColor::GREEN, cardColor::YELLOW};

    // 25 cards per colour: one 0, two each of 1-9, and two of each action
    for (int c = 0; c < 4; c++) {
        addCard (Card(colours[c], cardType::NUMBER, 0));

        for (int v = 1; v <= 9; v++) {
            addCard (Card(colours[c], cardType::NUMBER, v));
            addCard (Card(colours[c], cardType::NUMBER, v));
        }
        for (int i = 0; i < 2; i++) {
            addCard (Card(colours[c], cardType::SKIP));
            addCard (Card(colours[c], cardType::REVERSE));
            addCard (Card(colours[c], cardType::DRAW_TWO));
        }
    }

    // 8 Wild cards, which have no colour until one is chosen
    for (int i = 0; i < 4; i++) {
        addCard (Card(cardColor::WILD, cardType::WILD));
        addCard (Card(cardColor::WILD, cardType::DRAW_FOUR));
    }
}

void Deck::printDeck() const {
    if (head == nullptr) {
        cout << "EMPTY DECK" << endl;
        return;
    }
    for (NodePtr curr = head; curr != nullptr; curr = curr->link) {
        cout << curr->card << endl;
    }
}

void Deck::shuffle() {
    if (numCards < 2) return;

    Card* cards = new Card[numCards];

    int i = 0;

    for (NodePtr curr = head; curr != nullptr; curr = curr->link) {
        cards[i++] = curr->card;
    }

    for (int j = numCards - 1; j > 0; j--) {
        int k = rand() % (j + 1);

        Card temp = cards[j];
        cards[j] = cards[k];
        cards[k] = temp;
    }

    i = 0;

    for (NodePtr curr = head; curr != nullptr; curr = curr->link) {
        curr->card = cards[i++];
    }

    delete[] cards;
}

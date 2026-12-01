#include <iostream>
#include "Player.h"

using namespace std;

Player::Player () {
    numCards = 0;
    name = "";
    head = nullptr;
}

Player::Player (string name) {
    numCards = 0;
    this->name = name;
    head = nullptr;
}

Player::Player (const Player& other) {
    // start with an empty hand, then copy the cards in the same order
    numCards = 0;
    name = other.name;
    head = nullptr;

    for (NodePtr curr = other.head; curr != nullptr; curr = curr -> link) {
        drawCard(curr -> card);
    }
}

Player& Player::operator= (const Player& other) {
    if (this != &other) {
        // release the old hand
        while (head != nullptr) {
            NodePtr temp = head;
            head = head -> link;
            delete temp;
        }
        numCards = 0;

        name = other.name;
        for (NodePtr curr = other.head; curr != nullptr; curr = curr -> link) {
            drawCard(curr -> card);
        }
    }
    return *this;
}

Player::~Player () {
    while (head != nullptr) {
        NodePtr temp = head;
        head = head -> link;
        delete temp;
    }
    numCards = 0;
}

void Player::setName (string newName) {
    name = newName;
}

void Player::drawCard (const Card& card) {
    NodePtr n = new Node;
    n -> card = card;
    n -> link = nullptr;

    // add to the end, so the newest card is shown last
    if (head == nullptr) {
        head = n;
    }
    else {
        NodePtr last = head;
        while (last -> link != nullptr) {
            last = last -> link;
        }
        last -> link = n;
    }
    numCards++;
}

void Player::displayHand () const {
    if (head == nullptr) {
        cout << "NO CARDS" << endl;
        return;
    }
    int i = 1;
    for (NodePtr curr = head; curr != nullptr; curr = curr -> link) {
        cout << i << ": " << curr -> card << endl;
        i++;
    }
}

Card Player::playCard (int index) {
    if (index < 0 || index >= numCards) {
        return Card();
    }

    NodePtr curr = head;
    NodePtr prev = nullptr;
    for (int i = 0; i < index; i++) {
        prev = curr;
        curr = curr -> link;
    }

    if (prev == nullptr) {
        head = curr->link;
    }
    else {
        prev->link = curr->link;
    }

    Card played = curr->card;
    delete curr;
    numCards--;
    return played;
}

Card Player::getCard (int index) const {
    if (index < 0 || index >= numCards) {
        return Card();
    }

    NodePtr curr = head;
    for (int i = 0; i < index; i++) {
        curr = curr -> link;
    }
    return curr -> card;
}

int Player::getNumCards () const {
    return numCards;
}

bool Player::isValidPlay (int index, const Card& topCard) const {
    if (index < 0 || index >= numCards) {
        return false;
    }

    return getCard(index).isValid(topCard);
}

bool Player::hasPlayableCard(const Card& card) const {
    for (NodePtr curr = head; curr != nullptr; curr = curr -> link) {
        if (curr->card.isValid(card)) {
            return true;
        }
    }
    return false;
}

bool Player::hasColor (cardColor c) const {
    for (NodePtr curr = head; curr != nullptr; curr = curr -> link) {
        if (curr->card.getColor() == c) {
            return true;
        }
    }
    return false;
}

bool Player::hasWon () const {
    return numCards == 0;
}

string Player::getName () const {
    return name;
}

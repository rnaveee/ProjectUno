#include "UnoCard.h"

// Default constructor using member initializer list
Card::Card() : color(cardColor::RED), type(cardType::NUMBER), number(0) {}

// Parameterized constructor using member initializer list
Card::Card(cardColor c, cardType t, int num) : color(c), type(t), number(num) {}

// Destructor (empty, as there is no dynamic memory to clean up in this class)
Card::~Card() {}

// Getters
cardColor Card::getColor() const { 
    return color; 
}

cardType Card::getType() const { 
    return type; 
}

int Card::getNumber() const { 
    return number; 
}

// Setter
void Card::setColor(cardColor newColor) {
    color = newColor;
}

// Validity check for playing a card
bool Card::isValid(const Card& topCard) const {
    // 1. Wild cards can be placed on any card
    if (this->type == cardType::WILD || this->type == cardType::DRAW_FOUR || this->color == cardColor::WILD) {
        return true;
    }
    
    // 2. Colors match
    if (this->color == topCard.getColor()) {
        return true;
    }
    
    // 3. Both are NUMBER cards with the same exact number
    if (this->type == cardType::NUMBER && topCard.getType() == cardType::NUMBER && this->number == topCard.getNumber()) {
        return true;
    }
    
    // 4. Both are the same action card (e.g., Skip on a Skip, Reverse on a Reverse)
    if (this->type != cardType::NUMBER && this->type == topCard.getType()) {
        return true;
    }
    
    return false;
}

// Overloaded insertion operator for clean terminal output
std::ostream& operator<<(std::ostream& os, const Card& card) {
    std::string colorStr;
    switch (card.color) {
        case cardColor::RED:    colorStr = "Red"; break;
        case cardColor::BLUE:   colorStr = "Blue"; break;
        case cardColor::GREEN:  colorStr = "Green"; break;
        case cardColor::YELLOW: colorStr = "Yellow"; break;
        case cardColor::WILD:   colorStr = "Wild"; break;
    }

    bool isWild = (card.type == cardType::WILD || card.type == cardType::DRAW_FOUR);

    if (isWild && card.color != cardColor::WILD) {
        // Wild that has been given a colour: "Wild Card (colour: Red)"
        os << (card.type == cardType::DRAW_FOUR ? "Wild Draw Four" : "Wild Card")
           << " (colour: " << colorStr << ")";
    } else if (card.type == cardType::NUMBER) {
        // Output format: "Red 7"
        os << colorStr << " " << card.number;
    } else {
        std::string typeStr;
        switch (card.type) {
            case cardType::SKIP:      typeStr = "Skip"; break;
            case cardType::REVERSE:   typeStr = "Reverse"; break;
            case cardType::DRAW_TWO:  typeStr = "Draw Two"; break;
            case cardType::WILD:      typeStr = "Card"; break; // Pairs with "Wild" for "Wild Card"
            case cardType::DRAW_FOUR: typeStr = "Draw Four"; break;
            default: break;
        }
        // Output format: "Blue Skip" or "Wild Draw Four"
        os << colorStr << " " << typeStr;
    }
    
    return os;
}

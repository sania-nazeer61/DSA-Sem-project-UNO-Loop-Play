
#ifndef DECK_H
#define DECK_H

#include "Card.h"
#include "LinkedList.h"
#include "Stack.h"

class Deck
{
private:
    Card cards[108];
    int totalCards;

public:
    Deck();

    

    void createDeck();
    void shuffleDeck();
    void displayDeck();
    void distributeCards(LinkedList hands[], int players);
void fillDrawPile(Stack &drawPile);
};

#endif

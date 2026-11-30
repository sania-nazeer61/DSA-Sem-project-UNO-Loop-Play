
#ifndef POWERCARDS_H
#define POWERCARDS_H

#include "LinkedList.h"
#include "Stack.h"

class PowerCards
{
public:

    bool isPowerCard(Card c);

    void skipPlayer(int &currentPlayer, int totalPlayers);

    void reverseDirection(int &direction);

    void drawTwoCards(LinkedList &nextPlayer, Stack &drawPile);
};

#endif


#include "PowerCards.h"

// Check if card is a power card
bool PowerCards::isPowerCard(Card c)
{
    string value = c.getValue();

    if (value == "Skip" ||
        value == "Reverse" ||
        value == "Draw Two" ||
        value == "Wild Draw Four")
    {
        return true;
    }

    return false;
}

// Skip the next player
void PowerCards::skipPlayer(int &currentPlayer, int totalPlayers)
{
    currentPlayer = (currentPlayer + 1) % totalPlayers;
}

// Reverse playing direction
void PowerCards::reverseDirection(int &direction)
{
    direction = direction * -1;
}

// Give two cards to the next player
void PowerCards::drawTwoCards(LinkedList &nextPlayer, Stack &drawPile)
{
    for (int i = 0; i < 2; i++)
    {
        if (!drawPile.isEmpty())
        {
            Card c = drawPile.pop();
            nextPlayer.addCard(c);
        }
    }
}

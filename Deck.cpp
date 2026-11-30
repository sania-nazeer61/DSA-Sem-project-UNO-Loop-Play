
#include "Deck.h"
#include <cstdlib>
#include <ctime>

// Constructor
Deck::Deck()
{
    totalCards = 0;
}

// Create UNO cards
void Deck::createDeck()
{
    string colors[4] = {"Red", "Blue", "Green", "Yellow"};

    // Add number cards
    for (int i = 0; i < 4; i++)
    {
        cards[totalCards++] = Card(colors[i], "0");

        for (int j = 1; j <= 9; j++)
        {
            cards[totalCards++] = Card(colors[i], to_string(j));
            cards[totalCards++] = Card(colors[i], to_string(j));
        }
    }

    // Add action cards
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            cards[totalCards++] = Card(colors[i], "Skip");
            cards[totalCards++] = Card(colors[i], "Reverse");
            cards[totalCards++] = Card(colors[i], "Draw Two");
        }
    }

    // Add wild cards
    for (int i = 0; i < 4; i++)
    {
        cards[totalCards++] = Card("Wild", "Wild");
        cards[totalCards++] = Card("Wild", "Wild Draw Four");
    }
}

// Shuffle cards
void Deck::shuffleDeck()
{
    srand(time(0));

    for (int i = totalCards - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        Card temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

// Display deck
void Deck::displayDeck()
{
    for (int i = 0; i < totalCards; i++)
    {
        cards[i].displayCard();
        cout << endl;
    }

    cout << "Total Cards: " << totalCards << endl;
}

// Distribute 7 cards to each player
void Deck::distributeCards(LinkedList hands[], int players)
{
    int index = 0;

    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < players; j++)
        {
            hands[j].addCard(cards[index]);
            index++;
        }
    }

    totalCards = index;
}

// Fill Draw Pile with remaining cards
void Deck::fillDrawPile(Stack &drawPile)
{
    for (int i = totalCards; i < 108; i++)
    {
        drawPile.push(cards[i]);
    }
}

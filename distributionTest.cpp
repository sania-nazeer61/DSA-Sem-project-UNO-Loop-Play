
#include "Deck.h"

int main()
{
    Deck myDeck;

    LinkedList hands[2];
    Stack drawPile;

    // Create and shuffle deck
    myDeck.createDeck();
    myDeck.shuffleDeck();

    // Distribute 7 cards to each player
    myDeck.distributeCards(hands, 2);

    // Fill remaining cards in Draw Pile
    myDeck.fillDrawPile(drawPile);

    // Display Player 1's hand
    cout << "Player 1:" << endl;
    hands[0].displayHand();
    cout << "Total Cards: " << hands[0].countCards() << endl;

    // Display Player 2's hand
    cout << "\nPlayer 2:" << endl;
    hands[1].displayHand();
    cout << "Total Cards: " << hands[1].countCards() << endl;

    // Display Draw Pile
    cout << "\nDraw Pile Cards: " << drawPile.size() << endl;

    return 0;
}

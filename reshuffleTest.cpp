
#include "Stack.h"

int main()
{
    Stack drawPile;
    Stack discardPile;

    // Add cards to Discard Pile
    discardPile.push(Card("Red", "5"));
    discardPile.push(Card("Blue", "8"));
    discardPile.push(Card("Green", "Skip"));
    discardPile.push(Card("Yellow", "2"));

    cout << "Before Reshuffling:" << endl;
    cout << "Draw Pile: " << drawPile.size() << endl;
    cout << "Discard Pile: " << discardPile.size() << endl;

    // Reshuffle cards
    drawPile.reshuffle(discardPile);

    cout << "\nAfter Reshuffling:" << endl;
    cout << "Draw Pile: " << drawPile.size() << endl;
    cout << "Discard Pile: " << discardPile.size() << endl;

    cout << "\nTop Discard Card: ";
    discardPile.peek().displayCard();

    cout << endl;

    return 0;
}

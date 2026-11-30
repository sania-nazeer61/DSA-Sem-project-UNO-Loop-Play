
#include "Stack.h"

int main()
{
    Stack drawPile;
    Stack discardPile;

    // Add cards to both piles
    drawPile.push(Card("Blue", "3"));
    discardPile.push(Card("Red", "5"));
    discardPile.push(Card("Green", "Skip"));

    cout << "Before Reshuffling:" << endl;
    cout << "Draw Pile: " << drawPile.size() << endl;
    cout << "Discard Pile: " << discardPile.size() << endl;

    drawPile.reshuffle(discardPile);

    cout << "\nAfter Reshuffling:" << endl;
    cout << "Draw Pile: " << drawPile.size() << endl;
    cout << "Discard Pile: " << discardPile.size() << endl;

    return 0;
}

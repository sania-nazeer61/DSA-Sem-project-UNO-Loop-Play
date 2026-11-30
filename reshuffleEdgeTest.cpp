
#include "Stack.h"

int main()
{
    Stack drawPile;
    Stack discardPile;

    discardPile.push(Card("Red", "5"));

    cout << "Before Reshuffling:" << endl;
    cout << "Draw Pile: " << drawPile.size() << endl;
    cout << "Discard Pile: " << discardPile.size() << endl;

    drawPile.reshuffle(discardPile);

    cout << "\nAfter Reshuffling:" << endl;
    cout << "Draw Pile: " << drawPile.size() << endl;
    cout << "Discard Pile: " << discardPile.size() << endl;

    cout << "Top Discard Card: ";
    discardPile.peek().displayCard();

    cout << endl;

    return 0;
}

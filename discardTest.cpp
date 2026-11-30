
#include "Stack.h"

int main()
{
    Stack drawPile;
    Stack discardPile;

    // Add cards to Draw Pile
    drawPile.push(Card("Red", "5"));
    drawPile.push(Card("Blue", "8"));
    drawPile.push(Card("Green", "Skip"));

    cout << "Draw Pile Cards: " << drawPile.size() << endl;

    // Draw top card and move it to Discard Pile
    Card c = drawPile.pop();
    discardPile.push(c);

    cout << "\nTop Discard Card: ";
    discardPile.peek().displayCard();

    cout << "\n\nRemaining Draw Pile: "
         << drawPile.size() << endl;

    cout << "Discard Pile: "
         << discardPile.size() << endl;

    return 0;
}

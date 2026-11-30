
#include "Stack.h"

int main()
{
    Stack drawPile;

    drawPile.push(Card("Red", "5"));
    drawPile.push(Card("Blue", "Skip"));
    drawPile.push(Card("Green", "2"));

    cout << "Total Cards: " << drawPile.size() << endl;

    cout << "Top Card: ";
    drawPile.peek().displayCard();
    cout << endl;

    cout << "Drawing Card: ";
    drawPile.pop().displayCard();
    cout << endl;

    cout << "Cards Remaining: " << drawPile.size() << endl;

    return 0;
}


#include "Card.h"

int main()
{
    Card c1("Red", "5");
    Card c2("Blue", "Skip");

    cout << "UNO Cards:" << endl;

    c1.displayCard();
    cout << endl;

    c2.displayCard();
    cout << endl;

    return 0;
}

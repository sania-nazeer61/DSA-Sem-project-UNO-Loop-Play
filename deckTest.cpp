
#include "Deck.h"

int main()
{
    Deck myDeck;

    myDeck.createDeck();

    cout << "UNO Deck Before Shuffling:" << endl;
    myDeck.displayDeck();

    myDeck.shuffleDeck();

    cout << "\nUNO Deck After Shuffling:" << endl;
    myDeck.displayDeck();

    return 0;
}


#include "LinkedList.h"

int main()
{
    LinkedList hand;

    // Adding cards
    hand.addCard(Card("Red", "5"));
    hand.addCard(Card("Blue", "Skip"));
    hand.addCard(Card("Green", "2"));

    // Display cards
    cout << "Player's Hand:" << endl;
    hand.displayHand();

    // Count cards
    cout << "Total Cards: " << hand.countCards() << endl;

    // Search card
    if (hand.searchCard("Blue", "Skip"))
    {
        cout << "Card Found!" << endl;
    }
    else
    {
        cout << "Card Not Found!" << endl;
    }

    // Remove second card
    hand.removeCard(2);

    cout << "\nAfter Removing Card:" << endl;
    hand.displayHand();

    cout << "Total Cards: " << hand.countCards() << endl;

    return 0;
}

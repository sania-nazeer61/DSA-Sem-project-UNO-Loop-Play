
#include "LinkedList.h"

int main()
{
    LinkedList hand;

    // Add cards to player's hand
    hand.addCard(Card("Red", "8"));
    hand.addCard(Card("Blue", "5"));
    hand.addCard(Card("Wild", "Wild"));
    hand.addCard(Card("Green", "3"));

    cout << "Player's Hand:" << endl;
    hand.displayHand();

    // Top discard card
    string topColor = "Red";
    string topValue = "5";

    cout << "\nTop Discard Card: Red 5" << endl;

    // Test matching cards
    for (int i = 1; i <= hand.countCards(); i++)
    {
        cout << "Card " << i << ": ";

        if (hand.canPlayCard(i, topColor, topValue))
        {
            cout << "Can Play" << endl;
        }
        else
        {
            cout << "Cannot Play" << endl;
        }
    }

    return 0;
}

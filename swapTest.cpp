
#include "LinkedList.h"

int main()
{
    LinkedList player1;
    LinkedList player2;

    // Player 1 cards
    player1.addCard(Card("Red", "5"));
    player1.addCard(Card("Blue", "Skip"));
    player1.addCard(Card("Green", "2"));

    // Player 2 cards
    player2.addCard(Card("Yellow", "8"));
    player2.addCard(Card("Wild", "Wild"));

    cout << "Before Swapping:" << endl;

    cout << "\nPlayer 1:" << endl;
    player1.displayHand();

    cout << "\nPlayer 2:" << endl;
    player2.displayHand();

    // Swap hands
    player1.swapHands(player2);

    cout << "\nAfter Swapping:" << endl;

    cout << "\nPlayer 1:" << endl;
    player1.displayHand();

    cout << "\nPlayer 2:" << endl;
    player2.displayHand();

    return 0;
}

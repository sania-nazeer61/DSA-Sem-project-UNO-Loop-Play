
#include "PowerCards.h"

int main()
{
    PowerCards power;

    // Test 1: Check power card
    Card c1("Red", "Skip");

    if (power.isPowerCard(c1))
        cout << "Skip is a Power Card!" << endl;

    // Test 2: Reverse direction
    int direction = 1;

    power.reverseDirection(direction);

    cout << "Direction after Reverse: " << direction << endl;

    // Test 3: Skip player
    int currentPlayer = 0;
    int totalPlayers = 4;

    power.skipPlayer(currentPlayer, totalPlayers);

    cout << "Current Player after Skip: "
         << currentPlayer << endl;

    // Test 4: Draw Two
    Stack drawPile;
    LinkedList player;

    drawPile.push(Card("Blue", "5"));
    drawPile.push(Card("Green", "8"));
    drawPile.push(Card("Red", "2"));

    power.drawTwoCards(player, drawPile);

    cout << "Cards in Player's Hand: "
         << player.countCards() << endl;

    cout << "Cards Remaining in Draw Pile: "
         << drawPile.size() << endl;

    return 0;
}

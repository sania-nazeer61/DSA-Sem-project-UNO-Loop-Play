
#include "Deck.h"
#include "PowerCards.h"

int main()
{
    // Create players and piles
    LinkedList hands[2];
    Stack drawPile;
    Stack discardPile;

    Deck deck;
    PowerCards power;

    // Step 1: Create and shuffle deck
    deck.createDeck();
    deck.shuffleDeck();

    cout << "UNO BACKEND TEST" << endl;
    cout << "------------------------" << endl;

    // Step 2: Distribute cards
    deck.distributeCards(hands, 2);
    deck.fillDrawPile(drawPile);

    cout << "\nCards distributed successfully!" << endl;
    cout << "Player 1 cards: " << hands[0].countCards() << endl;
    cout << "Player 2 cards: " << hands[1].countCards() << endl;
    cout << "Draw Pile cards: " << drawPile.size() << endl;

    // Step 3: Start discard pile
    Card firstCard = drawPile.pop();
    discardPile.push(firstCard);

    cout << "\nStarting Discard Card: ";
    discardPile.peek().displayCard();
    cout << endl;

    // Step 4: Test card matching
    Card topCard = discardPile.peek();

    cout << "\nCard Matching Test: ";
    if (hands[0].canPlayCard(
        1, topCard.getColor(), topCard.getValue()))
    {
        cout << "First card in Player 1's hand is playable." << endl;
    }
    else
    {
        cout << "First card in Player 1's hand is not playable." << endl;
    }

    // Step 5: Test Power Cards
    Card skipCard("Red", "Skip");

    cout << "\nPower Card Test: ";
    if (power.isPowerCard(skipCard))
        cout << "Skip is a Power Card!" << endl;

    int direction = 1;
    power.reverseDirection(direction);

    cout << "Direction after Reverse: " << direction << endl;

    // Step 6: Test drawing two cards
    power.drawTwoCards(hands[1], drawPile);

    cout << "Player 2 cards after Draw Two: "
         << hands[1].countCards() << endl;

    cout << "\nRemaining Draw Pile: "
         << drawPile.size() << endl;

    cout << "\nBACKEND TEST COMPLETED!" << endl;

    return 0;
}

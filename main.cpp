
#include <iostream>
#include <string>
#include "Card.h"
#include "LinkedList.h"
#include "Stack.h"
#include "Deck.h"
#include "PowerCards.h"
#include "Player.h"
#include "CircularLinkedList.h"
#include "TurnManager.h"
#include "Scoreboard.h"
#include "MoveHistory.h"

using namespace std;

int main()
{
    cout << "=================================" << endl;
    cout << "       UNO: LOOP & PLAY" << endl;
    cout << "=================================" << endl;

    CircularLinkedList players;

    int totalPlayers;

    cout << "\nEnter number of players (2-4): ";
    cin >> totalPlayers;

    if (totalPlayers < 2 || totalPlayers > 4)
    {
        cout << "Invalid number of players!" << endl;
        return 0;
    }

    // Create players
    for (int i = 0; i < totalPlayers; i++)
    {
        string name;
        char choice;

        cout << "\nEnter Player " << i + 1 << " name: ";
        cin >> name;

        cout << "Is this player a computer? (y/n): ";
        cin >> choice;

        bool computer = (choice == 'y' || choice == 'Y');

        players.addPlayer(name, computer);
    }

    cout << "\n===== PLAYERS CREATED =====" << endl;
    players.displayPlayers();

    // Create and shuffle UNO deck
    Deck deck;
    deck.createDeck();
    deck.shuffleDeck();

    cout << "\nUNO deck created and shuffled successfully!" << endl;

    // Create player hands
    LinkedList hands[4];

    // Distribute 7 cards to each player
    deck.distributeCards(hands, totalPlayers);

    // Create Draw and Discard piles
    Stack drawPile;
    Stack discardPile;

    deck.fillDrawPile(drawPile);

    // Place first card in Discard Pile
    if (!drawPile.isEmpty())
    {
        Card firstCard = drawPile.pop();
        discardPile.push(firstCard);
    }

    cout << "\n===== CARDS DISTRIBUTED =====" << endl;

    for (int i = 0; i < totalPlayers; i++)
    {
        cout << "\n" << players.getPlayerAt(i)->getName()
             << " has " << hands[i].countCards()
             << " cards." << endl;
    }

    cout << "\nDraw Pile: " << drawPile.size() << " cards." << endl;
    cout << "Discard Pile: " << discardPile.size() << " card." << endl;

    // Initialize game management modules
    TurnManager turnManager(players);
    PowerCards powerCards;
    Scoreboard scoreboard;
    MoveHistory history;

    int moveNumber = 0;

    cout << "\n===== GAME MANAGEMENT READY =====" << endl;
    turnManager.displayCurrentTurn();

    // Main game loop
    bool gameOver = false;

    while (!gameOver)
    {
        Player* current = turnManager.getCurrentPlayer();

        if (current == NULL)
        {
            cout << "No current player!" << endl;
            break;
        }

        cout << "\n============================" << endl;
        turnManager.displayCurrentTurn();
        cout << "============================" << endl;

        // Find current player's hand
        int playerIndex = -1;

        for (int i = 0; i < totalPlayers; i++)
        {
            if (players.getPlayerAt(i)->getName() == current->getName())
            {
                playerIndex = i;
                break;
            }
        }

        if (playerIndex == -1)
        {
            break;
        }

        cout << "\nYour cards:" << endl;
        hands[playerIndex].displayHand();

        cout << "\nTop Discard Card: ";
        discardPile.peek().displayCard();
        cout << endl;

        cout << "\nChoose card position (0 to draw a card): ";

        int choice;
        cin >> choice;

        // Normal card draw with automatic reshuffling
        if (choice == 0)
        {
            if (drawPile.isEmpty())
            {
                cout << "\nDraw Pile is empty! Reshuffling..." << endl;
                drawPile.reshuffle(discardPile);
            }

            if (!drawPile.isEmpty())
            {
                Card drawnCard = drawPile.pop();
                hands[playerIndex].addCard(drawnCard);

                cout << "You drew: ";
                drawnCard.displayCard();
                cout << endl;
            }
            else
            {
                cout << "No cards available to draw!" << endl;
            }

            turnManager.nextTurn();
            continue;
        }

        // Validate card position
        if (choice < 1 || choice > hands[playerIndex].countCards())
        {
            cout << "Invalid card position!" << endl;
            continue;
        }

        Card selectedCard = hands[playerIndex].getCard(choice);
        Card topCard = discardPile.peek();

        // Check if card can be played
        if (!hands[playerIndex].canPlayCard(
                choice,
                topCard.getColor(),
                topCard.getValue()))
        {
            cout << "Invalid move! Choose a matching card." << endl;
            continue;
        }

        cout << "\nYou played: ";
        selectedCard.displayCard();
        cout << endl;

        // Remove card from hand
        hands[playerIndex].removeCard(choice);

        // Add played card to discard pile
        discardPile.push(selectedCard);

        // Wild card color selection
        if (selectedCard.getColor() == "Wild")
        {
            string chosenColor;

            while (true)
            {
                cout << "\nChoose a color (Red, Blue, Green, Yellow): ";
                cin >> chosenColor;

                if (chosenColor == "Red" ||
                    chosenColor == "Blue" ||
                    chosenColor == "Green" ||
                    chosenColor == "Yellow")
                {
                    break;
                }

                cout << "Invalid color! Please choose again." << endl;
            }

            discardPile.pop();

            Card wildCard(chosenColor, selectedCard.getValue());
            discardPile.push(wildCard);

            cout << "New color is: " << chosenColor << endl;
        }

        // Record move in history
        moveNumber++;

        history.pushMove(
            current->getName(),
            selectedCard.getColor(),
            selectedCard.getValue(),
            moveNumber
        );

        // Check winning condition
        if (hands[playerIndex].countCards() == 0)
        {
            cout << "\n=================================" << endl;
            cout << current->getName() << " WINS THE GAME!" << endl;
            cout << "=================================" << endl;

            scoreboard.addScore(current, 50);
            gameOver = true;
            break;
        }

        // Handle Skip card
        if (selectedCard.getValue() == "Skip")
        {
            cout << "Skip card played!" << endl;

            turnManager.skipTurn();
        }

        // Handle Wild Draw Four
        else if (selectedCard.getValue() == "Wild Draw Four")
        {
            cout << "Wild Draw Four played!" << endl;

            turnManager.nextTurn();

            Player* nextPlayer = turnManager.getCurrentPlayer();
            int nextIndex = -1;

            for (int i = 0; i < totalPlayers; i++)
            {
                if (players.getPlayerAt(i) == nextPlayer)
                {
                    nextIndex = i;
                    break;
                }
            }

            int cardsDrawn = 0;

            if (nextIndex != -1)
            {
                for (int i = 0; i < 4; i++)
                {
                    // Reshuffle if Draw Pile is empty
                    if (drawPile.isEmpty())
                    {
                        cout << "Draw Pile empty! Reshuffling..." << endl;
                        drawPile.reshuffle(discardPile);
                    }

                    if (drawPile.isEmpty())
                    {
                        break;
                    }

                    Card drawnCard = drawPile.pop();
                    hands[nextIndex].addCard(drawnCard);
                    cardsDrawn++;
                }

                cout << nextPlayer->getName()
                     << " drew " << cardsDrawn
                     << " cards and loses their turn!" << endl;
            }

            turnManager.nextTurn();
        }

        // Handle Draw Two
        else if (selectedCard.getValue() == "Draw Two")
        {
            cout << "Draw Two card played!" << endl;

            turnManager.nextTurn();

            Player* nextPlayer = turnManager.getCurrentPlayer();
            int nextIndex = -1;

            for (int i = 0; i < totalPlayers; i++)
            {
                if (players.getPlayerAt(i) == nextPlayer)
                {
                    nextIndex = i;
                    break;
                }
            }

            int cardsDrawn = 0;

            if (nextIndex != -1)
            {
                for (int i = 0; i < 2; i++)
                {
                    // Reshuffle if Draw Pile is empty
                    if (drawPile.isEmpty())
                    {
                        cout << "Draw Pile empty! Reshuffling..." << endl;
                        drawPile.reshuffle(discardPile);
                    }

                    if (drawPile.isEmpty())
                    {
                        break;
                    }

                    Card drawnCard = drawPile.pop();
                    hands[nextIndex].addCard(drawnCard);
                    cardsDrawn++;
                }

                cout << nextPlayer->getName()
                     << " drew " << cardsDrawn
                     << " cards and loses their turn!" << endl;
            }

            turnManager.nextTurn();
        }

        // Handle Reverse card
        else if (selectedCard.getValue() == "Reverse")
        {
            cout << "Reverse card played!" << endl;

            turnManager.reverseDirection();

            if (totalPlayers == 2)
            {
                // In a 2-player game, Reverse acts like Skip
                turnManager.skipTurn();
            }
            else
            {
                turnManager.nextTurn();
            }
        }

        // Normal card
        else
        {
            turnManager.nextTurn();
        }
    }

    // Final scoreboard
    cout << "\n===== FINAL SCOREBOARD =====" << endl;

    scoreboard.displayScores(players);
    scoreboard.displayRanking(players);

    // Game history
    cout << "\n===== GAME HISTORY =====" << endl;

    history.displayHistory();

    return 0;
}

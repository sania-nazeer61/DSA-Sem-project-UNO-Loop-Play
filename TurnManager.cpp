#include "TurnManager.h"

// Constructor
TurnManager::TurnManager(CircularLinkedList &list)
{
    players = &list;
    direction = 1;
}

// Move to next player
void TurnManager::nextTurn()
{
    if (direction == 1)
    {
        players->moveNext();
    }
    else
    {
        players->movePrevious();
    }
}

// Skip the next player
void TurnManager::skipTurn(){
    nextTurn();
    nextTurn();
}

// Reverse direction
void TurnManager::reverseDirection()
{
    direction = direction * -1;
}

// Get current player
Player* TurnManager::getCurrentPlayer()
{
    return players->getCurrentPlayer();
}

// Display current turn
void TurnManager::displayCurrentTurn()
{
    Player* p = getCurrentPlayer();

    if (p != NULL)
    {
        cout << "\nCurrent Turn: "
             << p->getName() << endl;
    }
}


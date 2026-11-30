#ifndef TURNMANAGER_H
#define TURNMANAGER_H
#include "CircularLinkedList.h"

class TurnManager{
private:
    CircularLinkedList* players;
    int direction;
public:
    TurnManager(CircularLinkedList &list);

    void nextTurn();
    void skipTurn();
    void reverseDirection();

    Player* getCurrentPlayer();

    void displayCurrentTurn();
};
#endif


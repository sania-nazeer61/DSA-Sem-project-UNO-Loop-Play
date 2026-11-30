#ifndef CIRCULARLINKEDLIST_H
#define CIRCULARLINKEDLIST_H

#include <string>
#include "Player.h"

using namespace std;

class CircularLinkedList {
private:

    struct Node {
        Player player;
        Node* next;

        Node(string name, bool computer) {
            player = Player(name, computer);
            next = NULL;
        }
    };

    Node* head;
    Node* current;
    int totalPlayers;

public:
    CircularLinkedList();

    void addPlayer(string name, bool computer);
    void displayPlayers();

    int countPlayers();
    bool isEmpty();

    void moveNext();
    void movePrevious();

    Player* getCurrentPlayer();
    Player* getPlayerAt(int position);
};

#endif

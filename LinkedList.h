
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Card.h"

class LinkedList
{
private:

    struct Node
    {
        Card card;
        Node* next;

        Node(Card c)
        {
            card = c;
            next = NULL;
        }
    };

    Node* head;
    int totalCards;

public:

    LinkedList();

    void addCard(Card c);
    void displayHand();
    int countCards();
    bool searchCard(string color, string value);
    void removeCard(int position);
    bool canPlayCard(int position, string topColor, string topValue);
    void swapHands(LinkedList &other);
    Card getCard(int position);
};

#endif

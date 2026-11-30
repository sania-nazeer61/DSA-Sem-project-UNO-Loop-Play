
#ifndef STACK_H
#define STACK_H

#include "Card.h"

class Stack
{
private:

    Card cards[200];
    int top;

public:

    Stack();

    void push(Card c);
    Card pop();
    Card peek();

    bool isEmpty();
    bool isFull();

    int size();
    void reshuffle(Stack &discardPile);
};

#endif

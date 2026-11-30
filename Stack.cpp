
#include "Stack.h"
#include <cstdlib>
#include <ctime>

Stack::Stack()
{
    top = -1;
}

// Add card to stack
void Stack::push(Card c)
{
    if (isFull())
    {
        cout << "Stack is full!" << endl;
        return;
    }

    top++;
    cards[top] = c;
}

// Remove top card
Card Stack::pop()
{
    if (isEmpty())
    {
        cout << "Stack is empty!" << endl;
        return Card();
    }

    Card c = cards[top];
    top--;

    return c;
}

// View top card
Card Stack::peek()
{
    if (isEmpty())
    {
        cout << "Stack is empty!" << endl;
        return Card();
    }

    return cards[top];
}

// Check empty
bool Stack::isEmpty()
{
    return top == -1;
}

// Check full
bool Stack::isFull()
{
    return top == 199;
}

// Count cards
int Stack::size()
{
    return top + 1;
}

// Reshuffle discard pile into draw pile
void Stack::reshuffle(Stack &discardPile)
{
    if (!isEmpty())
    {
        cout << "Draw Pile is not empty!" << endl;
        return;
    }

    if (discardPile.size() <= 1)
    {
        cout << "Not enough cards to reshuffle!" << endl;
        return;
    }

    // Keep the top discard card aside
    Card topCard = discardPile.pop();

    Card tempCards[200];
    int count = 0;

    // Store remaining discard cards
    while (!discardPile.isEmpty() && count < 200)
    {
        tempCards[count] = discardPile.pop();
        count++;
    }

    // Put top discard card back
    discardPile.push(topCard);

    // Shuffle stored cards
    for (int i = count - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        Card temp = tempCards[i];
        tempCards[i] = tempCards[j];
        tempCards[j] = temp;
    }

    // Move shuffled cards to Draw Pile
    for (int i = 0; i < count; i++)
    {
        push(tempCards[i]);
    }

    cout << "Discard cards reshuffled successfully!" << endl;
}

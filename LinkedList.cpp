
#include "LinkedList.h"

LinkedList::LinkedList()
{
    head = NULL;
    totalCards = 0;
}

// Add a new card at the end
void LinkedList::addCard(Card c)
{
    Node* newNode = new Node(c);

    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        Node* temp = head;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    totalCards++;
}

// Display all cards
void LinkedList::displayHand()
{
    Node* temp = head;

    cout << "Player's Hand: ";

    while (temp != NULL)
    {
        temp->card.displayCard();
        cout << " | ";

        temp = temp->next;
    }

    cout << endl;
}

// Count total cards
int LinkedList::countCards()
{
    return totalCards;
}

// Search card by color and value
bool LinkedList::searchCard(string color, string value)
{
    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->card.getColor() == color &&
            temp->card.getValue() == value)
        {
            return true;
        }

        temp = temp->next;
    }

    return false;
}

// Remove card using position (starting from 1)
void LinkedList::removeCard(int position)
{
    if (head == NULL || position < 1 || position > totalCards)
    {
        cout << "Invalid position!" << endl;
        return;
    }

    Node* temp = head;

    if (position == 1)
    {
        head = head->next;
        delete temp;
    }
    else
    {
        Node* previous = NULL;

        for (int i = 1; i < position; i++)
        {
            previous = temp;
            temp = temp->next;
        }

        previous->next = temp->next;
        delete temp;
    }

    totalCards--;
}

// Check if a card can be played
bool LinkedList::canPlayCard(int position, string topColor, string topValue)
{
    if (position < 1 || position > totalCards)
    {
        return false;
    }

    Node* temp = head;

    // Find selected card
    for (int i = 1; i < position; i++)
    {
        temp = temp->next;
    }

    string cardColor = temp->card.getColor();
    string cardValue = temp->card.getValue();

    // Check matching rules
    if (cardColor == topColor ||
        cardValue == topValue ||
        cardColor == "Wild")
    {
        return true;
    }

    return false;
}

// Swap hands between two players
void LinkedList::swapHands(LinkedList &other)
{
    Node* tempHead = head;

    head = other.head;
    other.head = tempHead;

    int tempCount = totalCards;

    totalCards = other.totalCards;
    other.totalCards = tempCount;
}
Card LinkedList::getCard(int position)
{
    Node* temp = head;

    if (position < 1 || position > totalCards)
    {
        return Card();
    }

    for (int i = 1; i < position; i++)
    {
        temp = temp->next;
    }

    return temp->card;
}
#include "MoveHistory.h"

// Constructor
MoveHistory::MoveHistory()
{
    top = -1;
}

// Push a new move
void MoveHistory::pushMove(string player,
                           string color,
                           string value,
                           int number)
{
    if (isFull())
    {
        cout << "History Stack is full!" << endl;
        return;
    }

    top++;

    moves[top].playerName = player;
    moves[top].cardColor = color;
    moves[top].cardValue = value;
    moves[top].moveNumber = number;
}

// Remove latest move
bool MoveHistory::popMove(Move &m)
{
    if (isEmpty())
    {
        cout << "No history available!" << endl;
        return false;
    }

    m = moves[top];

    top--;

    return true;
}

// View latest move
bool MoveHistory::peekMove(Move &m)
{
    if (isEmpty())
    {
        cout << "No history available!" << endl;
        return false;
    }

    m = moves[top];

    return true;
}

// Display all moves
void MoveHistory::displayHistory()
{
    if (isEmpty())
    {
        cout << "No moves recorded yet!" << endl;
        return;
    }

    cout << "\n===== GAME HISTORY =====" << endl;

    for (int i = top; i >= 0; i--)
    {
        cout << "\nMove Number: "
             << moves[i].moveNumber << endl;

        cout << "Player: "
             << moves[i].playerName << endl;

        cout << "Card: "
             << moves[i].cardColor << " "
             << moves[i].cardValue << endl;

        cout << "-------------------" << endl;
    }
}

// Check if Stack is empty
bool MoveHistory::isEmpty()
{
    return top == -1;
}

// Check if Stack is full
bool MoveHistory::isFull()
{
    return top == 499;
}


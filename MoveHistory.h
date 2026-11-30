#ifndef MOVEHISTORY_H
#define MOVEHISTORY_H

#include <iostream>
#include <string>
using namespace std;

struct Move
{
    string playerName;
    string cardColor;
    string cardValue;
    int moveNumber;
};

class MoveHistory
{
private:

    Move moves[500];
    int top;

public:

    MoveHistory();

    void pushMove(string player, string color,
                  string value, int number);

    bool popMove(Move &m);

    bool peekMove(Move &m);

    void displayHistory();

    bool isEmpty();

    bool isFull();
};

#endif


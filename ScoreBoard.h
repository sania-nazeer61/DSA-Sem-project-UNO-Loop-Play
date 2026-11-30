#ifndef SCOREBOARD_H
#define SCOREBOARD_H

#include "CircularLinkedList.h"

class Scoreboard
{
public:

    void addScore(Player* player, int points);

    void displayScores(CircularLinkedList &players);

    void displayRanking(CircularLinkedList &players);
};

#endif


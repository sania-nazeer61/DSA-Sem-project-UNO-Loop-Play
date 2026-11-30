#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
using namespace std;

class Player
{
private:
    string name;
    bool isComputer;
    int score;

public:
    Player();
    Player(string n, bool computer);

    string getName();
    bool getIsComputer();

    int getScore();
    void setScore(int s);

    void displayPlayer();
};

#endif

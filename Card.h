
#ifndef CARD_H
#define CARD_H

#include <iostream>
#include <string>
using namespace std;

class Card
{
private:
    string color;
    string value;

public:
    Card();
    Card(string c, string v);

    string getColor();
    string getValue();

    void displayCard();
};

#endif

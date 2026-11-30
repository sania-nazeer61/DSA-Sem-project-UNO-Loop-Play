
#include "Card.h"

Card::Card()
{
    color = "";
    value = "";
}

Card::Card(string c, string v)
{
    color = c;
    value = v;
}

string Card::getColor()
{
    return color;
}

string Card::getValue()
{
    return value;
}

void Card::displayCard()
{
    cout << color << " " << value;
}

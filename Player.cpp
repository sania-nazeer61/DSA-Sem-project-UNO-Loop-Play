#include "Player.h"

Player::Player(){
    name = "";
    isComputer = false;
    score = 0;
}

Player::Player(string n, bool computer){
    name = n;
    isComputer = computer;
    score = 0;
}

string Player::getName(){
    return name;
}

bool Player::getIsComputer(){
    return isComputer;
}

int Player::getScore(){
    return score;
}

void Player::setScore(int s){
    score = s;
}

void Player::displayPlayer(){
    cout << "Player Name: " << name << endl;

    if (isComputer == true){
        cout << "Player Type: Computer" << endl;
    }
    else{
        cout << "Player Type: Human" << endl;
    }

    cout << "Score: " << score << endl;
}


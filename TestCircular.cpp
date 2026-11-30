#include <iostream>
#include <string>

#include "Player.h"
#include "CircularLinkedList.h"
#include "TurnManager.h"
#include "Scoreboard.h"
#include "MoveHistory.h"

using namespace std;

int main()
{
    CircularLinkedList players;

    int total;
    string name;
    int choice;

    // Player Setup
    cout << "===== UNO: LOOP & PLAY =====" << endl;

    cout << "\nEnter number of players (2-4): ";
    cin >> total;

    if (total < 2 || total > 4)
    {
        cout << "Invalid number of players!" << endl;
        return 0;
    }

    for (int i = 0; i < total; i++)
    {
        cout << "\nEnter name of Player " << i + 1 << ": ";
        cin >> name;

        cout << "Is this player human or computer?" << endl;
        cout << "1. Human" << endl;
        cout << "2. Computer" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            players.addPlayer(name, false);
        }
        else if (choice == 2)
        {
            players.addPlayer(name, true);
        }
        else
        {
            cout << "Invalid choice! Player will be added as human." << endl;
            players.addPlayer(name, false);
        }
    }

    // Display Players
    cout << "\n===== PLAYER LIST =====" << endl;
    players.displayPlayers();

    cout << "\nTotal Players: "
         << players.countPlayers() << endl;


    // =================================
    // TEST 1: TURN MANAGEMENT
    // =================================

    cout << "\n===== TURN MANAGEMENT TEST =====" << endl;

    TurnManager turns(players);

    turns.displayCurrentTurn();

    cout << "\nMoving to next player..." << endl;
    turns.nextTurn();
    turns.displayCurrentTurn();

    cout << "\nReversing direction..." << endl;
    turns.reverseDirection();

    turns.nextTurn();
    turns.displayCurrentTurn();


    // =================================
    // TEST 2: SCOREBOARD
    // =================================

    cout << "\n===== SCOREBOARD TEST =====" << endl;

    Scoreboard scoreboard;

    scoreboard.addScore(players.getPlayerAt(0), 50);
    scoreboard.addScore(players.getPlayerAt(1), 30);

    scoreboard.displayScores(players);

    scoreboard.displayRanking(players);


    // =================================
    // TEST 3: GAME HISTORY
    // =================================

    cout << "\n===== GAME HISTORY TEST =====" << endl;

    MoveHistory history;

    history.pushMove("Player 1", "Red", "5", 1);
    history.pushMove("Player 2", "Blue", "Skip", 2);

    history.displayHistory();


    cout << "\n===== ALL MODULE TESTS FINISHED =====" << endl;

    return 0;
}


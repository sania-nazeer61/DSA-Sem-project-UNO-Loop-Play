#include "Scoreboard.h"

// Add points to player score
void Scoreboard::addScore(Player* player, int points)
{
    if (player != NULL)
    {
        int currentScore = player->getScore();

        player->setScore(currentScore + points);
    }
}

// Display player scores
void Scoreboard::displayScores(CircularLinkedList &players)
{
    cout << "\n===== SCOREBOARD =====" << endl;

    for (int i = 0; i < players.countPlayers(); i++)
    {
        Player* p = players.getPlayerAt(i);

        cout << p->getName()
             << " : " << p->getScore()
             << " points" << endl;
    }
}

// Sort and display ranking
void Scoreboard::displayRanking(CircularLinkedList &players)
{
    int total = players.countPlayers();

    if (total == 0 || total > 4)
    {
        cout << "Invalid player count!" << endl;
        return;
    }

    Player* ranking[4];

    // Store player addresses
    for (int i = 0; i < total; i++)
    {
        ranking[i] = players.getPlayerAt(i);
    }

    // Bubble Sort - highest score first
    for (int i = 0; i < total - 1; i++)
    {
        for (int j = 0; j < total - i - 1; j++)
        {
            if (ranking[j]->getScore() <
                ranking[j + 1]->getScore())
            {
                Player* temp = ranking[j];

                ranking[j] = ranking[j + 1];

                ranking[j + 1] = temp;
            }
        }
    }

    cout << "\n===== PLAYER RANKING =====" << endl;

    for (int i = 0; i < total; i++)
    {
        cout << i + 1 << ". "
             << ranking[i]->getName()
             << " - "
             << ranking[i]->getScore()
             << " points" << endl;
    }
}


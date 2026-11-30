
#include <iostream>
#include <string>
#include <memory>

#include "json.hpp"

#include "Card.h"
#include "LinkedList.h"
#include "Stack.h"
#include "Deck.h"
#include "Player.h"
#include "CircularLinkedList.h"
#include "TurnManager.h"
#include "Scoreboard.h"
#include "MoveHistory.h"
#include "PowerCards.h"

using namespace std;
using json = nlohmann::json;

class Game
{
private:

    CircularLinkedList players;
    LinkedList hands[4];

    Deck deck;
    Stack drawPile;
    Stack discardPile;

    Scoreboard scoreboard;

    unique_ptr<TurnManager> turnManager;

    int totalPlayers = 0;
    int moveNumber = 0;

    bool gameOver = false;
    string winner = "";
    string activeColor = "";


    // Check valid Wild color
    bool validColor(string color)
    {
        return color == "Red" ||
               color == "Blue" ||
               color == "Green" ||
               color == "Yellow";
    }


    // Convert card into JSON
    json cardToJson(Card card)
    {
        json result;

        result["color"] = card.getColor();
        result["value"] = card.getValue();

        return result;
    }


    // Calculate UNO card points
    int calculateCardPoints(Card card)
    {
        string value = card.getValue();

        if (value == "Skip" ||
            value == "Reverse" ||
            value == "Draw Two")
        {
            return 20;
        }

        if (value == "Wild" ||
            value == "Wild Draw Four")
        {
            return 50;
        }

        try
        {
            return stoi(value);
        }
        catch (...)
        {
            return 0;
        }
    }


    // Get current player index
    int getCurrentPlayerIndex()
    {
        if (!turnManager)
            return -1;

        Player* current = turnManager->getCurrentPlayer();

        for (int i = 0; i < totalPlayers; i++)
        {
            if (players.getPlayerAt(i) == current)
                return i;
        }

        return -1;
    }


    // Draw one card
    bool drawOneCard(int playerIndex)
    {
        if (drawPile.isEmpty())
        {
            drawPile.reshuffle(discardPile);
        }

        if (drawPile.isEmpty())
            return false;

        hands[playerIndex].addCard(drawPile.pop());

        return true;
    }


    // Draw multiple cards
    void drawMultipleCards(int playerIndex, int amount)
    {
        for (int i = 0; i < amount; i++)
        {
            if (!drawOneCard(playerIndex))
                break;
        }
    }


    // Create scoreboard JSON using Bubble Sort
    json getScoreboard()
    {
        json result = json::array();

        if (totalPlayers == 0)
            return result;

        Player* ranking[4];

        // Store players
        for (int i = 0; i < totalPlayers; i++)
        {
            ranking[i] = players.getPlayerAt(i);
        }

        // Bubble Sort: Highest score first
        for (int i = 0; i < totalPlayers - 1; i++)
        {
            for (int j = 0; j < totalPlayers - i - 1; j++)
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

        // Convert ranking into JSON
        for (int i = 0; i < totalPlayers; i++)
        {
            json playerData;

            playerData["rank"] = i + 1;
            playerData["name"] = ranking[i]->getName();
            playerData["score"] = ranking[i]->getScore();

            result.push_back(playerData);
        }

        return result;
    }


public:


    // ======================================
    // START GAME
    // ======================================

    bool start(json playerData)
    {
        if (!playerData.is_array())
            return false;

        totalPlayers = playerData.size();

        if (totalPlayers < 2 || totalPlayers > 4)
            return false;

        for (int i = 0; i < totalPlayers; i++)
        {
            string name = playerData[i].value("name", "");

            bool computer =
                playerData[i].value("computer", false);

            if (name.empty())
                return false;

            players.addPlayer(name, computer);
        }

        deck.createDeck();
        deck.shuffleDeck();

        deck.distributeCards(hands, totalPlayers);

        deck.fillDrawPile(drawPile);

        if (drawPile.isEmpty())
            return false;

        Card firstCard = drawPile.pop();

        discardPile.push(firstCard);

        activeColor = firstCard.getColor();

        // Default color if first card is Wild
        if (activeColor == "Wild")
            activeColor = "Red";

        turnManager = make_unique<TurnManager>(players);

        return true;
    }


    // ======================================
    // GAME STATE
    // ======================================

    json getState()
    {
        json state;

        state["status"] = "success";

        state["gameOver"] = gameOver;
        state["winner"] = winner;

        state["totalPlayers"] = totalPlayers;

        state["currentPlayerIndex"] =
            getCurrentPlayerIndex();

        state["drawPileCount"] = drawPile.size();

        state["discardPileCount"] = discardPile.size();

        state["activeColor"] = activeColor;

        state["moveNumber"] = moveNumber;

        if (!discardPile.isEmpty())
        {
            state["topCard"] =
                cardToJson(discardPile.peek());
        }

        state["players"] = json::array();

        for (int i = 0; i < totalPlayers; i++)
        {
            Player* player = players.getPlayerAt(i);

            json playerData;

            playerData["name"] = player->getName();

            playerData["computer"] =
                player->getIsComputer();

            playerData["score"] =
                player->getScore();

            playerData["cardCount"] =
                hands[i].countCards();

            playerData["hand"] = json::array();

            for (int j = 1;
                 j <= hands[i].countCards();
                 j++)
            {
                playerData["hand"].push_back(
                    cardToJson(hands[i].getCard(j))
                );
            }

            state["players"].push_back(playerData);
        }

        // Scoreboard with rankings
        state["scoreboard"] = getScoreboard();

        return state;
    }


    // ======================================
    // DRAW CARD
    // ======================================

    json draw()
    {
        if (gameOver)
        {
            return {
                {"status", "error"},
                {"message", "Game is over!"}
            };
        }

        int current = getCurrentPlayerIndex();

        if (current < 0)
        {
            return {
                {"status", "error"},
                {"message", "Invalid current player!"}
            };
        }

        if (!drawOneCard(current))
        {
            return {
                {"status", "error"},
                {"message", "No cards available!"}
            };
        }

        turnManager->nextTurn();

        moveNumber++;

        json response;

        response["status"] = "success";

        response["message"] =
            "Card drawn successfully!";

        response["state"] = getState();

        return response;
    }


    // ======================================
    // PLAY CARD
    // ======================================

    json play(int position, string chosenColor)
    {
        if (gameOver)
        {
            return {
                {"status", "error"},
                {"message", "Game is over!"}
            };
        }

        int current = getCurrentPlayerIndex();

        if (current < 0)
        {
            return {
                {"status", "error"},
                {"message", "Invalid current player!"}
            };
        }

        if (position < 1 ||
            position > hands[current].countCards())
        {
            return {
                {"status", "error"},
                {"message", "Invalid card position!"}
            };
        }

        Card selected = hands[current].getCard(position);

        // Validate selected card
        if (!hands[current].canPlayCard(
            position,
            activeColor,
            discardPile.peek().getValue()))
        {
            return {
                {"status", "error"},
                {"message", "You cannot play this card!"}
            };
        }

        string color = selected.getColor();

        string value = selected.getValue();


        // Wild card color selection
        if (color == "Wild")
        {
            if (!validColor(chosenColor))
            {
                return {
                    {"status", "error"},
                    {"message",
                     "Choose Red, Blue, Green or Yellow!"}
                };
            }

            activeColor = chosenColor;
        }
        else
        {
            activeColor = color;
        }


        // Remove card and add to discard pile
        hands[current].removeCard(position);

        discardPile.push(selected);

        moveNumber++;


        // ======================================
        // CHECK WINNER AND CALCULATE POINTS
        // ======================================

        if (hands[current].countCards() == 0)
        {
            gameOver = true;

            winner =
                players.getPlayerAt(current)->getName();

            int totalPoints = 0;

            // Calculate points from remaining players
            for (int i = 0; i < totalPlayers; i++)
            {
                if (i == current)
                    continue;

                for (int j = 1;
                     j <= hands[i].countCards();
                     j++)
                {
                    Card remainingCard =
                        hands[i].getCard(j);

                    totalPoints +=
                        calculateCardPoints(remainingCard);
                }
            }

            // Add points to winner
            scoreboard.addScore(
                players.getPlayerAt(current),
                totalPoints
            );

            json response;

            response["status"] = "success";

            response["message"] =
                "Game Over! We have a winner!";

            response["pointsEarned"] = totalPoints;

            response["state"] = getState();

            return response;
        }


        // ======================================
        // SPECIAL CARD EFFECTS
        // ======================================

        if (value == "Skip")
        {
            turnManager->skipTurn();
        }

        else if (value == "Reverse")
        {
            turnManager->reverseDirection();

            turnManager->nextTurn();

            // Reverse acts like Skip in 2-player game
            if (totalPlayers == 2)
            {
                turnManager->nextTurn();
            }
        }

        else if (value == "Draw Two")
        {
            turnManager->nextTurn();

            int nextPlayer = getCurrentPlayerIndex();

            drawMultipleCards(nextPlayer, 2);

            turnManager->nextTurn();
        }

        else if (value == "Wild Draw Four")
        {
            turnManager->nextTurn();

            int nextPlayer = getCurrentPlayerIndex();

            drawMultipleCards(nextPlayer, 4);

            turnManager->nextTurn();
        }

        else
        {
            turnManager->nextTurn();
        }


        // ======================================
        // RETURN UPDATED GAME STATE
        // ======================================

        json response;

        response["status"] = "success";

        response["message"] =
            "Card played successfully!";

        response["playedCard"] =
            cardToJson(selected);

        response["state"] = getState();

        return response;
    }

};


// ======================================
// MAIN API
// ======================================

int main()
{
    string line;

    unique_ptr<Game> game = nullptr;

    while (getline(cin, line))
    {
        try
        {
            json request = json::parse(line);

            json response;

            string action =
                request.value("action", "");


            // TEST API
            if (action == "test")
            {
                response["status"] = "success";

                response["message"] =
                    "UNO C++ API Connected!";
            }


            // START GAME
            else if (action == "start")
            {
                game.reset(new Game());

                bool success = game->start(
                    request.value("players", json::array())
                );

                if (success)
                {
                    response["status"] = "success";

                    response["message"] =
                        "UNO Game Started!";

                    response["state"] =
                        game->getState();
                }
                else
                {
                    game.reset();

                    response["status"] = "error";

                    response["message"] =
                        "Please provide 2 to 4 players with valid names.";
                }
            }


            // GET GAME STATE
            else if (action == "state")
            {
                if (!game)
                {
                    response["status"] = "error";

                    response["message"] =
                        "No active game!";
                }
                else
                {
                    response = game->getState();
                }
            }


            // DRAW CARD
            else if (action == "draw")
            {
                if (!game)
                {
                    response["status"] = "error";

                    response["message"] =
                        "No active game!";
                }
                else
                {
                    response = game->draw();
                }
            }


            // PLAY CARD
            else if (action == "play")
            {
                if (!game)
                {
                    response["status"] = "error";

                    response["message"] =
                        "No active game!";
                }
                else
                {
                    int position =
                        request.value("position", 0);

                    string chosenColor =
                        request.value("color", "");

                    response =
                        game->play(position, chosenColor);
                }
            }


            // UNKNOWN ACTION
            else
            {
                response["status"] = "error";

                response["message"] =
                    "Unknown action!";
            }


            cout << response.dump() << endl;
        }

        catch (const exception& error)
        {
            json response;

            response["status"] = "error";

            response["message"] = error.what();

            cout << response.dump() << endl;
        }
    }

    return 0;
}

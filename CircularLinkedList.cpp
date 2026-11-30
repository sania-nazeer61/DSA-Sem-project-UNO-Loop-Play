#include <iostream>
#include "CircularLinkedList.h"

using namespace std;

CircularLinkedList::CircularLinkedList() {
    head = NULL;
    current = NULL;
    totalPlayers = 0;
}

// Add a new player
void CircularLinkedList::addPlayer(string name, bool computer) {
    Node* newNode = new Node(name, computer);

    if (head == NULL) {
        head = newNode;
        current = newNode;
        newNode->next = head;
    }
    else {
        Node* temp = head;

        while (temp->next != head) {
            temp = temp->next;
        }

        temp->next = newNode;
        newNode->next = head;
    }

    totalPlayers++;
}

// Display all players
void CircularLinkedList::displayPlayers() {
    if (head == NULL) {
        cout << "No players available!" << endl;
        return;
    }

    Node* temp = head;

    cout << "\nPlayer List:\n";

    do {
        temp->player.displayPlayer();
        cout << "------------------" << endl;

        temp = temp->next;

    } while (temp != head);
}

// Count players
int CircularLinkedList::countPlayers() {
    return totalPlayers;
}

// Check if list is empty
bool CircularLinkedList::isEmpty() {
    return head == NULL;
}

// Move to next player
void CircularLinkedList::moveNext() {
    if (current != NULL) {
        current = current->next;
    }
}

// Move to previous player
void CircularLinkedList::movePrevious() {
    if (current == NULL) {
        return;
    }

    Node* temp = current;

    while (temp->next != current) {
        temp = temp->next;
    }

    current = temp;
}

// Get current player
Player* CircularLinkedList::getCurrentPlayer() {
    if (current == NULL) {
        return NULL;
    }

    return &(current->player);
}

// Get player by position
Player* CircularLinkedList::getPlayerAt(int position) {
    if (position < 0 || position >= totalPlayers) {
        return NULL;
    }

    Node* temp = head;

    for (int i = 0; i < position; i++) {
        temp = temp->next;
    }

    return &(temp->player);
}

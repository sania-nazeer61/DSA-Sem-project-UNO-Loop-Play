# UNO: LOOP & PLAY – Backend

## Project Overview
UNO: LOOP & PLAY is a C++ based card game project developed using Data Structures and Algorithms.

The backend manages cards, player hands, draw piles, discard piles, card distribution, and power cards.

## Technologies Used
- C++
- Visual Studio Code
- GCC Compiler

## Data Structures Used

### 1. Linked List
Used to store and manage each player's cards.

### 2. Stack
Used to manage the Draw Pile and Discard Pile.

### 3. Array
Used to create and store UNO cards.

## Backend Modules

| File | Purpose |
|---|---|
| Card.cpp / Card.h | Stores card color and value |
| LinkedList.cpp / LinkedList.h | Manages player hands |
| Stack.cpp / Stack.h | Manages Draw and Discard Piles |
| Deck.cpp / Deck.h | Creates, shuffles, and distributes cards |
| PowerCards.cpp / PowerCards.h | Handles power card operations |

## Implemented Features
- Creation of 108 UNO cards
- Shuffling the deck
- Distribution of 7 cards to each player
- Card matching
- Removing cards from player hands
- Swapping player hands
- Skip, Reverse, and Draw Two operations
- Draw and Discard Pile management
- Reshuffling discard cards

## How to Compile and Run

Open the terminal inside
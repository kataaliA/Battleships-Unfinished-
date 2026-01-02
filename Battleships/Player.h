#pragma once
#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Board.h"
#include "Move.h"

class Player
{
protected:
    std::string playerName; //Gives us the players name
    Board playerBoard; // creates the board for the player

public:
    Player(const std::string& name); // Constructor to recieve the players bane
    virtual ~Player() = default; // // Virtual destructor to ensure proper cleanup in derived class

    const std::string& getName() const; //
    virtual Move getMove() = 0;  // Pure virtual function to be implemented by derived classes it represents the player's logic to get a move during the game
    Board& getBoard(); // Getter function to access the player's game board
};

#endif 
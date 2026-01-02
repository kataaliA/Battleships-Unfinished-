#pragma once


#ifndef BOARD_H
#define BOARD_H

#include <iostream>

class Player;
struct Move;

enum class EnemyPiece { HIT, MISS, EMPTY }; // Enum class for hit values
enum class PlayerPiece { AIRCRAFT, BATTLESHIP, CRUISER, SUBMARINE, PATROL, EMPTY }; // Enum class for ship values

class Board {

public:
    static const int BOARD_SIZE = 10;
private:
   
    PlayerPiece playerBoard[BOARD_SIZE * BOARD_SIZE]; // member variable that creates a player board based off player piece
    EnemyPiece enemyBoard[BOARD_SIZE * BOARD_SIZE]; // Member variable that creates an enemy board based of the enemy piece
    Player* lastMovePlayer; // Player pointer for the last player who moved

public:
    Board();

    void reset(); // Function to reset the board
    void makeMove(const Move& move, bool isPlayer); // Controls the callers ability to make a move
    bool isLegal(const Move& move) const; // Checks if its allowed to place a ship in this space

    bool isFleetSunk() const; //Checks if a players entire fleet has been sunk
    Player* getLastMovePlayer() const; //function to get the last move player

    friend std::ostream& operator<<(std::ostream& os, const Board& board); // Overloads << to display both boards to the outstrean

private:
    void placeShip(PlayerPiece shipType, int size); // Places ships on the board
    bool isPlacementValid(int row, int col, int size, bool isVertical) const; //Checks if the placement is valid
};

#endif 

#pragma once
#ifndef MOVE_H
#define MOVE_H


#include "Board.h"  

struct Move 
{
    int row; // Represents the row of the move
    char col; // Represents the column of the move


    Move(int r, char c); // Constructor to initialize row and column

    int getIndex() const; // Calculates the index on the board based on row and column
};

#endif
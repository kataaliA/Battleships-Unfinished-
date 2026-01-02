#pragma once

#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H

#include "Player.h"

class HumanPlayer : public Player 
{
public:
    HumanPlayer(const std::string& name); // Constructor for creating a human player
    virtual Move getMove() override; // Override the base class method to get a move from the human player
};

#endif
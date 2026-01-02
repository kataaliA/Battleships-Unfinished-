#pragma once
#ifndef RANDOMPLAYER_H
#define RANDOMPLAYER_H

#include "ComputerPlayer.h"
#include <random>

class RandomPlayer : public ComputerPlayer {
private:
    std::mt19937 rng; // Mersenne Twister random number generator

public:
    RandomPlayer(); // Constructor

    Move getMove() override; // Override the base class method to provide a random move

private:
    Move generateRandomMove(); // Helper function to generate a random move
};

#endif

#include "RandomPlayer.h"

RandomPlayer::RandomPlayer() : ComputerPlayer()
{
    // Seed the Mersenne Twister generator with a random device
    std::random_device rd;
    rng.seed(rd());
}

Move RandomPlayer::getMove() 
{
    return generateRandomMove();
}

Move RandomPlayer::generateRandomMove()
{
    char row = 'A' + rng() % 10; // 'A' to 'J'
    int col = 1 + rng() % 10;    // 1 to 10
    return Move(row, col);
}
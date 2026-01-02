#pragma once
#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include <memory> // for std::unique_ptr

class Game
{
private:
    std::unique_ptr<Player> player1; // Smart pointer for the first player
    std::unique_ptr<Player> player2; // Smart pointer for the second player

    bool isRunning() const; // Checks if the game is still running

public:
    void selectPlayers();  // Allows players to be selected or initialized
    Player* nextPlayer() const; // Determines the next player to make a move
    void play();  // Main function to start and run the game
    void announceWinner(); // Announces the winner of the game
};

#endif // GAME_H
#include "Game.h"

int main() 
{
    Game game;

    // Selects the players
    game.selectPlayers();

    // Play the game
    game.play();

    // Announce the winner
    game.announceWinner();

    return 0;
}
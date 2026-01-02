#include "Game.h"
#include <iostream>
#include "RandomPlayer.h"
#include "HumanPlayer.h"

void Game::selectPlayers() {
    char player1Type, player2Type;

    std::cout << "Select player 1 type (H for Human, C for Computer): ";
    std::cin >> player1Type;

    if (player1Type == 'H') {
        std::string playerName;
        std::cout << "Enter player 1 name: ";
        std::cin >> playerName;
        player1 = std::make_unique<HumanPlayer>(playerName);
    }
    else {
        player1 = std::make_unique<RandomPlayer>();
    }

    std::cout << "Select player 2 type (H for Human, C for Computer): ";
    std::cin >> player2Type;

    if (player2Type == 'H') {
        std::string playerName;
        std::cout << "Enter player 2 name: ";
        std::cin >> playerName;
        player2 = std::make_unique<HumanPlayer>(playerName);
    }
    else {
        player2 = std::make_unique<RandomPlayer>();
    }
}

Player* Game::nextPlayer() const
{
    /// Determine whose turn it is based on the current state of the game
    // For simplicity, let's alternate turns between player1 and player2
    if (player1->getBoard().isFleetSunk()) {
        // If player1's fleet is sunk, return player2's pointer
        return player2.get();
    }
    else if (player2->getBoard().isFleetSunk()) {
        // If player2's fleet is sunk, return player1's pointer
        return player1.get();
    }
    else {
        // If neither player's fleet is sunk, alternate turns
        // Check the last move to determine whose turn it is
        Player* lastPlayer = player2->getBoard().getLastMovePlayer();
        return (lastPlayer == player1.get()) ? player2.get() : player1.get();
    }
}

bool Game::isRunning() const 
{
    // Check if both player1 and player2 have fleets that are not completely sunk
    return !player1->getBoard().isFleetSunk() && !player2->getBoard().isFleetSunk();
}

void Game::play()
{
    while (isRunning()) {
        // Display the boards
        std::cout << "Player 1 Board:\n" << player1->getBoard() << "\n";
        std::cout << "Player 2 Board:\n" << player2->getBoard() << "\n";

        // Get the move from the current player
        Move move = nextPlayer()->getMove();

        // Execute the move for both players
        player1->getBoard().makeMove(move, false);
        player2->getBoard().makeMove(move, false);
    }
}

void Game::announceWinner() {
    // Implement your logic to determine the winner and announce the result
    if (player1->getBoard().isFleetSunk()) {
        std::cout << "Player 1 (" << player1->getName() << ") wins!\n";
    }
    // Check if player 2 has won
    else if (player2->getBoard().isFleetSunk()) {
        std::cout << "Player 2 (" << player2->getName() << ") wins!\n";
    }
    // If neither player has won, it's a tie
    else {
        std::cout << "It's a tie!\n";
    }
    
}
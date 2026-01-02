#include "HumanPlayer.h"
#include <iostream>
#include <limits> // for handling invalid input

HumanPlayer::HumanPlayer(const std::string& name) : Player(name) {}

Move HumanPlayer::getMove() 
{
    char row;
    int col;
    bool validInput = false;

    do 
    {
        std::cout << getName() << ", enter your move (e.g., A3): ";
        std::cin >> row >> col;

        // Check if input is valid
        if (std::cin.fail() || row < 'A' || row > 'J' || col < 1 || col > 10) 
        {
            std::cin.clear(); // clear the error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard invalid input
            std::cout << "Invalid input. Please try again.\n";
        }
        else 
        {
            validInput = true;
        }

    } while (!validInput);

    // Convert input to uppercase
    row = std::toupper(row);

    // Create and return the Move object
    return Move(row, col);
}
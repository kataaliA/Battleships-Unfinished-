
#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

#include "Player.h"

class ComputerPlayer : public Player
{
private:
    static int computerCount; // Static variable to count the number of computer players created

public:
    ComputerPlayer(); // Constructor for creating a computer player

    Move getMove() override;  // Override the base class method to provide computer-generated move


private:
    std::string generateName(); // Helper function to generate a unique name for the computer player
};


#endif 
#include "ComputerPlayer.h"
#include <sstream> // for std::ostringstream

int ComputerPlayer::computerCount = 0;

ComputerPlayer::ComputerPlayer() : Player(generateName()) 
{
    computerCount++;
}

Move ComputerPlayer::getMove() 
{
   // char row = 'A' + rand() % 10; // 'A' to 'J'
 //   int col = 1 + rand() % 10;    // 1 to 10
  //  return Move(row, col);
    return Move(0,0);
}

std::string ComputerPlayer::generateName() 
{
    std::ostringstream oss;
    oss << "Computer " << static_cast<char>('A' + computerCount);
    return oss.str();
}
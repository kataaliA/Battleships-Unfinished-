#include "Player.h"

Player::Player(const std::string& name) : playerName(name) 
{
}

const std::string& Player::getName() const 
{
    return playerName;
}

Board& Player::getBoard()
{
    return playerBoard;
}
// Board.cpp
#include "Board.h"
#include "Player.h"
#include "Move.h"
#include <cstdlib> // for rand()
#include <ctime>   // for srand()

Board::Board() : lastMovePlayer(nullptr)
{
    std::srand(static_cast<unsigned>(std::time(nullptr))); // seed for random number generation
    reset();
}
void Board::reset()
{
    // Initialize player and enemy boards
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; ++i)
    {
        playerBoard[i] = PlayerPiece::EMPTY;
        enemyBoard[i] = EnemyPiece::EMPTY;
    }

    // Place ships on the player's board following standard Battleship rules
    placeShip(PlayerPiece::AIRCRAFT, 5);
    placeShip(PlayerPiece::BATTLESHIP, 4);
    placeShip(PlayerPiece::CRUISER, 3);
    placeShip(PlayerPiece::SUBMARINE, 3);
    placeShip(PlayerPiece::PATROL, 2);
}


void Board::placeShip(PlayerPiece shipType, int size) 
{
    bool isVertical;
    int row, col;

    do 
    {
        isVertical = rand() % 2 == 0; // 50% chance of vertical placement

        if (isVertical) 
        {
            row = rand() % (BOARD_SIZE - size + 1);
            col = rand() % BOARD_SIZE;
        }
        else 
        {
            row = rand() % BOARD_SIZE;
            col = rand() % (BOARD_SIZE - size + 1);
        }
    } while (!isPlacementValid(row, col, size, isVertical));

    for (int i = 0; i < size; ++i) 
    {
        if (isVertical)
        {
            playerBoard[(row + i) * BOARD_SIZE + col] = shipType;
        }
        else 
        {
            playerBoard[row * BOARD_SIZE + (col + i)] = shipType;
        }
    }
}


void Board::makeMove(const Move& move, bool isPlayer)
{
    int index = move.getIndex();
    if (isPlayer)
    {
        lastMovePlayer = playerBoard[index] == PlayerPiece::EMPTY ? nullptr : lastMovePlayer;
        if (enemyBoard[index] == EnemyPiece::EMPTY)
        {
            enemyBoard[index] = EnemyPiece::MISS;
            std::cout << " - It's a MISS!\n";
        }
        else
        {
            enemyBoard[index] = EnemyPiece::HIT;
            std::cout << " - It's a HIT!\n";
        }
    }
    else
    {
        if (playerBoard[index] == PlayerPiece::EMPTY)
        {
            std::cout << " - It's a MISS!\n";
        }
        else
        {
           
            std::cout << " - It's a HIT!\n";
        }
    }
}

Player* Board::getLastMovePlayer() const
{
    return lastMovePlayer;
}

bool Board::isLegal(const Move& move) const 
{
    // Check if the move is within the bounds of the board
    if (move.row < 'A' || move.row > 'J' || move.col < 1 || move.col > 10) 
    {
        return false;
    }

    // Check if the move has already been done by checking the enemy's board
    int index = move.getIndex();
    return enemyBoard[index] == EnemyPiece::EMPTY;
}

bool Board::isFleetSunk() const 
{
    // Check if the entire fleet is sunk by iterating through the player's board
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; ++i) 
    {
        if (playerBoard[i] != PlayerPiece::EMPTY) 
        {
            return false;
        }
    }
    return true;
}

std::ostream& operator<<(std::ostream& os, const Board& board)
{
    os << "Player's Board:\n";
    for (int i = 0; i < Board::BOARD_SIZE; ++i)
    {
        for (int j = 0; j < Board::BOARD_SIZE; ++j)
        {
            PlayerPiece piece = board.playerBoard[i * Board::BOARD_SIZE + j];
            switch (piece) {
            case PlayerPiece::AIRCRAFT:
                os << 'A';
                break;
            case PlayerPiece::BATTLESHIP:
                os << 'B';
                break;
            case PlayerPiece::CRUISER:
                os << 'C';
                break;
            case PlayerPiece::SUBMARINE:
                os << 'S';
                break;
            case PlayerPiece::PATROL:
                os << 'P';
                break;
            case PlayerPiece::EMPTY:
                os << '.';
                break;
            }
            os << " ";
        }
        os << "\n";
    }

    os << "\nEnemy's Board:\n";
    for (int i = 0; i < Board::BOARD_SIZE; ++i)
    {
        for (int j = 0; j < Board::BOARD_SIZE; ++j)
        {
            EnemyPiece piece = board.enemyBoard[i * Board::BOARD_SIZE + j];
            switch (piece) {
            case EnemyPiece::HIT:
                os << 'H';
                break;
            case EnemyPiece::MISS:
                os << 'M';
                break;
            case EnemyPiece::EMPTY:
                os << '.';
                break;
            }
            os << " ";
        }
        os << "\n";
    }
    return os;
}

bool Board::isPlacementValid(int row, int col, int size, bool isVertical) const
{
    if (isVertical)
    {
        // Check if the ship fits within the bounds of the board vertically
        if (row + size > BOARD_SIZE)
        {
            return false;
        }

        // Check if there is no overlap with existing ships
        for (int i = row; i < row + size; ++i) 
        {
            if (playerBoard[i * BOARD_SIZE + col] != PlayerPiece::EMPTY)
            {
                return false;
            }
        }
    }
    else {
        // Check if the ship fits within the bounds of the board horizontally
        if (col + size > BOARD_SIZE) 
        {
            return false;
        }

        // Check if there is no overlap with existing ships
        for (int i = col; i < col + size; ++i) 
        {
            if (playerBoard[row * BOARD_SIZE + i] != PlayerPiece::EMPTY)
            {
                return false;
            }
        }
    }
    return true;

}


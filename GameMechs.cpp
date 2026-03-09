#include "GameMechs.h"
#include <cstdlib>      // rand
GameMechs::GameMechs()
{
    boardSizeX = 30;
    boardSizeY = 15;

    input    = 0;
    exitFlag = false;
    loseFlag = false;
    score    = 0;
    
}

GameMechs::GameMechs(int boardX, int boardY)
{
    boardSizeX = boardX;
    boardSizeY = boardY;

    input    = 0;
    exitFlag = false;
    loseFlag = false;
    score    = 0;
}

// do you need a destructor?

bool GameMechs::getExitFlagStatus() const
{
    return exitFlag;
}

bool GameMechs::getLoseFlagStatus() const
{
    return loseFlag;
}
    

char GameMechs::getInput() const
{
    return input;
}

int GameMechs::getScore() const
{
    return score;
}

void GameMechs::incrementScore()
{
    score++;
}

int GameMechs::getBoardSizeX() const
{
    return boardSizeX;
}

int GameMechs::getBoardSizeY() const
{
    return boardSizeY;
}


void GameMechs::setExitTrue()
{
    exitFlag = true;
}

void GameMechs::setLoseFlag()
{
    loseFlag = true;
}

void GameMechs::setInput(char this_input)
{
    input = this_input;
}

void GameMechs::clearInput()
{
    input = 0;
}

// More methods should be added here

void GameMechs::generateFood(const objPosArrayList &blockList)
{
   int fx, fy;
   bool onsnake;

   do
   {
    fx = (rand() % (boardSizeX - 2)) +1;
    fy = (rand() % (boardSizeY - 2)) +1;
    onsnake = false;
    int size= blockList.getSize();
    for (int i = 0; i<size; ++i){
        objPos bodypart = blockList.getElement(i);
        if (bodypart.pos->x == fx && bodypart.pos->y == fy){
            onsnake = true;
            break;
        }
    }
   } while (onsnake);
   foodPos.setObjPos(fx, fy, 'o');
   
}


objPos GameMechs::getFoodPos() const
{
    return foodPos;
}

#include <iostream>
#include <cstdlib>
#include <ctime>
#include "MacUILib.h"
#include "objPos.h"
#include "objPosArrayList.h"
#include "GameMechs.h"
#include "Player.h"

using namespace std;

#define DELAY_CONST 100000

GameMechs* mainGameMechs = nullptr;
Player* mainPlayer = nullptr;   // Player is for Dev B, but we declare it now

void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);



int main(void)
{

    Initialize();

    while(!mainGameMechs->getExitFlagStatus())  
    {
        GetInput();
        RunLogic();
        DrawScreen();
        LoopDelay();
    }

    CleanUp();

}


void Initialize(void)
{
    MacUILib_init();
    MacUILib_clearScreen();

    // seed random once at start
    srand((unsigned)time(NULL));

    // create GameMechs on the heap
    mainGameMechs = new GameMechs(30, 15);

    // create Player on the heap
    mainPlayer = new Player(mainGameMechs);

    // generate first food using the player starting position
    objPosArrayList bodyList;
    mainPlayer->getPlayerBody(bodyList);
    mainGameMechs->generateFood(bodyList);
}


void GetInput(void)
{
   if (MacUILib_hasChar())
    {
        char ch = MacUILib_getChar();
        mainGameMechs->setInput(ch);
    }
}

void RunLogic(void)
{
    char in = mainGameMechs->getInput();

    // Debug key for food re generation
    if (in == 'f' || in == 'F')
    {
        objPosArrayList bodyList;
        mainPlayer->getPlayerBody(bodyList);
        mainGameMechs->generateFood(bodyList);
    }

    // Player will handle movement keys and clear input
    mainPlayer->updatePlayerDir();
    mainPlayer->movePlayer();
}


void DrawScreen(void)
{
    MacUILib_clearScreen();

    int boardx = mainGameMechs->getBoardSizeX();
    int boardy = mainGameMechs->getBoardSizeY();

    // Get player position
    objPosArrayList bodyList;       //changed to full body position
    mainPlayer->getPlayerBody(bodyList);

    // Get food position
    objPos foodPos = mainGameMechs->getFoodPos();
    int fx   = foodPos.pos->x;
    int fy   = foodPos.pos->y;
    char fsym = foodPos.symbol ? foodPos.symbol : 'o';

    for (int y = 0; y < boardy; ++y)
    {
        for (int x = 0; x < boardx; ++x)
        {
            bool isSnake = false;
            char snakeSym = '*';

            int bodySize = bodyList.getSize();
            for (int i=0; i<bodySize; ++i){
                objPos bodypart = bodyList.getElement(i);
                if (bodypart.pos->x == x && bodypart.pos->y == y){
                    isSnake = true;
                    snakeSym = bodypart.symbol;
                    break;
                }
            }
            bool isBorder = (y == 0 || y == boardy - 1 ||
                             x == 0 || x == boardx - 1);

            if (isBorder)
            {
                MacUILib_printf("#");
            }
            else if (isSnake){
                MacUILib_printf("%c", snakeSym);
            }
           
            else if (x == fx && y == fy)
            {
                // Food
                MacUILib_printf("%c", fsym);
            }
            else
            {
                MacUILib_printf(" ");
            }
        }
        MacUILib_printf("\n");
    }

    MacUILib_printf("Score: %d\n", mainGameMechs->getScore());
    MacUILib_printf("Lose flag: %s\n",
                    mainGameMechs->getLoseFlagStatus() ? "TRUE" : "FALSE");

    MacUILib_printf("Press Q to exit.\nDebug: F to respawn food.\n");
}

void LoopDelay(void){
    MacUILib_Delay(DELAY_CONST);
}

void CleanUp(void)
{
    MacUILib_clearScreen();

    // end game messages based on lose flag as manual says
    if (mainGameMechs->getLoseFlagStatus())
    {
        MacUILib_printf("Game over, you lost. Final score: %d\n",
                        mainGameMechs->getScore());
    }
    else
    {
        MacUILib_printf("Game exited. Final score: %d\n",
                        mainGameMechs->getScore());
    }

    // delete Player and GameMechs objects to avoid leaks
    if (mainPlayer != nullptr)
    {
        delete mainPlayer;
        mainPlayer = nullptr;
    }

    if (mainGameMechs != nullptr)
    {
        delete mainGameMechs;
        mainGameMechs = nullptr;
    }

    MacUILib_uninit();
}

#include "Player.h"


Player::Player(GameMechs* thisGMRef)
{
    mainGameMechsRef = thisGMRef;
    myDir = STOP;

    // more actions to be included

    int boardx = mainGameMechsRef->getBoardSizeX();
    int boardy = mainGameMechsRef->getBoardSizeY();
    int startx = boardx/2;
    int starty = boardy/2;
    playerPosList = new objPosArrayList();

    objPos head;
    head.setObjPos(startx, starty, '*');
    playerPosList->insertHead(head);
}


Player::~Player()
{
    // delete any heap members here
    if (playerPosList != nullptr){
        delete playerPosList;
        playerPosList = nullptr;
    }
}

void Player::getPlayerPos(objPos &returnPos) const
{
    // return the reference to the playerPos arrray list
    objPos head = playerPosList->getHeadElement();
    returnPos.setObjPos(head);
}

void Player::getPlayerBody(objPosArrayList &bodyList) const{
    int size = playerPosList->getSize();
    for (int i =0; i<size; ++i){
        bodyList.insertTail(playerPosList->getElement(i));
    }
}

void Player::updatePlayerDir()
{
        // PPA3 input processing logic
    char input = mainGameMechsRef->getInput();
    if (input == 0){
        return;
    }

    Dir newDir = myDir;

    switch(input)
    {                      
        case 'q': case 'Q':
        mainGameMechsRef->setExitTrue();
        break;

        case 'w': case 'W':
        if (myDir != DOWN)
        {
            newDir = UP;
        }
        break;

        case 's': case 'S':
        if (myDir != UP)
        {
            newDir = DOWN;
        }
        break;

        case 'a': case 'A':
        if (myDir != RIGHT)
        {
            newDir = LEFT;
        }
            break;
            
        case 'd': case 'D':
        if (myDir != LEFT)
        {
            newDir = RIGHT;
        }
            break;
        default:
        break;
    }
    myDir = newDir;
    mainGameMechsRef->clearInput();
}

void Player::movePlayer()
{
    // PPA3 Finite State Machine logic
    int boardx = mainGameMechsRef->getBoardSizeX();
    int boardy = mainGameMechsRef->getBoardSizeY();

    objPos head = playerPosList->getHeadElement();
    int x = head.pos->x;
    int y = head.pos->y;
    char symb = head.symbol ? head.symbol : '*';

    if (myDir == STOP)
    {
        return;
    }

    if (myDir == UP)
    {
        y--;
    }
    else if (myDir == DOWN)
    {
        y++;    
    }
    else if (myDir == LEFT)
    {
        x--;    
    }
    else if (myDir == RIGHT)
    {
        x++;    
    }

    if (x <=0)
    {
        x = boardx -2;
    }
    else if(x >= boardx-1)
    {
        x = 1;
    }
    if (y <=0)
    {
        y = boardy -2;
    }
    else if(y >= boardy-1)
    {
        y = 1;
    }

    int bodySize = playerPosList->getSize();
    bool hitSelf = false;

    for (int i=0; i<bodySize; i++){
        objPos bodypart = playerPosList->getElement(i);
        if (bodypart.pos->x == x &&bodypart.pos->y ==y){
            hitSelf =true;
            break;
        }
    }
    if (hitSelf){
        mainGameMechsRef->setLoseFlag();
        mainGameMechsRef->setExitTrue();
        return;
    }

    objPos newHead;
    newHead.setObjPos(x, y, symb);
    objPos foodPos = mainGameMechsRef->getFoodPos();
    bool ateFood = (x == foodPos.pos->x && y == foodPos.pos->y);

    if (ateFood){
        mainGameMechsRef->incrementScore();

        playerPosList->insertHead(newHead);

        objPosArrayList bodyList;
        int size = playerPosList->getSize();
        for (int i =0; i<size; ++i){
            bodyList.insertTail(playerPosList->getElement(i));
        }
        mainGameMechsRef->generateFood(bodyList);
    }
    else{
        playerPosList->insertHead(newHead);
        playerPosList->removeTail();
    }

}

// More methods to be added
#include "Inky.h"

Inky :: Inky(){
}

void Inky::loadTexture(SDL_Renderer *renderer){
    texture = IMG_LoadTexture(renderer, "Graphics/Ghost.png");
}

void Inky::update(std::vector<std::vector<int>> *maze, SDL_Rect *rect, SDL_Rect *rect2, char direction,SDL_Renderer *renderer){
    int x, y, y1, x1;
    if(ghostMode == "chase"){
        x = (*rect).x / 16;
        y = ((*rect).y - MARGE) / 16;
        x1 = (*rect2).x / 16;
        y1 =  ((*rect2).y - MARGE) /16;
        x += (x-x1);
        y += (y-y1);
        switch (direction){
            case 'R':
                x = x+2;
                break;
            case 'L':
                x = x-2;
                break;
            case 'U':
                y = y-2;
                break;
            case 'D':
                y = y+2;
                break;
            }
    }
    else if(ghostMode == "dispersion"){
        if(beginning > 0){
            x = 26;
            y = 1;
        }
        else{
            x = dispersionPosX;
            y = dispersionPosY;
        }
    }
    else if(ghostMode == "purchassed"){
        purschassedDirection(maze,&x,&y);
    }
    else{//ghostMode == "eaten"
        x = initialPosX;
        y = initialPosY;
        if(dstRect.x / 16 == initialPosX && (dstRect.y - MARGE) / 16 == initialPosY){
            ghostMode = "dispersion";
            ghostModeTimer = 210;
            beginning = 15;
        }
    }
    
    actualTimer = SDL_GetTicks();
    if(actualTimer - afterTimer >= 120){
        
        whichMoveToDo(maze,x,y);
        afterTimer = actualTimer;
        if(beginning != 0  && ghostMode == "dispersion")
            beginning--;
        ghostModeTimer -= 30;
        if((ghostModeTimer <= 0 && ghostMode == "dispersion" ) || (ghostModeTimer <= 0 && ghostMode == "purchassed")){
            ghostMode = "chase";
            ghostModeTimer = 600;
        }
        if(ghostModeTimer <= 0 && ghostMode == "chase"){
            ghostMode = "dispersion";
            ghostModeTimer = 210;
        }
    }
    
    dstRect.x += xVelocity;
    dstRect.y += yVelocity;
    //
    /*SDL_Rect recta = {x*16, y*16 + MARGE, 16,16};
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_RenderFillRect(renderer,&recta);*/
    if(dstRect.x == 448){
        dstRect.x = 0;
    }
    else if(dstRect.x == 0){
        dstRect.x = 432;
    }
    if(ghostMode != "eaten")
        srcRect.x = 20 * int(((SDL_GetTicks() / 50) % 2));
}

void Inky::whichMoveToDo(std::vector<std::vector<int>> *maze, int x, int y){
    int xPos = dstRect.x/16;
    int yPos = (dstRect.y - MARGE) / 16;
    int distance[4] = {MAXDISTANCE, MAXDISTANCE, MAXDISTANCE, MAXDISTANCE};
    //ordre de priorite haut gauche bas droite
    if(((*maze)[yPos-1][xPos] == 0 || (*maze)[yPos-1][xPos] == 1 || (*maze)[yPos-1][xPos] == 2 || (*maze)[yPos-1][xPos] == 433 || (*maze)[yPos-1][xPos] == 434) && movementDirection != 'D'){//haut
        distance[0] = (y - (yPos-1))*(y - (yPos-1)) + (x - xPos)*(x - xPos);
    }
    if(((*maze)[yPos][xPos-1] == 0 || (*maze)[yPos][xPos-1] == 1 || (*maze)[yPos][xPos-1] == 2) && movementDirection != 'R'){//gauche
        distance[1] = (y - yPos)*(y - yPos) + (x - (xPos-1))*(x - (xPos-1));
    }
    if(((*maze)[yPos+1][xPos] == 0 || (*maze)[yPos+1][xPos] == 1 || (*maze)[yPos+1][xPos] == 2) && movementDirection != 'U'){//bas
        distance[2] = (y - (yPos+1))*(y - (yPos+1)) + (x - xPos)*(x - xPos);
    }
    if(((*maze)[yPos][xPos+1] == 0 || (*maze)[yPos][xPos+1] == 1 || (*maze)[yPos][xPos+1] == 2) && movementDirection != 'L'){//droite
        distance[3] = (y - yPos)*(y - yPos) + (x - (xPos+1))*(x - (xPos+1));
    }
    if(ghostMode == "eaten" && ((*maze)[yPos+1][xPos] == 433 || (*maze)[yPos+1][xPos] == 434)){
        distance[2] = (y - (yPos+1))*(y - (yPos+1)) + (x - xPos)*(x - xPos);
    }
    int distanceMinimale = distance[0];
    int pos = 0;
    for(int i = 1; i < 4; i++){
        if(distance[i] < distanceMinimale){
            distanceMinimale = distance[i];
            pos = i;
        }
    }
    if(pos == 0){//haut
        xVelocity = 0;
        yVelocity = -4;
        movementDirection = 'U';
    }
    else if(pos == 1){//gauche
        xVelocity = -4;
        yVelocity = 0;
        movementDirection = 'L';
    }
    else if(pos == 2){//bas
        xVelocity = 0;
        yVelocity = 4;
        movementDirection = 'D';
    }
    else{//droite
        xVelocity = 4;
        yVelocity = 0;
        movementDirection = 'R';
    }

}

void Inky:: purschassedDirection(std::vector<std::vector<int>> *maze, int *x, int *y){
    std::vector<char> possibleDirection;
    int xPos = dstRect.x/16;
    int yPos = (dstRect.y - MARGE) / 16;
    //
    if(((*maze)[yPos-1][xPos] == 0 || (*maze)[yPos-1][xPos] == 1 || (*maze)[yPos-1][xPos] == 2 ) && movementDirection != 'D'){//haut
        possibleDirection.push_back('U');
    }
    if(((*maze)[yPos][xPos-1] == 0 || (*maze)[yPos][xPos-1] == 1 || (*maze)[yPos][xPos-1] == 2) && movementDirection != 'R'){//gauche
        possibleDirection.push_back('L');
    }
    if(((*maze)[yPos+1][xPos] == 0 || (*maze)[yPos+1][xPos] == 1 || (*maze)[yPos+1][xPos] == 2) && movementDirection != 'U'){//bas
        possibleDirection.push_back('D');
    }
    if(((*maze)[yPos][xPos+1] == 0 || (*maze)[yPos][xPos+1] == 1 || (*maze)[yPos][xPos+1] == 2) && movementDirection != 'L'){//droite
        possibleDirection.push_back('R');
    }
    std::random_device rd;  // Générateur de nombre aléatoire matériel
    std::mt19937 gen(rd()); // Mersenne Twister PRNG
    std::uniform_int_distribution<int> distrib(1, 100); // Nombre entre 1 et 100
    int number = distrib(gen);
    int ecart = number/possibleDirection.size();
    int position = 0;
    for(int i = 0; i < possibleDirection.size(); i++){
        if(number >= (i*ecart) && number < (i+1)*ecart){
            position = i;
        }
    }
    switch (possibleDirection[position])
    {
    case 'R':
        (*x) = xPos + 1;
        (*y) = yPos;
        break;
    case 'L':
        (*x) = xPos - 1;
        (*y) =  yPos;
        break;
    case 'U':
        (*x) = xPos;
        (*y) =  yPos - 1;
        break;
    case 'D':
        (*x) = xPos;
        (*y) = yPos;
        break;
    }
}
void Inky::setTimer(){
    ghostModeTimer = 900;
}

void Inky::draw(SDL_Renderer *renderer){
    if(ghostMode == "chase" || ghostMode == "dispersion"){
        if(movementDirection == 'U'){
            srcRect.y = 220;
            SDL_RenderCopy(renderer,texture, &srcRect,&dstRect);
        }
        else if(movementDirection == 'D'){
            srcRect.y = 160;
            SDL_RenderCopy(renderer,texture, &srcRect,&dstRect);
        }
        else if(movementDirection == 'R'){
            srcRect.y = 200;
            SDL_RenderCopy(renderer,texture, &srcRect,&dstRect);
        }
        else {
            srcRect.y = 180;
            SDL_RenderCopy(renderer,texture, &srcRect,&dstRect);
        }
    }    
    else if( ghostMode == "purchassed"){
        srcRect.y = 360;
        SDL_RenderCopy(renderer,texture, &srcRect,&dstRect);
    } 
    else{//eaten
        if(movementDirection == 'U'){
            srcRect.y = 340;
            srcRect.x = 20;
            SDL_RenderCopy(renderer,texture, &srcRect,&dstRect);
        }
        else if(movementDirection == 'D'){
            srcRect.y = 320;
            srcRect.x = 0;
            SDL_RenderCopy(renderer,texture, &srcRect,&dstRect);
        }
        else if(movementDirection == 'R'){
            srcRect.y = 340;
            srcRect.x = 0;
            SDL_RenderCopy(renderer,texture, &srcRect,&dstRect);
        }
        else {
            srcRect.y = 320;
            srcRect.x = 20;
            SDL_RenderCopy(renderer,texture, &srcRect,&dstRect);
        }
    }
}
SDL_Rect* Inky::getRect(){
    return &dstRect;
}
void Inky:: changeMode(std::string mode){
    ghostMode = mode;
}
std::string Inky::getGhostMode(){
    return ghostMode;
}

void Inky::restart(){
    srcRect = {0, 140, 20, 20};
    dstRect = {176, 208 + MARGE, 20, 20};
    int xVelocity = 4;
    int yVelocity = 0;
    ghostMode = "dispersion";//chase dispersion
    movementDirection = 'R';
    int ghostModeTimer = 210;
    beginning = 6;
}

Inky :: ~Inky(){
    SDL_DestroyTexture(texture);
}
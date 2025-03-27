#include "Pacman.h"

Pacman::Pacman(){
    
}

void Pacman::update(std::vector<std::vector<int>> *maze, Binky *binky, Pinky *pinky, Inky *inky, Clyde *clyde, int *score){
    if(dead){
        srcRect.x = 20 * int(((SDL_GetTicks() / 50) % 14));
    }
    else{
        int a = 0;
        if(xVelocity == 4 || yVelocity == 4){
            a = (*maze)[((dstRect.y - MARGE) + 4 * yVelocity) / 16][(dstRect.x + 4 * xVelocity) / 16];
        }
        else{
        a = (*maze)[((dstRect.y - MARGE) + yVelocity) / 16][(dstRect.x+xVelocity) / 16];
        }

        if(a == 0 || a == 1 || a== 2 ){
            dstRect.x += xVelocity;
            dstRect.y += yVelocity;
            canMove = true;
        }
        else{
            canMove = false;
        }
        if(canMove){
            srcRect.x = 20 * int(((SDL_GetTicks() / 50) % 7));
        }
        else{
            srcRect.x = 40;
        }
        //supprimer les pacgum
        if((*maze)[(dstRect.y - MARGE) / 16][dstRect.x / 16] == 0){
            (*maze)[(dstRect.y - MARGE) / 16][dstRect.x / 16] = 1;
            (*score) += 10;
        }
        if((*maze)[(dstRect.y - MARGE) / 16][dstRect.x / 16] == 2){//super pacgom mange
            (*binky).changeMode("purchassed");
            (*binky).setTimer();
            (*pinky).changeMode("purchassed");
            (*pinky).setTimer();
            (*inky).changeMode("purchassed");
            (*inky).setTimer();
            (*clyde).changeMode("purchassed");
            (*clyde).setTimer();
            (*maze)[(dstRect.y - MARGE) / 16][dstRect.x / 16] = 1;
            (*score) += 50;
        }
        if(dstRect.x == 448){
            dstRect.x = 0;
        }
        else if(dstRect.x == 0){
            dstRect.x = 432;
        }
    }
    
}


void Pacman::move(char directionA){
        switch (directionA)
        {
        case 'R':
            xVelocity = 4;
            yVelocity = 0;
            angle = 0;
            direction = 'R';
            break;
        case 'L':
            xVelocity = -4;
            yVelocity = 0;
            angle = -180;
            direction = 'L';
            break;
        case 'U':
            xVelocity = 0;
            yVelocity = -4;
            angle = -90;
            direction = 'U';
            break;
        case 'D':
            xVelocity = 0;
            yVelocity = 4;
            angle = 90;
            direction = 'D';;
            break;
        
        }
}
void Pacman::draw(SDL_Renderer *renderer){
    if(dead){
        SDL_RenderCopy(renderer, loseTexture,&srcRect,&dstRect);
    }
    else{
        SDL_RenderCopyEx(renderer,texture, &srcRect,&dstRect,angle,NULL, SDL_FLIP_NONE);
    } 
}

void Pacman::loadTexture(SDL_Renderer *renderer){
    texture = IMG_LoadTexture(renderer, "Graphics/pacman.png");
    loseTexture = IMG_LoadTexture(renderer, "Graphics/losepacman.png");
}

SDL_Rect* Pacman::getRect(){
    return &dstRect;
}

char Pacman::getDirection(){
    return direction;
}

void Pacman::restart(){
    dstRect = {208, 368 + MARGE, 20, 20};
    srcRect = {0, 0, 20, 20};
    angle = 0;
    xVelocity = 4;
    yVelocity = 0;
    direction = 'R';
    canMove = true;
}

void Pacman::setDead(){
    if(dead){
        dead = false;
    }
    else{
        dead = true;
    }
}

Pacman::~Pacman(){
    SDL_DestroyTexture(texture);
    SDL_DestroyTexture(loseTexture);
}

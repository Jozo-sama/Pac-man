#include "Pacman.h"

Pacman::Pacman(){
    
}

void Pacman::update(int maze[31][28]){
    srcRect.x = 20 * int(((SDL_GetTicks() / 50) % 7));
    
    if(maze[(int)(dstRect.y)/16][(int)(dstRect.x + 4)%16] == 0){
        dstRect.x += xVelocity;
    }
    else if(maze[(int)(dstRect.y + 4)/16][(int)(dstRect.x)%16] == 0){
        dstRect.y += yVelocity;
    }
}


void Pacman::move(char direction){
    switch (direction)
    {
    case 'R':
        xVelocity = 4;
        yVelocity = 0;
        angle = 0;
        break;
    case 'L':
        xVelocity = -4;
        yVelocity = 0;
        angle = -180;
        break;
    case 'U':
        xVelocity = 0;
        yVelocity = -4;
        angle = -90;
        break;
    case 'D':
        xVelocity = 0;
        yVelocity = 4;
        angle = 90;
        break;
    
    }
}
void Pacman::draw(SDL_Renderer *renderer){
    SDL_RenderCopyEx(renderer,texture, &srcRect,&dstRect,angle,NULL, SDL_FLIP_NONE);
}

void Pacman::loadTexture(SDL_Renderer *renderer){
    texture = IMG_LoadTexture(renderer, "Graphics/pacman.png");
}

Pacman::~Pacman(){
    SDL_DestroyTexture(texture);
}

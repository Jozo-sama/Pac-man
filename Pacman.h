#ifndef PACMAN_H
#define PACMAN_H
#include <SDL.h>
#include <SDL_image.h>
#include <iostream>
#include <vector>
#include "Binky.h"
#include "Pinky.h"
#include "Inky.h"
#include "Clyde.h"
#define MARGE 64
class Pacman{
    public:
        Pacman();
        void update(std::vector<std::vector<int>> *maze, Binky *binky, Pinky *pinky, Inky *inky, Clyde *clyde, int *score);
        void move(char directioA);
        void loadTexture(SDL_Renderer *renderer);
        void draw(SDL_Renderer *renderer);
        void restart();
        SDL_Rect *getRect();
        char getDirection();
        void setDead();
        ~Pacman();
    private:
        SDL_Rect dstRect = {208, 368 + MARGE, 20, 20};
        SDL_Rect srcRect = {0, 0, 20, 20};
        SDL_Texture *texture = nullptr;
        SDL_Texture *loseTexture = nullptr;
        int angle = 0;
        int xVelocity = 4;
        int yVelocity = 0;
        char direction = 'R';
        bool canMove = true;
        bool dead = false;
};
#endif
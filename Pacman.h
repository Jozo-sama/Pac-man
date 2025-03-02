#ifndef PACMAN_H
#define PACMAN_H
#include <SDL.h>
#include <SDL_image.h>
#include <iostream>

class Pacman{
    public:
        Pacman();
        void update(int maze[31][28]);
        void move(char direction);
        void loadTexture(SDL_Renderer *renderer);
        void draw(SDL_Renderer *renderer);
        ~Pacman();
    private:
        SDL_Rect dstRect = {224, 368, 20, 20};
        SDL_Rect srcRect = {0, 0, 20, 20};
        SDL_Texture *texture = nullptr;
        int angle = 0;
        int xVelocity = 4;
        int yVelocity = 0;
};
#endif
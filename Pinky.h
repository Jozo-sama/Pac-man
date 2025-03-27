#ifndef PINKY_H
#define PINKY_H
#include <SDL.h>
#include <SDL_image.h>
#include <iostream>
#include <vector>
#include <math.h>
#include <string>
#include <random>
#define MAXDISTANCE 10000000
#define MARGE 64

class Pinky{
    public:
        Pinky();
        void update(std::vector<std::vector<int>> *maze,SDL_Rect *rect, char direction, SDL_Renderer *renderer);
        void loadTexture(SDL_Renderer *renderer);
        void draw(SDL_Renderer *renderer);
        void whichMoveToDo(std::vector<std::vector<int>> *maze, int x, int y);
        SDL_Rect *getRect();
        void changeMode(std::string mode);
        void purschassedDirection(std::vector<std::vector<int>> *maze, int *x, int *y);
        void setTimer();
        void restart();
        std::string getGhostMode();
        ~Pinky();
    private:
        SDL_Rect srcRect = {0, 220, 20, 20};
        SDL_Rect dstRect = {208, 208 + MARGE, 20, 20};
        SDL_Texture *texture = nullptr;
        int xVelocity = 4;
        int yVelocity = 0;
        std::string ghostMode = "dispersion";
        char movementDirection = 'R';
        int actualTimer = 0, afterTimer = 0;
        int ghostModeTimer = 210;

        int dispersionPosX = 1, dispersionPosY = 1;
        int initialPosX = 13, initialPosY = 13;
        int beginning = 6;
};

#endif
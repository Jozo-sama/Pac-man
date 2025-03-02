#include "Game.h"

void Game:: init(){

    SDL_Init(SDL_INIT_VIDEO);
    
    window = SDL_CreateWindow("Doodle Jump", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    icon = IMG_Load("Graphics/icon.png");
    SDL_SetWindowIcon(window,icon);
    mazeTexture = IMG_LoadTexture(renderer, "Graphics/maze.png");
    pacman.loadTexture(renderer);
}

void Game:: render(){

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    for(int j = 0; j < 31; j++){
        for(int i = 0; i < 28; i++){
            if(maze[j][i] != 0 && maze[j][i]!=1 && maze[j][i]!=2){
                srcRect.x = (i * 16);
                srcRect.y = (j * 16) + 48;
                destRect.x = i*16;
                destRect.y = j*16;
                SDL_RenderCopy(renderer,mazeTexture,&srcRect, &destRect);
            }
            else if(maze[j][i] == 1){
                SDL_SetRenderDrawColor(renderer, 255, 0 , 0 , 255);
                destRect.x = i*16;
                destRect.y = j*16;
                SDL_RenderFillRect(renderer,&destRect);
            }
            else if(maze[j][i] == 2){
                SDL_SetRenderDrawColor(renderer, 0, 255 , 0 , 255);
                destRect.x = i*16;
                destRect.y = j*16;
                SDL_RenderFillRect(renderer,&destRect);
            }
            else{
                SDL_SetRenderDrawColor(renderer, 0, 0 , 255 , 255);
                destRect.x = i*16;
                destRect.y = j*16;
                SDL_RenderFillRect(renderer,&destRect);
            }
        }
    }
    pacman.draw(renderer);
    SDL_RenderPresent(renderer);

}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_KEYDOWN:
                switch(event.key.keysym.sym){
                    case SDLK_RIGHT:
                        pacman.move('R');
                        break;
                    case SDLK_LEFT:
                        pacman.move('L');
                        break;
                    case SDLK_UP:
                        pacman.move('U');
                        break;
                    case SDLK_DOWN:
                        pacman.move('D');
                        break;
                }
            break;
            case SDL_QUIT:
                running = false;
                break;
        }
    }
}

void Game:: update(){
    while(running){
        actuelTimer = SDL_GetTicks();
        if(actuelTimer-afterGraphicTimer >= fps){
            pacman.update(maze);
            render();
            afterGraphicTimer = actuelTimer;
        } 
        handleEvents();  
    }
}

void Game:: clean(){
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyTexture(mazeTexture);
    SDL_FreeSurface(icon);
    SDL_Quit();
}

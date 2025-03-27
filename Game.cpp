#include "Game.h"

void Game:: init(){

    SDL_Init(SDL_INIT_VIDEO);
    
    window = SDL_CreateWindow("Pac-Man", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    TTF_Init();

    icon = IMG_Load("Graphics/icon.png");

    SDL_SetWindowIcon(window,icon);
    scoreFont = TTF_OpenFont("Font/OdisseiaTest-Black.otf",20);
    bestScore = readBestScore();
    mazeTexture = IMG_LoadTexture(renderer, "Graphics/maze.png");
    superGumTexture = IMG_LoadTexture(renderer, "Graphics/superGum.png");
    simpleGumTexture = IMG_LoadTexture(renderer, "Graphics/simpleGum.png");
    pacmanLifeTexture = IMG_LoadTexture(renderer, "Graphics/pacman.png");
    pacman.loadTexture(renderer);
    
    binky.loadTexture(renderer); 
    pinky.loadTexture(renderer);
    inky.loadTexture(renderer);
    clyde.loadTexture(renderer);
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
                destRect.y = j*16 + MARGE;
                SDL_RenderCopy(renderer,mazeTexture,&srcRect, &destRect);
            }
            else if(maze[j][i] == 1){
                //
            }
            else if(maze[j][i] == 2){
                SDL_SetRenderDrawColor(renderer, 0, 255 , 0 , 255);
                destRect.x = i*16;
                destRect.y = j*16 + MARGE;
                SDL_RenderCopy(renderer,superGumTexture,NULL,&destRect);
            }
            else{
                SDL_SetRenderDrawColor(renderer, 0, 0 , 255 , 255);
                destRect.x = i*16;
                destRect.y = j*16 + MARGE;
                SDL_RenderCopy(renderer,simpleGumTexture,NULL,&destRect);
            }
        }
    }
    pacman.draw(renderer);
    binky.draw(renderer);
    pinky.draw(renderer);
    inky.draw(renderer);
    clyde.draw(renderer);

    std::string a = std::to_string(score);
    scoreSurface = TTF_RenderText_Blended(scoreFont, a.c_str(), {255,255,255,SDL_ALPHA_OPAQUE});
    scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);
    SDL_QueryTexture(scoreTexture, NULL, NULL, &iW, &iH);
    scoreRect = {60 - iW/2, 35, scoreSurface->w, scoreSurface->h};
    SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);

    a = std::to_string(bestScore);
    scoreSurface = TTF_RenderText_Blended(scoreFont, a.c_str(), {255,255,255,SDL_ALPHA_OPAQUE});
    scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);
    SDL_QueryTexture(scoreTexture, NULL, NULL, &iW, &iH);
    scoreRect = {224 - iW/2, 35, scoreSurface->w, scoreSurface->h};
    SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);

    scoreSurface = TTF_RenderText_Blended(scoreFont, highScore.c_str(), {255,255,255,SDL_ALPHA_OPAQUE});
    scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);
    SDL_QueryTexture(scoreTexture, NULL, NULL, &iW, &iH);
    scoreRect = {224 - iW/2, 10, scoreSurface->w,scoreSurface->h};
    SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);

    scoreSurface = TTF_RenderText_Blended(scoreFont, scoreText.c_str(), {255,255,255,SDL_ALPHA_OPAQUE});
    scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);
    SDL_QueryTexture(scoreTexture, NULL, NULL, &iW, &iH);
    scoreRect = {60 -iW/2, 10, scoreSurface->w,scoreSurface->h};
    SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);

    for(int i = 0; i < pacmanLife; i++){
        pacmanLifeDestinationRect.x = i*20 + 20;
        SDL_RenderCopy(renderer, pacmanLifeTexture,&pacmanLifeSourceRect, &pacmanLifeDestinationRect);
    }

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
            pacman.update(&maze,&binky,&pinky,&inky,&clyde,&score);
            render();
            binky.update(&maze,pacman.getRect(),renderer);
            pinky.update(&maze,pacman.getRect(),pacman.getDirection(),renderer);
            inky.update(&maze,pacman.getRect(),binky.getRect(),pacman.getDirection(),renderer);
            clyde.update(&maze,pacman.getRect(),renderer);
            SDL_RenderPresent(renderer);
            if(SDL_HasIntersection(pacman.getRect(),binky.getRect())){
                if(binky.getGhostMode()=="purchassed"){
                    binky.changeMode("eaten");
                    score += 200;
                }
                else if(binky.getGhostMode() != "eaten"){//il faut exclure ce cas car quand pacman mange le fantome lorsque il rentre dans l'etat de defaite il est toujours en contact avec pacman donc ca va excuter cette partie qu'on ne veut pas du tout executer
                    if(pacmanLife == 0){
                        running = false;
                        pacman.setDead();
                        for(int i = 0; i < 14; i++){
                            SDL_Delay(50);
                            pacman.update(&maze,&binky,&pinky,&inky,&clyde,&score);
                            render();
                        }
                    }
                    else{
                        pacmanLife--;
                        pacman.setDead();
                        for(int i = 0; i < 14; i++){
                            SDL_Delay(50);
                            pacman.update(&maze,&binky,&pinky,&inky,&clyde,&score);
                            render();
                        }
                        pacman.setDead();
                        pacman.restart();
                        binky.restart();
                        inky.restart();
                        pinky.restart();
                        clyde.restart();
                        render();
                        Uint32 restartTime = SDL_GetTicks();
                        while (SDL_GetTicks() - restartTime < 2000) {
                            SDL_Delay(1);  // Boucle non bloquante
                        }
                    }
                }
            }
            if(SDL_HasIntersection(pacman.getRect(),pinky.getRect())){
                if(pinky.getGhostMode()=="purchassed"){
                    pinky.changeMode("eaten");
                    score += 200;
                }
                else if(pinky.getGhostMode() != "eaten"){
                    if(pacmanLife == 0){
                        running = false;
                        pacman.setDead();
                        for(int i = 0; i < 14; i++){
                            SDL_Delay(50);
                            pacman.update(&maze,&binky,&pinky,&inky,&clyde,&score);
                            render();
                        }
                    }
                    else{
                        pacmanLife--;
                        pacman.setDead();
                        for(int i = 0; i < 14; i++){
                            SDL_Delay(50);
                            pacman.update(&maze,&binky,&pinky,&inky,&clyde,&score);
                            render();
                        }
                        pacman.setDead();
                        pacman.restart();
                        binky.restart();
                        inky.restart();
                        pinky.restart();
                        clyde.restart();
                        render();
                        Uint32 restartTime = SDL_GetTicks();
                        while (SDL_GetTicks() - restartTime < 2000) {
                            SDL_Delay(1);  // Boucle non bloquante
                        }
                    }
                }
            }
            if(SDL_HasIntersection(pacman.getRect(),inky.getRect())){
                if(inky.getGhostMode()=="purchassed"){
                    inky.changeMode("eaten");
                    score += 200;
                }
                else if(inky.getGhostMode() != "eaten"){
                    if(pacmanLife == 0){
                    }
                    else{
                        pacmanLife--;
                        pacman.setDead();
                        for(int i = 0; i < 14; i++){
                            SDL_Delay(50);
                            pacman.update(&maze,&binky,&pinky,&inky,&clyde,&score);
                            render();
                        }
                        pacman.setDead();
                        pacman.restart();
                        binky.restart();
                        inky.restart();
                        pinky.restart();
                        clyde.restart();
                        render();
                        Uint32 restartTime = SDL_GetTicks();
                        while (SDL_GetTicks() - restartTime < 2000) {
                            SDL_Delay(1);  // Boucle non bloquante
                        }
                    }
                }
            }
            if(SDL_HasIntersection(pacman.getRect(),clyde.getRect())){
                if(clyde.getGhostMode()=="purchassed"){
                    clyde.changeMode("eaten");
                    score += 200;
                }
                else if(clyde.getGhostMode() != "eaten"){
                    if(pacmanLife == 0){
                        running = false;
                        pacman.setDead();
                        for(int i = 0; i < 14; i++){
                            SDL_Delay(50);
                            pacman.update(&maze,&binky,&pinky,&inky,&clyde,&score);
                            render();
                        }
                    }
                    else{
                        pacmanLife--;
                        pacman.setDead();
                        for(int i = 0; i < 14; i++){
                            SDL_Delay(50);
                            pacman.update(&maze,&binky,&pinky,&inky,&clyde,&score);
                            render();
                        }
                        pacman.setDead();
                        pacman.restart();
                        binky.restart();
                        inky.restart();
                        pinky.restart();
                        clyde.restart();
                        render();
                        Uint32 restartTime = SDL_GetTicks();
                        while (SDL_GetTicks() - restartTime < 2000) {
                            SDL_Delay(1);  // Boucle non bloquante
                        }
                    }
                }
            }
            afterGraphicTimer = actuelTimer;
        } 
        handleEvents();  
    }
}

void Game:: clean(){
    stockBestScore();
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyTexture(mazeTexture);
    SDL_DestroyTexture(superGumTexture);
    SDL_DestroyTexture(simpleGumTexture);
    SDL_DestroyTexture(pacmanLifeTexture);
    SDL_FreeSurface(icon);
    SDL_FreeSurface(scoreSurface);
    SDL_DestroyTexture(scoreTexture);
    TTF_CloseFont(scoreFont);
    TTF_Quit();
    SDL_Quit();
}
void Game::stockBestScore(){
    
    if(score > bestScore)
    {
        std::ofstream fichier("bestscore.txt",std::ios::trunc );
        if(fichier.is_open()){
            fichier << score; 
            fichier.close();    
        }
        else{
            std::cout<<"Impossible d'ouvrir le fichier pour stcoker\n";
        }
    }
}

int Game::readBestScore(){
    std::ifstream fichier("bestscore.txt");
    int actuelBestScore = 0;
    if(fichier.is_open()){
        fichier >> actuelBestScore;
        fichier.close();
    }
    else{
        std::cout<<"Impossible d'ouvrir le fichier pour lire\n";
    }
    return actuelBestScore;
}

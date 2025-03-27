#ifndef GAME_H
#define GAME_H
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>
#include <string>
#include "Pacman.h"
#include <iostream>
#include <vector>
#include <fstream>
#include "Binky.h"
#include "Pinky.h"
#include "Inky.h"
#include "Clyde.h"
#define MARGE 64

class Game{

    public:
        void init();//methode qui se charge de créer la fenetre, charger les textures et initaliser le jeu
        void render();//méthode qui s'occupe du rendu de la fenetre
        void update();//methode de mise à jour du jeu, contient le timer du jeu, et la mise à jour des différents element du jeu
        void handleEvents();//méthode qui s'occupe de la gestion des clics du joueur
        void clean();//méthode qui libère les ressources mémoires allouées dynamiquement dans le jeu
        void stockBestScore();//stocker le meilleur score du joueur dans un fichier
        int readBestScore();//recupere le meilleur score du joueur du fichier ou il est stocké
    private:
        SDL_Window *window = nullptr;//pointeur de la fenetre du jeu
        SDL_Renderer *renderer = nullptr;//pointeur vers le rendu du jeu
        int WIDTH = 448 , HEIGHT= 600;//largeur et hauteur de la fenetre
        int  actuelTimer = 0, afterGraphicTimer = 0, fps = 33;//variable qui permette de definir le timer du jeu qui est de 33ms
        bool running = true;//bool qui maintient l'execution du programme grâce à une boucle
        SDL_Surface *icon = nullptr;//surface pour stocker l'icone du jeu
        SDL_Event event;//utilisé pour la gestion des évènements du jeu

        Pacman pacman = Pacman();//instance de la classe pacman
        Binky binky = Binky();//instance de la classe binky
        Pinky pinky = Pinky();//instance de la classe pinky
        Inky inky = Inky();//instance de la classe inky
        Clyde clyde = Clyde();//instance de la classe clyde

        SDL_Rect destRect = {0, 0, 16, 16}; //rect à utiliser lors de l'affichage des images
        SDL_Rect srcRect = {0, 0, 16, 16};
        SDL_Texture *mazeTexture = nullptr;
        SDL_Texture *superGumTexture = nullptr;
        SDL_Texture *simpleGumTexture = nullptr;
        std::vector <std::vector <int>> maze= {
            {84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111},
            {112,0,0,0,0,0,0,0,0,0,0,0,0,125,126,0,0,0,0,0,0,0,0,0,0,0,0,139},
            {140,0,142,143,144,145,0,147,148,149,150,151,0,153,154,0,156,157,158,159,160,0,162,163,164,165,0,167},
            {168,2,170,171,172,173,0,175,176,177,178,179,0,181,182,0,184,185,186,187,188,0,190,191,192,193,2,195},
            {196,0,198,199,200,201,0,203,204,205,206,207,0,209,210,0,212,213,214,215,216,0,218,219,220,221,0,223},
            {224,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,251},
            {252,0,254,255,256,257,0,259,260,0,262,263,264,265,266,267,268,269,0,271,272,0,274,275,276,277,0,279},
            {280,0,282,283,284,285,0,287,288,0,290,291,292,293,294,295,296,297,0,299,300,0,302,303,304,305,0,307},
            {308,0,0,0,0,0,0,315,316,0,0,0,0,321,322,0,0,0,0,327,328,0,0,0,0,0,0,335},
            {336,337,338,339,340,341,0,343,344,345,346,347,1,349,350,1,352,353,354,355,356,0,358,359,360,361,362,363},
            {364,365,366,367,368,369,0,371,372,373,374,375,1,377,378,1,380,381,382,383,384,0,386,387,388,389,390,391},
            {392,393,394,395,396,397,0,399,400,1,1,1,1,1,1,1,1,1,1,411,412,0,414,415,416,417,418,419},
            {420,421,422,423,424,425,0,427,428,1,430,431,432,433,434,435,436,437,1,439,440,0,442,443,444,445,446,447},
            {448,449,450,451,452,453,0,455,456,1,458,1,1,1,1,1,1,465,1,467,468,0,470,471,472,473,474,475},
            {1,1,1,1,1,1,0,1,1,1,486,1,1,1,1,1,1,493,1,1,1,0,1,1,1,1,1,1},
            {504,505,506,507,508,509,0,511,512,1,514,1,1,1,1,1,1,521,1,523,524,0,526,527,528,529,530,531},
            {532,533,534,535,536,537,0,539,540,1,542,543,544,545,546,547,548,549,1,551,552,0,554,555,556,557,558,559},
            {560,561,562,563,564,565,0,567,568,1,1,1,1,1,1,1,1,1,1,579,580,0,582,583,584,585,586,587},
            {588,589,590,591,592,593,0,595,596,1,598,599,600,601,602,603,604,605,1,607,608,0,610,611,612,613,614,615},
            {616,617,618,619,620,621,0,623,624,1,626,627,628,629,630,631,632,633,1,635,636,0,638,639,640,641,642,643},
            {644,0,0,0,0,0,0,0,0,0,0,0,0,657,658,0,0,0,0,0,0,0,0,0,0,0,0,671},
            {672,0,674,675,676,677,0,679,680,681,682,683,0,685,686,0,688,689,690,691,692,0,694,695,696,697,0,699},
            {700,0,702,703,704,705,0,707,708,709,710,711,0,713,714,0,716,717,718,719,720,0,722,723,724,725,0,727},
            {728,2,0,0,732,733,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,750,751,0,0,2,755},
            {756,757,758,0,760,761,0,763,764,0,766,767,768,769,770,771,772,773,0,775,776,0,778,779,0,781,782,783},
            {784,785,786,0,788,789,0,791,792,0,794,795,796,797,798,799,800,801,0,803,804,0,806,807,0,809,810,811},
            {812,0,0,0,0,0,0,819,820,0,0,0,0,825,826,0,0,0,0,831,832,0,0,0,0,0,0,839},
            {840,0,842,843,844,845,846,847,848,849,850,851,0,853,854,0,856,857,858,859,860,861,862,863,864,865,0,867},
            {868,0,870,871,872,873,874,875,876,877,878,879,0,881,882,0,884,885,886,887,888,889,890,891,892,893,0,895},
            {896,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,923},
            {924,925,926,927,928,929,930,931,932,933,934,935,936,937,938,939,940,941,942,943,944,945,946,947,948,949,950,951}};
        TTF_Font *scoreFont;
        int score = 0;
        int bestScore = 0;
        std::string highScore = "HIGH SCORE";
        std::string scoreText = "1UP";
        SDL_Rect scoreRect;
        SDL_Texture *scoreTexture = nullptr;
        SDL_Surface *scoreSurface = nullptr;
        int iW, iH;

        int pacmanLife = 4;
        SDL_Rect pacmanLifeSourceRect = {40, 0, 20, 20};
        SDL_Rect pacmanLifeDestinationRect = {0, 570, 20, 20};
        SDL_Texture *pacmanLifeTexture = nullptr;
};
#endif

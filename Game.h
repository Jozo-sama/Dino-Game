#ifndef GAME_H
#define GAME_H
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>
#include <string>
#include <iostream>
#include <random>
#include <fstream>

class Game{

    public:
        void init();
        void render();
        void update();
        void handleEvents();
        void clean();
        int generateNumber(int min, int max);
        void stockBestScore();
        int readBestScore();
    private:
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        int WIDTH = 900 , HEIGHT= 300;
        int  actuelTimer = 0, afterGraphicTimer = 0, dinoAnimationTimer = 0, birdAnimationTimer = 0, fps = 30, animationFps = 90, birdAnimationFps = 300;
        bool running = true;
        SDL_Surface *icon = nullptr;
        SDL_Event event;
        TTF_Font *font;
        float gameSpeed = -8;
        int cloudSpeed = -1;

        SDL_Rect trackRect1 = {0, 258, 2404, 28};
        SDL_Rect trackRect2 = {2404, 258, 2404, 28};
        SDL_Texture *trackTexture = nullptr;
        SDL_Rect cloudRect1 = {300,25,84, 101};
        SDL_Rect cloudRect2 = {600,125,84, 101};
        SDL_Texture *cloudTexture = nullptr;

        SDL_Rect dinoRect = {0, 192 , 88, 94};
        SDL_Texture *dinoRun1Texture = nullptr;
        SDL_Texture *dinoRun2Texture = nullptr;
        SDL_Texture *dinoJumpTexture = nullptr;
        SDL_Texture *cactus1Texture = nullptr;
        SDL_Texture *cactus2Texture = nullptr;
        SDL_Texture *cactus3Texture = nullptr;
        SDL_Texture *bigcactus1Texture = nullptr;
        SDL_Texture *bigcactus2Texture = nullptr;
        SDL_Texture *bigcactus3Texture = nullptr;
        SDL_Texture *bird1Texture = nullptr;
        SDL_Texture *bird2Texture = nullptr;
        SDL_Rect cactusRect = {900,0,0,0};
        SDL_Rect gameOverRect = {257, 130, 386, 40};
        SDL_Texture *gameOverTexture = nullptr;

        int dinoAnimation = 0;
        int birdAnimation = 1;
        float gravite = 0.5;
        float vitesse = 0.5;
        float impulsion = -13;
        bool jump = false;

        std::mt19937 gen;  
        std::random_device rd;  

        int whichCactusOrBird = 0;

        TTF_Font *scoreFont;
        int score = 0;
        int bestScore = 0;
        std::string highScore = "HI";
        SDL_Rect scoreRect;
        SDL_Texture *scoreTexture = nullptr;
        SDL_Surface *scoreSurface = nullptr;
        int iW, iH;
};

#endif

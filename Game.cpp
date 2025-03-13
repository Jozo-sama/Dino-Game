#include "Game.h"

void Game:: init(){

    SDL_Init(SDL_INIT_VIDEO);
    
    window = SDL_CreateWindow("Dino", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    TTF_Init();

    icon = IMG_Load("Graphics/dino.png");
    SDL_SetWindowIcon(window,icon);

    trackTexture = IMG_LoadTexture(renderer,"Graphics/track.png");
    cloudTexture = IMG_LoadTexture(renderer,"Graphics/cloud.png");
    dinoRun1Texture = IMG_LoadTexture(renderer,"Graphics/dino-run1.png");
    dinoRun2Texture = IMG_LoadTexture(renderer,"Graphics/dino-run2.png");
    dinoJumpTexture = IMG_LoadTexture(renderer,"Graphics/dino-jump.png");
    cactus1Texture = IMG_LoadTexture(renderer, "Graphics/cactus1.png");
    cactus2Texture = IMG_LoadTexture(renderer, "Graphics/cactus2.png");
    cactus3Texture = IMG_LoadTexture(renderer, "Graphics/cactus3.png");
    bigcactus1Texture = IMG_LoadTexture(renderer, "Graphics/big-cactus1.png");
    bigcactus2Texture = IMG_LoadTexture(renderer, "Graphics/big-cactus1.png");
    bigcactus3Texture = IMG_LoadTexture(renderer, "Graphics/big-cactus1.png");
    bird1Texture = IMG_LoadTexture(renderer,"Graphics/bird1.png");
    bird2Texture = IMG_LoadTexture(renderer,"Graphics/bird2.png");
    gameOverTexture = IMG_LoadTexture(renderer,"Graphics/game-over.png");
    whichCactusOrBird = generateNumber(1,7);
    scoreFont = TTF_OpenFont("Font/OdisseiaTest-Black.otf",20);
    bestScore = readBestScore();

}

void Game:: render(){

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer,trackTexture,NULL,&trackRect1);
    SDL_RenderCopy(renderer,trackTexture,NULL,&trackRect2);
    SDL_RenderCopy(renderer,cloudTexture,NULL,&cloudRect1);
    SDL_RenderCopy(renderer,cloudTexture,NULL,&cloudRect2);
    if(jump){
        SDL_RenderCopy(renderer,dinoJumpTexture,NULL,&dinoRect);
    }
    else{
        switch (dinoAnimation){
            case 0:
                SDL_RenderCopy(renderer,dinoRun1Texture,NULL,&dinoRect);
                break;
            case 1:
                SDL_RenderCopy(renderer,dinoRun2Texture,NULL,&dinoRect);
                break;
        }
    }
    switch (whichCactusOrBird)
    {
    case 1:
        SDL_QueryTexture(cactus1Texture, NULL, NULL,&cactusRect.w, &cactusRect.h);
        cactusRect.y = HEIGHT -(trackRect1.h/2 + cactusRect.h);
        SDL_RenderCopy(renderer,cactus1Texture,NULL,&cactusRect);
        break;
    case 2:
        SDL_QueryTexture(cactus2Texture, NULL, NULL,&cactusRect.w, &cactusRect.h);
        cactusRect.y = HEIGHT -(trackRect1.h/2 + cactusRect.h);
        SDL_RenderCopy(renderer,cactus2Texture,NULL,&cactusRect);
        break;
    case 3:
        SDL_QueryTexture(cactus3Texture, NULL, NULL,&cactusRect.w, &cactusRect.h);
        cactusRect.y = HEIGHT -(trackRect1.h/2 + cactusRect.h);
        SDL_RenderCopy(renderer,cactus3Texture,NULL,&cactusRect);
        break;
    case 4:
        SDL_QueryTexture(bigcactus1Texture, NULL, NULL,&cactusRect.w, &cactusRect.h);
        cactusRect.y = HEIGHT -(trackRect1.h/2 + cactusRect.h);
        SDL_RenderCopy(renderer,bigcactus1Texture,NULL,&cactusRect);
        break;
    case 5:
        SDL_QueryTexture(bigcactus2Texture, NULL, NULL,&cactusRect.w, &cactusRect.h);
        cactusRect.y = HEIGHT -(trackRect1.h/2 + cactusRect.h);
        SDL_RenderCopy(renderer,bigcactus2Texture,NULL,&cactusRect);
        break;
    case 6:
        SDL_QueryTexture(bigcactus3Texture, NULL, NULL,&cactusRect.w, &cactusRect.h);
        cactusRect.y = HEIGHT -(trackRect1.h/2 + cactusRect.h);
        SDL_RenderCopy(renderer,bigcactus3Texture,NULL,&cactusRect);
        break;
    default:
        if(birdAnimation == 0){
            SDL_QueryTexture(bird1Texture, NULL, NULL,&cactusRect.w, &cactusRect.h);
            cactusRect.y = HEIGHT -(trackRect1.h + cactusRect.h);
            SDL_RenderCopy(renderer,bird1Texture,NULL,&cactusRect);
        }
        else{
            SDL_QueryTexture(bird2Texture, NULL, NULL,&cactusRect.w, &cactusRect.h);
            cactusRect.y = HEIGHT -(trackRect1.h + cactusRect.h + 20);
            SDL_RenderCopy(renderer,bird2Texture,NULL,&cactusRect);
        }
        break;
    }

    std::string a = std::to_string(score);
    scoreSurface = TTF_RenderText_Blended(scoreFont, a.c_str(), {117,117,117,SDL_ALPHA_OPAQUE});
    scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);
    SDL_QueryTexture(scoreTexture, NULL, NULL, &iW, &iH);
    scoreRect = {850 - iW/2, 10, scoreSurface->w, scoreSurface->h};
    SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);

    a = std::to_string(bestScore);
    scoreSurface = TTF_RenderText_Blended(scoreFont, a.c_str(), {117,117,117,SDL_ALPHA_OPAQUE});
    scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);
    SDL_QueryTexture(scoreTexture, NULL, NULL, &iW, &iH);
    scoreRect = {780 - iW/2, 10, scoreSurface->w, scoreSurface->h};
    SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);

    scoreSurface = TTF_RenderText_Blended(scoreFont, highScore.c_str(), {117,117,117,SDL_ALPHA_OPAQUE});
    scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);
    SDL_QueryTexture(scoreTexture, NULL, NULL, &iW, &iH);
    scoreRect = {710 - iW/2, 10, scoreSurface->w,scoreSurface->h};
    SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);

    SDL_RenderPresent(renderer);

}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_KEYDOWN:
                switch(event.key.keysym.sym){
                    case SDLK_SPACE:
                        if(!jump)
                            vitesse = impulsion;
                        jump = true;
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
            render();
            trackRect1.x += gameSpeed; 
            trackRect2.x += gameSpeed; 
            cloudRect1.x += cloudSpeed;
            cloudRect2.x += cloudSpeed;
            cactusRect.x += gameSpeed;
            if(jump){
                vitesse += gravite;
                dinoRect.y += vitesse;
            }
            score += 1;
            afterGraphicTimer = actuelTimer;
        }
        handleEvents();  
        if(trackRect1.x <= -1*trackRect1.w){
            trackRect1.x = 2404;
        }
        if(trackRect2.x <= -1*trackRect2.w){
            trackRect2.x = 2404;
        }
        if(cloudRect1.x == -cloudRect1.w){
            cloudRect1.x = WIDTH;
            cloudRect1.y = generateNumber(0,150);
        }
        if(cloudRect2.x == -cloudRect2.w){
            cloudRect2.x = WIDTH;
            cloudRect2.y = generateNumber(0,150);
        }
        if(cactusRect.x <= -cactusRect.w){
            whichCactusOrBird = generateNumber(1,7);
            cactusRect.x = WIDTH;
        }
        if(dinoRect.y >= 192 && vitesse > 0){
            jump = false;
            vitesse = 0;
        }
        if(actuelTimer - dinoAnimationTimer >= animationFps){
            dinoAnimation++;
            if(dinoAnimation == 2)
                dinoAnimation = 0;
            dinoAnimationTimer = actuelTimer;
        }
        if(actuelTimer - birdAnimationTimer >= birdAnimationFps){
            birdAnimation++;
            if(birdAnimation == 2)
                birdAnimation = 0;
            birdAnimationTimer = actuelTimer;
        }
        if(SDL_HasIntersection(&dinoRect,&cactusRect)){
            running = false;
        }
    }
    SDL_RenderCopy(renderer,gameOverTexture, NULL,&gameOverRect);
    SDL_RenderPresent(renderer);
    SDL_Delay(500);
    stockBestScore();
}

int Game::generateNumber(int min, int max){
    std::uniform_int_distribution<int> distrib(min, max);
    return distrib(gen);
}


void Game:: clean(){
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_FreeSurface(icon);
    SDL_DestroyTexture(trackTexture);
    SDL_DestroyTexture(cloudTexture);
    SDL_DestroyTexture(dinoRun1Texture);
    SDL_DestroyTexture(dinoRun2Texture);
    SDL_DestroyTexture(dinoJumpTexture);
    SDL_DestroyTexture(cactus1Texture);
    SDL_DestroyTexture(cactus2Texture);
    SDL_DestroyTexture(cactus3Texture);
    SDL_DestroyTexture(bigcactus1Texture);
    SDL_DestroyTexture(bigcactus2Texture);
    SDL_DestroyTexture(bigcactus3Texture);
    SDL_DestroyTexture(bird1Texture);
    SDL_DestroyTexture(bird2Texture);
    SDL_DestroyTexture(gameOverTexture);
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
            std::cout<<"Impossible d'ouvrir le fichier\n";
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
        std::cout<<"Impossible d'ouvrir le fichier\n";
    }
    return actuelBestScore;
}

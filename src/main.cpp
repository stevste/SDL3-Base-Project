/**
 * @file main.cpp
 * @author stevste (you@domain.com)
 * @brief main cpp file
 * @version 0.1
 * @date 2024-07-15
 * 
 * @copyright Copyright (c) 2024
 * 
 */

#include "main.h"
#define FRAME_RATE 16

SDL_Window *mainWindow = NULL;
SDL_Renderer *renderer = NULL;

int main(int argc, char* args[])
{
    if (!initSDL())
    {
        return 0;
    }

    SpriteSheet* test = new SpriteSheet(renderer, "content/player.png", 16);
    test->AddAnim("STAND", Animation{Scale{2, 3}, 0, 8, 0, 0.25});
    AnimManager testAnim;
    testAnim.AddAnim("STAND", test);
    testAnim.PlayAnim("STAND", true);

    bool QUIT = false;
    SDL_FRect rectDest = {100, 100, 320, 480};

    while (!QUIT)
    {
        int startFrame = SDL_GetTicks();
        SDL_Event event;

        if (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_EVENT_QUIT:
                QUIT = true;
                break;
            
            default:
                break;
            }
        }

        SDL_RenderClear(renderer);
        test->draw(renderer, &rectDest, testAnim.GetCurrentFrameTileID(), {2, 3});
        SDL_RenderPresent(renderer);

        int diff = SDL_GetTicks() - startFrame;

        if(diff < FRAME_RATE)
        {
            SDL_Delay(FRAME_RATE - diff);
        }
    }

    delete test;

    close();

    return 0;
}

/**
 * @brief init lib SDL3 and extention
 * 
 * @return true if everything load correctly
 * @return false if an error was occured qnd print the error
 */
bool initSDL()
{
    if(!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return false;
    }

    if (!SDL_CreateWindowAndRenderer("Test SDL3", SCREEN_WIDTH, SCREEN_HEIGHT, 0, &mainWindow, &renderer))
    {
        SDL_Log("Window could not be create! SDL_Error: %s\n", SDL_GetError());
        return false;
    }
    
    return true;
}

/**
 * @brief close all instance and SDL
 * 
 */
void close()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(mainWindow);

    SDL_Quit();
}
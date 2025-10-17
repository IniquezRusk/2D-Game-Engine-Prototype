// g++ main.cpp mechanics.cpp -Ix86_64-w64-mingw32/include -Lx86_64-w64-mingw32/lib -lmingw32 -lSDL2main -lSDL2 -o main.exe

#define SDL_MAIN_HANDLED
#include <iostream>
#include <SDL2/SDL.h>
#include "mechanics.h"

int main() {
    SDL_Window* window = nullptr;
    SDL_Surface* screenSurface = nullptr;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not be initialized! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow("Level 1", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 800, 600, SDL_WINDOW_SHOWN);
    if (window == nullptr) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    screenSurface = SDL_GetWindowSurface(window);

    // Ground and platforms
    SDL_Rect myGround = { 0, 580, 800, 30 };
    SDL_Rect p1 = { 100, 480, 100, 10 };
    SDL_Rect p2 = { 250, 430, 100, 10 };
    SDL_Rect p3 = { 400, 380, 100, 10 };
    SDL_Rect p4 = { 200, 300, 100, 10 };
    SDL_Rect wall = { 530, 320, 20, 80 };
    SDL_Rect ceiling = { 570, 360, 150, 10 };
    SDL_Rect finalPlatform = { 730, 360, 60, 10 };

    Player player = {20, groundY, 32, 32, 5, false, 0.0f, 0.35f, true, false, false, true};
    SDL_Rect mySquare = {player.x, player.y, player.width, player.height};

    bool quit = false;
    SDL_Event e;
    Uint32 jumpStartTime = SDL_GetTicks();

    while (!quit) {
        if (!log_events(e, player, jumpStartTime)) quit = true;
        player.wasOnGroundLastFrame = player.isOnGround;

        if (player.wantsToJump && player.isOnGround) {
            player.velocityY = -8.0f;
            player.isJumping = true;
            player.isOnGround = false;
            player.wantsToJump = false;
        }

        // Apply gravity/movement
        update_player_physics(player);

        mySquare.x = player.x;
        mySquare.y = player.y;

        player.isOnGround = false;

        // Checking for wall collisions
        runWallCollision(player, wall);

        // Check platform collisions
        bool landedOnPlatform = false;
        landedOnPlatform |= runCollision(player, p1);
        landedOnPlatform |= runCollision(player, p2);
        landedOnPlatform |= runCollision(player, p3);
        landedOnPlatform |= runCollision(player, p4);
        landedOnPlatform |= runCollision(player, wall);
        landedOnPlatform |= runCollision(player, ceiling);
        landedOnPlatform |= runCollision(player, finalPlatform);

        // Not on platform, allow falling again
        if (!landedOnPlatform && player.y + player.height < myGround.y) {
            player.y += player.velocityY;
            player.isOnGround = false;
        }

        // Ground fallback
        if (player.y + player.height >= myGround.y) {
            player.y = myGround.y - player.height;
            player.velocityY = 0;
            player.isJumping = false;
            player.isOnGround = true;
        }

        update_player_square(player, mySquare);

        // Draw everything
SDL_FillRect(screenSurface, NULL, SDL_MapRGB(screenSurface->format, 135, 206, 235));
SDL_FillRect(screenSurface, &myGround, SDL_MapRGB(screenSurface->format, 0, 255, 0));
SDL_FillRect(screenSurface, &p1, SDL_MapRGB(screenSurface->format, 128, 128, 128));
SDL_FillRect(screenSurface, &p2, SDL_MapRGB(screenSurface->format, 128, 128, 128));
SDL_FillRect(screenSurface, &p3, SDL_MapRGB(screenSurface->format, 128, 128, 128));
SDL_FillRect(screenSurface, &p4, SDL_MapRGB(screenSurface->format, 128, 128, 128));
SDL_FillRect(screenSurface, &wall, SDL_MapRGB(screenSurface->format, 255, 255, 255));
SDL_FillRect(screenSurface, &ceiling, SDL_MapRGB(screenSurface->format, 128, 128, 128));
SDL_FillRect(screenSurface, &finalPlatform, SDL_MapRGB(screenSurface->format, 128, 128, 128));

SDL_FillRect(screenSurface, &mySquare, SDL_MapRGB(screenSurface->format, 255, 255, 255));

SDL_UpdateWindowSurface(window);


        SDL_UpdateWindowSurface(window);
        SDL_Delay(16);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
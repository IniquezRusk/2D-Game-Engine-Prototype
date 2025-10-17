#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include "mechanics.h"
#include "player.h"

// Constants
SDL_Texture* playerSheet = nullptr;
const int SPRITE_SHEET_WIDTH = 1536;
const int SPRITE_SHEET_HEIGHT = 1024;

const int NUM_IDLE_FRAMES = 4;
const int FRAME_WIDTH = 354;
const int FRAME_HEIGHT = 475;

Uint32 frameTime = 0;
int currentIdleFrame = 0;

bool loadPlayerTexture(SDL_Renderer* renderer, const char* path) {
    playerSheet = IMG_LoadTexture(renderer, path);
    if (!playerSheet) {
        std::cout << "Failed to load player sheet: " << IMG_GetError() << std::endl;
        return false;
    }
    SDL_SetTextureBlendMode(playerSheet, SDL_BLENDMODE_BLEND);
    return true;
}

void renderPlayer(SDL_Renderer* renderer, Player& player) {
    if (SDL_GetTicks() - frameTime > 400) {
        currentIdleFrame = (currentIdleFrame + 1) % NUM_IDLE_FRAMES;
        frameTime = SDL_GetTicks();
    }

    int frameCol = currentIdleFrame % 4;
    int frameRow = 0;

    SDL_Rect srcRect = {
        frameCol * FRAME_WIDTH,
        frameRow * FRAME_HEIGHT,
        FRAME_WIDTH,
        FRAME_HEIGHT
    };

    SDL_Rect destRect = {
        player.x,
        player.y - player.height + 8,
        player.width,
        player.height
    };

    SDL_RenderCopy(renderer, playerSheet, &srcRect, &destRect);
}

void unloadPlayerTexture() {
    if (playerSheet) {
        SDL_DestroyTexture(playerSheet);
        playerSheet = nullptr;
    }
}

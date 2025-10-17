#include "background.h"
#include <SDL2/SDL_image.h>
#include <iostream>

SDL_Texture* backgroundTexture = nullptr;
const int BG_WIDTH = 1152;
const int BG_HEIGHT = 768;

bool loadBackground(SDL_Renderer* renderer) {  // ✅ must match the header
    SDL_Surface* surface = IMG_Load("assets/game.png");
    if (!surface) {
        std::cerr << "Failed to load background image: " << IMG_GetError() << std::endl;
        return false;
    }

    backgroundTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if (!backgroundTexture) {
        std::cerr << "Failed to create background texture: " << SDL_GetError() << std::endl;
        return false;
    }

    return true;
}

void renderBackground(SDL_Renderer* renderer, int cameraX) {
    int scrollX = static_cast<int>(cameraX * 0.25);
    if (scrollX + 800 > BG_WIDTH) scrollX = BG_WIDTH - 800;

    SDL_Rect src = { scrollX, 0, 800, 600 };
    SDL_Rect dest = { 0, 0, 800, 600 };
    SDL_RenderCopy(renderer, backgroundTexture, &src, &dest);
}

void freeBackground() {
    SDL_DestroyTexture(backgroundTexture);
}

#ifndef BACKGROUND_H
#define BACKGROUND_H

#include <SDL2/SDL.h>

bool loadBackground(SDL_Renderer* renderer);
void renderBackground(SDL_Renderer* renderer, int cameraX);
void freeBackground();

#endif
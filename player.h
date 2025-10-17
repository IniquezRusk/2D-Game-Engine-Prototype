#ifndef PLAYER_H
#define PLAYER_H

#include <SDL2/SDL.h>

extern int currentIdleFrame;
extern const int NUM_IDLE_FRAMES;

// Basic player info (position, size, physics)
struct Player {
    int x, y, width, height, speed;
    bool isJumping;
    float velocityY; 
    float gravity;
    bool isOnGround;
    bool moveLeft;
    bool moveRight;
    bool wasOnGroundLastFrame;
    bool wantsToJump;
    bool isRunning;
    bool facingRight;
    bool facingLeft;
};

// These match your current player.cpp
bool loadPlayerTexture(SDL_Renderer* renderer, const char* path);
void renderPlayer(SDL_Renderer* renderer, Player& player);
void unloadPlayerTexture();

#endif

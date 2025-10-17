#pragma once
#include <SDL2/SDL.h>
#include "player.h"

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int groundY = 548;
const int jumpHeight = 50;
const float gravity = 0.5f;

void update_player_physics(Player& player);
void update_player_square(Player& player, SDL_Rect& mySquare);
int log_events(SDL_Event& event, Player& player, Uint32& jumpStartTime);
bool runCollision(Player& player, const SDL_Rect& platform);
bool runWallCollision(Player& player, const SDL_Rect& wall);
bool checkCollision(SDL_Rect a, SDL_Rect b);
void fallBackToGround(Player& player);

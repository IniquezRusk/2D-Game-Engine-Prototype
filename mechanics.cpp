/* LOGS ALL OF THE GAME MECHANICS (PHYSICS, MOVEMENT, KEY LOGGING) 
INTO THIS FOLDER, ALL FUNCTIONS WILL BE LOCATED
MAKE SURE TO INCLUDE THIS IN EACH MAP FILE */

#include <SDL2/SDL.h>
#include <stdio.h>
#include <time.h>
#include <iostream>

// Initializes the resolution borders for the program
// Resolution is going to be 800x600
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int groundY = 548;
const int jumpHeight = 50;
const float gravity = 0.5f;

// Struct that initializes the player (in this case a square)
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
};

// Game logic that factory in gravity with screen resolution for movement mechanics
void update_player_physics(Player& player) {
        if (!player.isOnGround) {
            player.y += static_cast<int>(player.velocityY);
            player.velocityY += player.gravity;
        }

        if (player.moveLeft && player.x > 0) // If the player is moving and move left is true
            player.x -= player.speed;

        if (player.moveRight && player.x + player.width < SCREEN_WIDTH)
            player.x += player.speed;       
    }

// Redraws the player square every single frame it moves
void update_player_square(Player& player, SDL_Rect& mySquare) {
        mySquare.x = player.x;
        mySquare.y = player.y;
}

// Game logic that factory in gravity with screen resolution for movement mechanics
int log_events(SDL_Event& event, Player& player, Uint32& jumpStartTime) {
    while (SDL_PollEvent(&event)) {
        std::cout << "Event type: " << event.type << std::endl;
        switch (event.type) {
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE)
                    return 0;

                if (event.key.keysym.sym == SDLK_LEFT)
                    player.moveLeft = true;

                if (event.key.keysym.sym == SDLK_RIGHT)
                    player.moveRight = true;

                if (event.key.keysym.sym == SDLK_UP || event.key.keysym.sym == SDLK_SPACE) {
                    player.wantsToJump = true;
                }
                break;

            case SDL_KEYUP:
                if (event.key.keysym.sym == SDLK_LEFT)
                    player.moveLeft = false;
                if (event.key.keysym.sym == SDLK_RIGHT)
                    player.moveRight = false;
                break;

            case SDL_QUIT:
                std::cout << "SDL_Quit event triggered." << std::endl; 
                return 0;
        }
    }
    return 1;
}


// Whenever the square is on a platform, it stays there
bool runCollision(Player& player, const SDL_Rect& platform) {
    // Only allow platform landing if falling
    if (player.velocityY > 0.0f) {
        int playerBottom = player.y + player.height;
        int platformTop = platform.y;

        bool closeEnoughToLand = (playerBottom >= platformTop - 5) && (playerBottom <= platformTop + 10);
        bool horizontallyAligned =
            player.x + player.width > platform.x &&
            player.x < platform.x + platform.w;

        if (closeEnoughToLand && horizontallyAligned) {
            player.y = platform.y - player.height;
            player.velocityY = 0;
            player.isJumping = false;
            player.isOnGround = true;
            return true;
        }
    }

    return false;
}

bool runWallCollision(Player& player, const SDL_Rect& wall) {
    // Player edges
    int playerLeft = player.x;
    int playerRight = player.x + player.width;
    int playerTop = player.y;
    int playerBottom = player.y + player.height;

    // Wall edges
    int wallLeft = wall.x;
    int wallRight = wall.x + wall.w;
    int wallTop = wall.y;
    int wallBottom = wall.y + wall.h;

    // Checking for vertical overlap
    bool verticallyAligned = playerBottom > wallTop && playerTop < wallBottom;

    // Checking the right collision
    if (playerRight > wallLeft && playerLeft < wallLeft && verticallyAligned) {
        player.x = wallLeft - player.width;
        return true;
    }

    // Checking the left collision
    if (playerLeft < wallRight && playerRight > wallRight && verticallyAligned) {
        player.x = wallRight;
        return true;
    }

    return false;

}


// Checks collissions with other shapes drawn on the screen
bool checkCollision(SDL_Rect a, SDL_Rect b) {
    // Checks the sides of A
    int leftA = a.x;
    int rightA = a.x + a.w;
    int topA = a.y;
    int bottomA = a.y + a.h;

    // Checks the sides of B
    int leftB = b.x;
    int rightB = b.x + b.w;
    int topB = b.y;
    int bottomB = b.y + b.h;

    if (bottomA <= topB) return false;
    if (topA >= bottomB) return false;
    if (rightA <= leftB) return false;
    if (leftA >= rightB) return false;

    // If none of the sides from A are outside B
    return true;
}; 


// Works gravity to make the player fall back to the ground if not on a platform
void fallBackToGround(Player& player) {
    player.y = groundY;
    player.isOnGround = true;
    player.isJumping = false;
    player.velocityY = 0;
}
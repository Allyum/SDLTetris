#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <windows.h>


/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480

//lines are to be taken as a 4x4 square
const int tetrominoes[7][16] = {
    {0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0},  // T
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0},  // J
    {0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0},  // Z
    {0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0},  // O
    {0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0},  // S
    {0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0},  // L
    {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0}   // I
};

//piece definition
int T_Height = 4;
int T_Width = 4;

//board definition
const int boardHeight = 20;
const int boardWidth = 10;
int board[20][10];

int score = 0;
bool gameOver = false;
int currTetrominoId;
int currRotation = 0;
int currX = boardWidth / 2;
int currY = 0;

int rotate(int x, int y, int rotation) {
    switch (rotation % 4) {
    case 0:
        return x + y * 4;
    case 1:
        return 12 + y - (x * 4);
    case 2:
        return 15 - (y * 4) - x;
    case 3:
        return 3 - y + (x * 4);
    default:
        return 0;
    }
}

bool validPos(int tetromino, int rotation, int posX, int posY) {
    for (int x = 0; x < T_Height; x++) {
        for (int y = 0; y < T_Width; y++) {
            int index = rotate(x, y, rotation);
            if (1 != tetrominoes[tetromino][index]) {
                continue;
            }

            int boardX = x + posX;
            int boardY = y + posY;
            if (0 > boardX || boardWidth <= boardX || boardHeight <= boardY) {
                return false;
            }

            int boardXY = board[boardY][boardX];
            if (0 <= boardY && 1 == boardXY) {
                return false;
            }
        }
    }
    return true;
}

void newTetromino() {
    currTetrominoId = rand() % 7;
    currRotation = 0;
    currX = (boardWidth / 2) - (T_Width / 2);
    currY = 0;
    gameOver = !validPos(currTetrominoId, currRotation, currX, currY);
}

void checkLines() {
    int clearedLines = 0;

    for (int y = boardHeight - 1; y >= 0; y--) {
        bool lineFull = true;
        for (int x = 0; x < boardWidth; x++) {
            if (0 == board[y][x]) {
                lineFull = false;
                break;
            }
        }

        if (!lineFull) {
            continue;
        }

        clearedLines++;
        for (int yy = y; yy > 0; yy--) {
            for (int xx = 0; xx < boardWidth; xx++) {
                board[yy][xx] = board[yy - 1][xx];
            }
        }

        for (int xx = 0; xx < boardWidth; xx++) {
            board[0][xx] = 0;
        }
        y++;
    }

    if (0 < clearedLines) {
        score += 100 * clearedLines;
    }
}

bool moveDown() {
    if (validPos(currTetrominoId, currRotation, currX, currY + 1)) {
        currY++;
        return true;
    }
    return false;
}

void addToBoard() {
    for (int y = 0; y < T_Height; y++) {
        for (int x = 0; x < T_Width; x++) {
            int index = rotate(x, y, currRotation);
            if (1 != tetrominoes[currTetrominoId][index]) {
                continue;
            }

            int boardX = currX + x;
            int boardY = currY + y;
            bool xInRange = (0 <= boardX) && (boardX < boardWidth);
            bool yInRange = (0 <= boardY) && (boardY < boardHeight);
            if (xInRange && yInRange) {
                board[boardY][boardX] = 1;
            }
        }
    }
}

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("Example Renderer Rectangles", "1.0", "com.example.renderer-rectangles");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("Tetris", WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    memset(board, 0, sizeof(board[0][0]) * boardHeight * boardWidth);
    newTetromino();

    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    if (event->type == SDL_EVENT_KEY_DOWN) {
        if (event->key.scancode == SDL_SCANCODE_E) {
            int nextRotation = (currRotation + 1) % 4;
            if (validPos(currTetrominoId, nextRotation, currX, currY)) {
                currRotation = nextRotation;
            }
        }
        else if (event->key.scancode == SDL_SCANCODE_Q) {
            int nextRotation = (currRotation + 1) % 4;
            if (validPos(currTetrominoId, nextRotation, currX, currY)) {
                currRotation = nextRotation;
            }
        }
        else if (event->key.scancode == SDL_SCANCODE_E) {
            int nextRotation = (currRotation - 1) % 4;
            if (validPos(currTetrominoId, nextRotation, currX, currY)) {
                currRotation = nextRotation;
            }
        }
        else if (event->key.scancode == SDL_SCANCODE_A) {
            if (validPos(currTetrominoId, currRotation, currX - 1, currY)) {
                currX--;
            }
        }
        else if (event->key.scancode == SDL_SCANCODE_D) {
            if (validPos(currTetrominoId, currRotation, currX + 1, currY)) {
                currX++;
            }
        }
        else if (event->key.scancode == SDL_SCANCODE_S) {
            if (validPos(currTetrominoId, currRotation, currX, currY + 1)) {
                currY++;
            }
        }
    }
    return SDL_APP_CONTINUE;
}

void updateVisuals(){
    SDL_FRect rects[16];

    //black bg
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);  /* black, full alpha */
    SDL_RenderClear(renderer);  /* start with a blank canvas. */

    if (gameOver){
        printf("Game Over, score: ");
        printf("%d", score);
        return;
    }
    //white board
    rects[0].x = 200;
    rects[0].y = 50;
    rects[0].w = 200;
    rects[0].h = 400;

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);  /* white, full alpha */
    SDL_RenderRect(renderer, &rects[0]);

    //piceces already on board
    for (int x = 0; x < boardWidth; x++){
        for (int y = 0; y < boardHeight; y++){
            if (board[y][x] == 1){
                rects[0].x = 200 + 20*x;
                rects[0].y = 50 + 20*y;
                rects[0].w = rects[0].h = 20;
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);  /* red, full alpha */
                SDL_RenderFillRect(renderer, &rects[0]);
            }
        }
    }

    //current piece
    for (int x = 0; x < T_Width; x++) {
        for (int y = 0; y < T_Height; y++) {
            int index = rotate(x, y, currRotation);
            if (1 != tetrominoes[currTetrominoId][index]) {
                continue;
            }
            rects[0].x = 200 + 20 * (currX + x);
            rects[0].y = 50 + 20 * (currY + y);
            rects[0].w = rects[0].h = 20;
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, SDL_ALPHA_OPAQUE);  /* green, full alpha */
            SDL_RenderFillRect(renderer, &rects[0]);
        }
    }
}

int time = 1000;
SDL_AppResult SDL_AppIterate(void *appstate)
{
    int frames = 0;
    SDL_FRect rects[16];
    const Uint64 now = SDL_GetTicks();
    int i;
    if (!gameOver) {
        if (!moveDown()) 
        {   
            addToBoard();
            checkLines();
            newTetromino();
        }
        updateVisuals();
        SDL_RenderPresent(renderer);
        //increase game speed
        time -= 0.1;
        Sleep(time);
    }   
    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{

}
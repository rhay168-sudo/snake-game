#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>

#define MIN_SIZE 5
#define MAX_SIZE 30
#define WIN_W 800
#define WIN_H 700

typedef enum { EMPTY, SNAKE, FOOD, OBSTACLE, BOOST_FOOD } Cell;
typedef struct { int x, y; } Point;

typedef struct {
    int width, height;  //map width and height
    Cell *map;  //allocated with malloc
} Game;

//read or write one cell using the formula index = y * width + x
Cell getCell(const Game* g, int x, int y) {
    return g->map[y * g->width + x]; 
}
void setCell(Game *g, int x, int y, Cell c) {
    g->map[y * g->width + x] = c;
}

// Ask the computer for memory  for the whole grid, then clear it
void CreateMap(Game *g){
    g->map = malloc(g->width * g->height * sizeof(Cell));
    for ( int i = 0; i < g->width * g->height; i++ ) g->map[i] = EMPTY;
}

//Give memory back
void destroyMap(Game *g){
    free(g->map);
    g->map = NULL;
}

//Draw every cell as a coloured square
void drawMap(const Game *g){
    int cell = (WIN_W - 40) / g->width;
    //square size that fits the width

    int cellH = (WIN_H - 40) / g->height;
    //square size the fits the height

    if (cellH < cell) cell = cellH; //finds the largest square to fit
    //use the smaller one
    
    int offx = (WIN_W - cell * g->width) / 2;
    int offy = (WIN_H - cell * g->height) / 2;
    //center the grid

    for ( int y = 0; y < g->height; y++){
        for ( int x = 0; x < g->width; x++) {
            Color c = DARKGRAY;
            switch (getCell(g, x, y)) {
                case SNAKE:     c = GREEN; break;
                case FOOD:      c = RED; break;
                case BOOST_FOOD:c = GOLD; break;
                case OBSTACLE:  c = BROWN; break;
                default: break;
            }
            DrawRectangle(offx + x * cell, offy + y * cell, cell - 1, cell - 1, c);
        }
    }
}
    //draw the cells and the colors

int main(void){
    InitWindow(WIN_W, WIN_H, "Snake");
    SetTargetFPS(60);

    Game game =  { 10, 10, NULL}; //default size ( no map yet )
    int playing = 0;

    while (!WindowShouldClose()) {
        if(!playing){
            if (IsKeyPressed(KEY_RIGHT) && game.width < MAX_SIZE)
                game.width++;
            if (IsKeyPressed(KEY_LEFT) && game.width > MIN_SIZE)
                game.width--;
            if (IsKeyPressed(KEY_UP) && game.height < MAX_SIZE)
                game.height++;
            if (IsKeyPressed(KEY_DOWN) && game.height > MIN_SIZE)
                game.height--;
            if (IsKeyPressed(KEY_ENTER)) { CreateMap(&game); playing = 1; }
        }

        BeginDrawing();
        ClearBackground(BLACK);
        if(!playing){
            DrawText("Choose the map size", 240, 200 , 36, WHITE);
            DrawText(TextFormat("Width: %d  Height: %d", game.width, game.height), 240, 280, 30, GREEN);
            DrawText("Left/Right = width, Up/Down = height, Enter = Start", 140, 360, 22, GRAY);
        }
        else{
            drawMap(&game);
        }
        EndDrawing();
    }

if (game.map != NULL) destroyMap(&game);
CloseWindow();
return 0;
}

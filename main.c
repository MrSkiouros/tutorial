#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define BOARDSIZE 8
#define TILE_SIZE 42
#define TILE_TYPES 5
Texture2D background ;

const char  tile_chars[]={'#','@','$','%','&'} ;
char Board[BOARDSIZE][BOARDSIZE];
bool matched[BOARDSIZE][BOARDSIZE] ;
Vector2 grid_origin ;
int score=200;
Vector2 selected_tile = {-1,-1};


char tile_randomizer(){
    return tile_chars[rand() % TILE_TYPES]; // return a random tile char from the array
}


bool find_matches(){
    bool found;
    found=false ;
    for(int y=0;y<BOARDSIZE;y++){
        for (int x=0;x<BOARDSIZE;x++){
            matched[y][x]=false;
        }
    }
    for(int y=0;y<BOARDSIZE;y++){
        for(int x=0;x<BOARDSIZE-2;x++){
            char t=Board[y][x];
            if( t== Board[y][x+1]&& t==Board[y][x+2]){
                matched[y][x]=matched[y][x+1]=matched[y][x+2]=true;
                //update score
                score+=10;
                found=true;
            }

        }
    }
    for(int x=0;x<BOARDSIZE;x++){
        for(int y=0;y<BOARDSIZE-2;y++){
            char t= Board[y][x];
            if(t==Board[y+1][x] &&t==Board[y+2][x]  ){
                matched[y][x]=matched[y+1][x]=matched[y+2][x]=true;
                score+=10;
                found=true;

            }
        }
    }
    return found;
}


void init_board(){
    int x,y ;
    for(y=0;y<BOARDSIZE;y++){
        for(x=0;x<BOARDSIZE;x++){
            Board[y][x]= tile_randomizer();
        }
    }
    int grid_width;
    grid_width= BOARDSIZE*TILE_SIZE;
    int grid_height= BOARDSIZE*TILE_SIZE ;
    grid_origin=(Vector2){
        (GetScreenWidth()-grid_height)/2,
        (GetScreenHeight()-grid_width)/2 
    };
}

int main(void){
    const int screen_width=800;
    const int screen_height=450;
    int x,y;
    InitWindow(screen_width,screen_height,"tutorial game");
    SetTargetFPS(60);
    srand(time(NULL));
    background=LoadTexture("background.png");
    Vector2 Mouse= {0,0};
    init_board();
    while(!WindowShouldClose()){ // game logic
        Mouse=GetMousePosition();
        if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
            int x=(Mouse.x -grid_origin.x)/TILE_SIZE ;
            int y=(Mouse.y -grid_origin.y)/TILE_SIZE ;
            if ( x>=0 && x< BOARDSIZE && y>=0   && y<BOARDSIZE){{
                selected_tile = (Vector2) {x,y} ;
            }
                
            }
        }
        find_matches();
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(
            background,
            (Rectangle){
                0,0,background.width,background.height

            },
            (Rectangle){
                0,0,GetScreenWidth(),GetScreenHeight()
            },
            (Vector2){0,0},
            0.0f,
            WHITE
        );

        for(y=0;y<BOARDSIZE;y++){
            for(x=0;x<BOARDSIZE;x++){
                Rectangle rect= {
                   grid_origin.x + x *TILE_SIZE,
                   grid_origin.y + y * TILE_SIZE,
                    TILE_SIZE,
                    TILE_SIZE
                };
                DrawRectangleLinesEx(rect,1,DARKGRAY);
                DrawTextEx(
                    GetFontDefault(),
                    TextFormat("%c",Board[y][x]),
                    (Vector2){
                        rect.x+12,rect.y+8
                    },
                    20,1,
                    matched[y][x] ? GREEN: WHITE
                );

            }
        }
        //draw selected tile
        if(selected_tile.x>=0){
            DrawRectangleLinesEx((Rectangle){
                grid_origin.x + (selected_tile.x *TILE_SIZE),
                grid_origin.y + (selected_tile.y *TILE_SIZE),
                TILE_SIZE,TILE_SIZE

            },2,YELLOW);
        }


        DrawText(TextFormat("Score : %d",score),20,20,24,YELLOW);
        EndDrawing();


    }
        UnloadTexture(background);
    CloseWindow();
    return 0;
}


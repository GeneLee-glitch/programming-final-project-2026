# include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

enum{grid_space, grid_snake, grid_apple, grid_obstacle} ;//defind every possible value for a grid(網格)(0 1 2 3)

struct map{//to store the width, height, and every cell in the map
    int width;
    int height;
    int *cell;//for every grid value of the map
};

struct point{//the coordinate of every section of the snake
    int x;
    int y;
};
struct snake{
    int len;
    struct point *body;//head section of the snake is body[0]..
    int dx;//x change for the snake in each step
    int dy;
};

struct map* create_map(int width, int height){//initialization of the map with w, h
    struct map *new_map = malloc(sizeof(struct map)); 
    
    if (new_map == NULL) {
        return NULL;
    }

    new_map->width = width;
    new_map->height = height; 

    //set all memory we need for all grid
    new_map->cell = malloc(sizeof(int) * new_map->width * new_map->height);
  
    if (new_map->cell == NULL) {
        free(new_map);            // free new_map first
        return NULL;
    }  

    //set all value of memory to space
    for(int i = 0; i <(new_map->width * new_map->height); i++){
        new_map->cell[i] = grid_space;
    }

    return new_map;
}

struct snake* create_snake(struct map* m){//create snake in the middle of the map, with len = 3, facing left
    struct snake* new_snake = malloc(sizeof(struct snake));
    if (new_snake == NULL) {
        return NULL;
    }
    new_snake->body = malloc(sizeof(struct point) * m->width * m->height);//the maximum size of the snake is the size of the map
      
    if (new_snake->body == NULL) {
        free(new_snake);
        return NULL;
    }
    new_snake->len = 3;

    for(int i = 0; i < 3; i++){//put snake in the middle
        new_snake->body[i].x = (int)(m->width/2) + i;
        new_snake->body[i].y = (int)(m->height/2);
        m->cell[m->width * new_snake->body[0].y + new_snake->body[0].x + i] = grid_snake;       
    }
    return new_snake;
    /*
    eg 
    xxxxx
    xxxxx
    xxhmt
    xxxxx
    xxxxx
    */
}

void move_snake(struct snake* s, struct map* m){//move the snake, and synchronize it with the map
    struct snake* cps = s;
    s->body[0].x += s->dx;
    s->body[0].y += s->dy;
    for(int i = 1; i < s->len; i++){
        s->body[i].x = cps->body[i-1].x;
        s->body[i].y = cps->body[i-1].y;
    }

    
    
/*
    for(int i = 0; i < s->len; i++){
        s->body[i].x += s->dx;
        s->body[i].y += s->dy;
    }
*/    
    
}



void free_map(struct map* map1){
    free(map1->cell);
    free(map1);
}

void free_snake(struct snake* snake1){
    free(snake1->body);
    free(snake1);
}

void draw_map(struct map* m, int cell_size){//like printf, but print a pixel map
    for(int y = 0; y < m->height; y++){
        for(int x = 0; x < m->width; x++){
            Color col = LIGHTGRAY;
            /*
            grid_space(0) = LIGHTFRAY 
            grid_snake(1) = DARKGREEN
            grid_apple(2) = MAROON
            grid_obstacle(3) = BROWN
            */
        if(m->cell[x + y*m->width] == grid_space){
            col = LIGHTGRAY;
        }else if(m->cell[x + y*m->width] == grid_snake){
            col = DARKGREEN;
        }else if(m->cell[x + y*m->width] == grid_apple){
            col = MAROON;
        }else if(m->cell[x + y*m->width] == grid_obstacle){
            col = BROWN;
        }
        DrawRectangle(x + x*cell_size, y + y*cell_size, cell_size, cell_size, col);
        //void DrawRectangle(int posX, int posY, int width, int height, Color color);
    }
    }
}


int main(){
    int width = 0, height = 0;

    scanf(" %d %d", &width, &height);
    if(width < 5 || height < 5){
        printf("width, height should be at least 5");
        return 0;
    } 
    struct map* newmap = create_map(width, height);

    if(newmap == NULL) {
        printf("newmap == NULL");
        return 0;
    }

    struct snake* newsnake = create_snake(newmap);
    if(newsnake == NULL){
        printf("newsnake == NULL");
        free(newmap);
        return 0;
    }

    printf("width = %d, height = %d\n", newmap->width, newmap->height);
    int cell_size = 32;//how many pixel are there in the map

    InitWindow(width * (cell_size + 1), height * (cell_size + 1), "Snake");
    SetTargetFPS(60);
    while(WindowShouldClose() == false){
        BeginDrawing();
        ClearBackground(BLACK);
        draw_map(newmap, cell_size);
        EndDrawing();
    }
    CloseWindow();

    free_map(newmap);
    free_snake(newsnake);

    return 0;
}
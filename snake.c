# include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

enum{grid_space, grid_snake, grid_apple, grid_obstacle} ;//定義每一網格可能內容(0 1 2 3)

struct map{//寬，高，設定全部格子(格子指標
    int width;
    int height;
    int *cell;//之後每一格應該是什麼值(0123)
};

struct point{//之後蛇每一節的座標
    int x;
    int y;
};
struct snake{
    int len;
    struct point *body;//蛇頭座標為body[0]..
    int dx;//每走一步蛇的x的變化
    int dy;//y的變化
};

//用malloc設定初始地圖(長，寬，記憶體需求量)
struct map* create_map(int width, int height){
    //要單一個struct map的記憶體
    struct map *new_map = malloc(sizeof(struct map)); 
    
    //除錯，防止空白的情況
    if (new_map == NULL) {
        return NULL;
    }
    //存寬，高，
    new_map->width = width;
    new_map->height = height; 

    //設定全部格子全部所需記憶體
    new_map->cell = malloc(sizeof(int) * new_map->width * new_map->height);
  
    if (new_map->cell == NULL) {
        free(new_map);            // 第二次失敗：先把已經要到的 struct 還回去
        return NULL;              // 再回報失敗
    }  

    //set all value of memory to space
    for(int i = 0; i <(new_map->width * new_map->height); i++){
        new_map->cell[i] = grid_space;
    }

    return new_map;
}

struct snake* create_snake(struct map* m){//在地圖創造一支新的蛇，置中，長度為三
    struct snake* new_snake = malloc(sizeof(struct snake));
    if (new_snake == NULL) {
        return NULL;
    }
    new_snake->body = malloc(sizeof(struct point) * m->width * m->height);//蛇可以塞滿整張地圖
      
    if (new_snake->body == NULL) {
        free(new_snake);            // 第二次失敗：先把已經要到的 struct 還回去
        return NULL;              // 再回報失敗
    }
    new_snake->len = 3;//先預設初始蛇常為3
    new_snake->body[0].x = (int)(m->width/2);
    new_snake->body[0].y = (int)(m->height/2);
    m->cell[m->width * new_snake->body[0].y + new_snake->body[0].x] = grid_snake;
    new_snake->body[1].x = (int)(m->width/2) + 1;
    new_snake->body[1].y = (int)(m->height/2);
    m->cell[m->width * new_snake->body[0].y + new_snake->body[0].x + 1] = grid_snake;
    new_snake->body[2].x = (int)(m->width/2) + 2;
    new_snake->body[2].y = (int)(m->height/2);
    m->cell[m->width * new_snake->body[0].y + new_snake->body[0].x + 2] = grid_snake;
    return new_snake;
    /*
    xxxxx
    xxxxx
    xx頭中尾
    xxxxx
    xxxxx
    */
}

struct snake* move_snake(struct snake* s){
    for(int i = 0; i < s->len; p++){
        s->body[i].x += s->dx;
        s->body[i].y += s->dy;
    }
    
    return s;
}

void free_map(struct map* map1){
    free(map1->cell);
    free(map1);
}

void free_snake(struct snake* snake1){
    free(snake1->body);
    free(snake1);
}

void draw_map(struct map* m, int cell_size){//類似printf的概念，不過是印象素地圖
    //void DrawRectangle(int posX, int posY, int width, int height, Color color);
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
    int cell_size = 32;//每一格多少像素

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
# include <stdio.h>
#include <stdlib.h>

enum{grid_space, grid_snake, grid_apple, grid_obstacle} ;//定義每一網格可能內容(0 1 2 3)

struct map{//寬，高，設定全部格子(格子指標
    int width;
    int height;
    int *cell;//之後每一格應該是什麼值(0123)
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


int main(){
    int w = 0, h = 0;
    scanf(" %d %d", &w, &h);
    struct map* newmap = create_map(w,h);
    printf("w = %d, h = %d\n", newmap->width, newmap->height);
    for(int i = 0; i < newmap->height; i++){
        for(int j = 0; j < newmap->width; j++){
            printf("%d ", newmap->cell[j + i*newmap->width]);
        }
        printf("\n");
    }

    return 0;
}
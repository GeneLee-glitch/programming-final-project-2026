# include <stdio.h>

enum{grid_space, grid_snake, grid_apple, grid_obstacle} ;//定義每一網格可能內容(0 1 2 3)
struct map{
    int width;
    int height;
    int *cell;//之後某一格應該是什麼值(0123)
};

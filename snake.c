#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

/*Speed init*/
#define START_DELAY 700
#define MIN_DELAY 400

/* Map size limits */
#define MIN_SIZE 5
#define MAX_SIZE 40

/* What each cell on the map can contain */
#define EMPTY    ' '
#define OBSTACLE '#'
#define FOOD     'f'
#define SNAKE_HEAD 'O'
#define SNAKE_BODY '*'

/* unknown booster  */
#define BOOSTER '?'

/* Directions for the snake */
#define UP    1
#define DOWN  2
#define LEFT  3
#define RIGHT 4



/*Snake body */
struct Snake {
    int *bodyX;     // 指標，指向 malloc 出來的陣列
    int *bodyY;
    int length;     // 目前蛇有幾節
    int lives;      // 生命數，之後道具會用
};

enum GameResult { RESULT_LOSE, RESULT_WIN };

enum BoosterType { BOOST_SPEED, BOOST_SHRINK, BOOST_LIFE };

/* The map is ONE block of memory (a 1D array) made with malloc.
 * Cell (x, y) is stored at map[y * width + x].
 * Example with width = 5: row 0 uses map[0..4], row 1 uses map[5..9], ... */

/* Make a map and fill it with EMPTY. Returns NULL if malloc fails. */
char *create_map(int width, int height)
{
    char *map = malloc(width * height * sizeof(char));
    if (map == NULL) {
        return NULL;
    }
    for (int i = 0; i < width * height; i++) {
        map[i] = EMPTY;
    }
    return map;
}

/* Ask for a number between min and max until the player types a valid one. */
int ask_size(char *name, int min, int max)
{
    int value;
    while (1) {
        printf("Enter map %s (%d-%d): ", name, min, max);
        if (scanf("%d", &value) == 1 && value >= min && value <= max) {
            return value;
        }
        printf("Invalid input, try again.\n");
        /* throw away the rest of the bad line so scanf does not loop forever */
        int c = getchar();
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
        if (c == EOF) {
            exit(1);
        }
    }
}

/* Is the cell (x, y) close to the centre of the map?
 * The snake will start in the centre, so we keep it free. */
int near_center(int width, int height, int x, int y, int safe)
{
    int dx = x - width / 2;
    int dy = y - height / 2;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    return dx <= safe && dy <= safe;
}

/* Put `item` on one random EMPTY cell (not near the centre).
 * Returns 1 if it worked, 0 if there is no free cell. */
int place_random(char *map, int width, int height, char item, int safe)
{
    /* Pass 1: count how many cells are allowed */
    int count = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (map[y * width + x] == EMPTY && !near_center(width, height, x, y, safe)) {
                count++;
            }
        }
    }
    if (count == 0) {
        return 0;
    }

    /* Pick the n-th allowed cell, randomly */
    int n = rand() % count;

    /* Pass 2: walk through the map again and stop at the n-th allowed cell */
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (map[y * width + x] == EMPTY && !near_center(width, height, x, y, safe)) {
                if (n == 0) {
                    map[y * width + x] = item;
                    return 1;
                }
                n--;
            }
        }
    }
    return 0;
}

/* Put about `percent` percent of the map as obstacles. */
void place_obstacles(char *map, int width, int height, int percent, int safe)
{
    int amount = width * height * percent / 100;
    for (int i = 0; i < amount; i++) {
        place_random(map, width, height, OBSTACLE, safe);
    }
}

/* Draw the map and its border. */
void print_map(char *map, int width, int height)
{
    printf("+");
    for (int x = 0; x < width * 2; x++) printf("-");
    printf("+\n");

    for (int y = 0; y < height; y++) {
        printf("|");
        for (int x = 0; x < width; x++) {
            /* print each cell twice so the map looks square */
            printf("%c%c", map[y * width + x], map[y * width + x]);
        }
        printf("|\n");
    }

    printf("+");
    for (int x = 0; x < width * 2; x++) printf("-");
    printf("+\n");
}

/* Move the cursor back to the top-left corner of the terminal,
 * so the next print_map overwrites the old picture instead of
 * printing below it. (Idea based on the sample code; Windows only.) */
void reset_cursor(void)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);  // get the console
    COORD pos = {0, 0};                          // target: column 0, row 0
    SetConsoleCursorPosition(h, pos);            // move the cursor there
}

void move_detection(int *dir)
{
    if (_kbhit()) 
    {          
        char key = _getch(); // Add 'W', 'A', 'S', 'D' keys to avoid caps lock
        if((key == 'w' || key == 'W') && *dir != DOWN) 
        {
            *dir = UP;
        }
        else if((key == 's' || key == 'S') && *dir != UP) 
        {
            *dir = DOWN;
        }
        else if((key == 'a' || key == 'A') && *dir != RIGHT) 
        {
            *dir = LEFT;
        }
        else if((key == 'd' || key == 'D') && *dir != LEFT) 
        {
            *dir = RIGHT;
        }
    }
    
}

void move_head(int *headX, int *headY, int dir)
{
    if(dir == UP)   (*headY) = (*headY) - 1 ;
    if(dir == DOWN) (*headY) = (*headY) + 1 ;
    if(dir == LEFT) (*headX) = (*headX) - 1 ;
    if(dir == RIGHT)(*headX) = (*headX) + 1 ;
}

int is_blocked(char *map, int width, int height, int x, int y)
{
    //outside the edge return 1 
    //is there a obstacle return 1
    //others return 0

    if((x >= width || x < 0) || (y >= height || y < 0) )
    {
        return 1 ;
    }
    if(map[y * width + x] == OBSTACLE)
    {
        return 1 ;
    }
    if(map[y * width + x] == SNAKE_BODY)
    {
        return 1 ;
    }
    
    return 0 ;
}

int init_snake(struct Snake *snake, int width, int height) // Initialize the snake structure
{
    snake->bodyX = malloc(width * height * sizeof(int));
    if(snake->bodyX == NULL)
    {
        return 0 ;
    }
    snake->bodyY = malloc(width * height * sizeof(int));
    if(snake->bodyY == NULL)
    {
        free(snake->bodyX);
        return 0 ;
    }
    snake->bodyX[0] = width / 2;
    snake->bodyY[0] = height / 2 ;
    snake->length = 1 ;
    snake->lives = 1 ;

    return 1 ;
}

void free_snake(struct Snake *snake)
{
    free(snake->bodyX);
    free(snake->bodyY);
}

/* Move the body one step. Only changes the coordinate arrays, not the map.
 * ate = 1 means the snake just ate food, so it grows by one. */
void move_snake_body(struct Snake *snake, int nextX, int nextY, int ate)
{
    if(ate)snake->length++;

    for(int i = snake->length - 1 ; i >= 1 ; i--)
    {
        snake->bodyX[i] = snake->bodyX[i-1];
        snake->bodyY[i] = snake->bodyY[i-1]; 
    }

    snake->bodyX[0] = nextX ;
    snake->bodyY[0] = nextY ;
}

/* Pick a random booster and apply its effect. */
void apply_booster(struct Snake *snake, char *map, int width, int *delay)
{
    enum BoosterType type = rand() % 3;
    

    if (type == BOOST_SPEED)
    {
        *delay -= 50;
        if (*delay < MIN_DELAY) *delay = MIN_DELAY;
    }
    else if (type == BOOST_SHRINK)
    {
        int snake_length = snake->length - 2 ;

        if(snake_length < 1)  snake_length = 1;
       
        for(int i = snake_length ; i < snake->length ; i++)
        {
            map[snake->bodyY[i] * width + snake->bodyX[i]] = EMPTY ;
        }

        snake->length = snake_length ;
    }
    else    // BOOST_LIFE
    {
        snake->lives++;
    }
}

void draw_frame(char *map , int width , int height , int score , int lives)
{
    reset_cursor();
    print_map(map, width, height);
    printf("Score: %d   \n", score);
    printf("Lives: %d   \n", lives);
}

void play_round(void)
{
    int width = ask_size("width", MIN_SIZE, MAX_SIZE);
    int height = ask_size("height", MIN_SIZE, MAX_SIZE);
    int dir = RIGHT; // initial direction of the snake
    int score = 0;
    int delay = START_DELAY;
    int win_length = width * height / 4; 
    if (win_length > 20) win_length = 20;  
    struct Snake snake;
    enum GameResult result = RESULT_LOSE; 
    
    char *map = create_map(width, height);
    if (map == NULL) {
        printf("Not enough memory.\n");
        return ;
    }

    if(!init_snake(&snake , width , height))
    {
        printf("Not enough memory.\n");
        free(map);            // 蛇失敗了，地圖已經配置，要記得釋放
        return ;
    }


    place_obstacles(map, width, height, 5, 1);
    place_random(map, width, height, FOOD, 1);
    map[snake.bodyY[0] * width + snake.bodyX[0]] = SNAKE_HEAD ;

    system("cls");
    print_map(map, width, height);

    while (1) 
    {
        int ate = 0;
        move_detection(&dir);

        int nextX = snake.bodyX[0];
        int nextY = snake.bodyY[0];
        move_head(&nextX, &nextY, dir);

        if (is_blocked(map, width, height, nextX, nextY))
        {
            if (snake.lives > 1)
            {
                snake.lives--;
                draw_frame(map, width, height, score, snake.lives);   // 更新畫面上的命數
                while (_kbhit()) _getch();                            // 清掉撞到前亂按的鍵
                Sleep(1000);                                          // 給玩家一秒鐘反應
                continue;                                             // 回到迴圈開頭
            }
            break;                                                    // 沒命了，結束
        }

        if(map[nextY * width + nextX] == FOOD) ate = 1 ;
         
        if (map[nextY * width + nextX] == BOOSTER)
        {
            apply_booster(&snake, map, width, &delay);
        }
        
        if (!ate)    // 吃到食物時尾巴不動
        {
            map[snake.bodyY[snake.length - 1] * width + snake.bodyX[snake.length - 1]] = EMPTY;
        }
        
        
        move_snake_body(&snake , nextX , nextY , ate);

        if(snake.length > 1) 
        {
            map[snake.bodyY[1] * width + snake.bodyX[1]] = SNAKE_BODY ;
        }

        map[snake.bodyY[0] * width + snake.bodyX[0]] = SNAKE_HEAD;
        if(ate) 
        {
            place_random(map , width , height , FOOD , 1);
            if(rand() % 4 == 0) place_random(map , width , height , BOOSTER , 1);
            score+= 10 ;
        }



        draw_frame(map , width , height , score , snake.lives);

        if (snake.length >= win_length) 
        {
            result = RESULT_WIN;
            break;
        }

        Sleep(delay);
    }

    free_snake(&snake);
    free(map);
    
    if (result == RESULT_WIN) {
        printf("Congratulations! You won!\n");
    }
    else 
    {
        printf("Game Over! You lost!\n");
    }
    printf("Final Score: %d\n", score);
    return ;
}

/* Ask whether to play again. Returns 1 for yes, 0 for no. */
int ask_play_again(void)
{
    while (_kbhit()) _getch();
    printf("Do you want to play again? (y/n)\n");

    while (1)
    {
        char ans = _getch();
        if (ans == 'y' || ans == 'Y') return 1;
        if (ans == 'n' || ans == 'N') return 0;
    }
}

int main(void)
{
    srand(time(NULL));          // 只在程式開頭呼叫一次
    do {
        play_round();           // 玩一整局
    } while (ask_play_again());
    printf("Thanks for playing! Press any key to exit.\n");
    _getch();
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

/* Map size limits */
#define MIN_SIZE 5
#define MAX_SIZE 40

/* What each cell on the map can contain */
#define EMPTY    ' '
#define OBSTACLE '#'
#define FOOD     'f'
#define SNAKE_HEAD 'O'

/* Directions for the snake */
#define UP    1
#define DOWN  2
#define LEFT  3
#define RIGHT 4

/*Sleep time*/
#define SLEEP_DELAY 600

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
    
    return 0 ;
}

int main(void)
{
    srand(time(NULL));

    int width = ask_size("width", MIN_SIZE, MAX_SIZE);
    int height = ask_size("height", MIN_SIZE, MAX_SIZE);
    int dir = RIGHT; // initial direction of the snake
    int headX = width / 2 ;
    int headY = height / 2 ;
    
    char *map = create_map(width, height);
    if (map == NULL) {
        printf("Not enough memory.\n");
        return 1;
    }

    place_obstacles(map, width, height, 5, 1);
    place_random(map, width, height, FOOD, 1);
    map[headY * width + headX] = SNAKE_HEAD ;

    system("cls");
    print_map(map, width, height);

    while (1) 
    {
        move_detection(&dir);

        int nextX = headX;
        int nextY = headY;
        move_head(&nextX, &nextY, dir);

        if (is_blocked(map, width, height, nextX, nextY)) {
            break;
        }

        map[headY * width + headX] = EMPTY;
        headX = nextX;
        headY = nextY;
        map[headY * width + headX] = SNAKE_HEAD;
        reset_cursor();
        print_map(map, width, height);
        Sleep(SLEEP_DELAY);
    }

    free(map);
    printf("Game Over");
    return 0;
}
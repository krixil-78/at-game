
#include <conio.h>
#include <stdlib.h>
#include <stdio.h>
#include <windows.h>

#include "clamping.h"
#include "utils.h"

// characters :o
const char WALL = '#';
const char AIR = ' ';
const char THING = '@';

typedef struct
{
    int x;
    int y;
} Thing;

typedef struct 
{
    int x;
    int y;
} Map;

void clearScreen(void)
{
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD position = {0, 0};
    SetConsoleCursorPosition(output, position);
}

void findSquare(int i, int j, Map map, Thing thing, char *result)
{
    if ((i == 0 || i == map.y-1) || (j == 0 || j == map.x-1))
    {
        *result = WALL;
        return;
    }

    if (i == (thing.y) && j == (thing.x))
    {
        *result = THING;
        return;
    }

    *result = AIR;
}

void move(char input, Thing *thing, Map map)
{
    if (input == 'w') (thing->y)--;
    else if (input == 's') (thing->y)++;
    else if (input == 'a') (thing->x)--;
    else if (input == 'd') (thing->x)++;
    
    thing->x = clamp(thing->x, 1, map.x-2);
    thing->y = clamp(thing->y, 1, map.y-2);
}

int main(void) {

    char input;
    int width, height;
    setWidthAndHeight("Please, input your map width and height: ", "Invalid input !!!", &width, &height);

    Map map = { .x = width, .y = height };
    Thing thing = { .x = 3, .y = 3 };

    thing.x = clamp(thing.x, 1, map.x-2);
    thing.y = clamp(thing.y, 1, map.y-2);

    size_t bSize = ( ((size_t)map.y * ((size_t)map.x+1)) +1 );
    char *buffer = malloc(bSize);
    if (!buffer)
    {
        return 1;
    }
    
    system("cls");
    while (1)
    {
        // clear previous render
       clearScreen();

        // render
        size_t _index = 0;

        char _char;

        for (int i = 0; i < map.y; i++)
        {
            for (int j = 0; j < map.x; j++)
            {
            findSquare(i, j, map, thing, &_char);
            buffer[_index++] = _char;
            }
        buffer[_index++] ='\n';
        }
        buffer[_index] = '\0';
        printf("%s", buffer);

        // move thing
        input = _getch();
        if (input == 'q') break;
        move(input, &thing, map);
    }

    free(buffer);
    return 0;
}
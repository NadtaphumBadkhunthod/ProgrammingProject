#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool solveMaze(char maze[25][25], int rows, int cols, bool visited[25][25], int curR, int curC);

int main()
{
    char maze[25][25];
    bool visited[25][25] = {0};
    int rows = 0;
    int cols = 0;
    int start[2] = {-1, -1};
    int end[2] = {-1, -1};

    FILE *file = fopen("MAP01.txt", "r");
    FILE *outputfile = fopen("68010366.txt", "w");

    while (fgets(maze[rows], 25, file) != NULL)
    {
        int current_line_length = strlen(maze[rows]);

        cols = 0;
    
        while (cols < current_line_length)
        {
            if (maze[rows][cols] == 's')
            {
                start[0] = rows;
                start[1] = cols;
            }
            else if (maze[rows][cols] == 'E')
            {
                end[0] = rows;
                end[1] = cols;
            }

            cols++;
        }
        rows++;
    }
    fclose(file);

    if (start[0] == -1 || end[0] == -1)
    {
        return 1;
    }

    int pathFound = solveMaze(maze, rows, cols, visited, start[0], start[1]);

    if (pathFound)
    {
        printf("Path found!\n");
        maze[start[0]][start[1]] = 's';
        maze[end[0]][end[1]] = 'E';

        for (int i = 0; i < rows; i++)
        {
            fprintf(outputfile, "%s", maze[i]);
        }

        fclose(outputfile);
    }
    else
    {
        printf("No path found from 'S' to 'E'.\n");
    }

    return 0;
}

bool solveMaze(char maze[25][25], int rows, int cols, bool visited[25][25], int curR, int curC)
{
    if (curR < 0 || curR >= rows || curC < 0 || curC >= cols)
        return 0;
    if (maze[curR][curC] == '#' || visited[curR][curC])
        return 0;
    if (maze[curR][curC] == 'E')
        return 1;

    visited[curR][curC] = 1;

    if (solveMaze(maze, rows, cols, visited, curR - 1, curC))
    {
        if (maze[curR][curC] == ' ')
            maze[curR][curC] = '+';
        return 1;
    }
    if (solveMaze(maze, rows, cols, visited, curR + 1, curC))
    {
        if (maze[curR][curC] == ' ')
            maze[curR][curC] = '+';
        return 1;
    }
    if (solveMaze(maze, rows, cols, visited, curR, curC + 1))
    {
        if (maze[curR][curC] == ' ')
            maze[curR][curC] = '+';
        return 1;
    }
    if (solveMaze(maze, rows, cols, visited, curR, curC - 1))
    {
        if (maze[curR][curC] == ' ')
            maze[curR][curC] = '+';
        return 1;
    }
    return 0;
}
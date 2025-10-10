#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

static const char DEAD = ' ';
static const char LIVE = '*';
static const int BOARD_SIZE = 30;
static const int BOARD_OFFSET = 1;
static const int ITERATIONS = 1000;
static const int ALIVE_TRESHOLD = 20;

int main()
{
  // Add padding to avoid edge cases
  char actualSize = BOARD_SIZE + 2;
  // char board[11][11] = {
  //     {DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD},
  //     {DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD},
  //     {DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD},
  //     {DEAD, DEAD, DEAD, DEAD, LIVE, DEAD, DEAD, DEAD, DEAD, DEAD},
  //     {DEAD, DEAD, DEAD, LIVE, LIVE, DEAD, DEAD, DEAD, DEAD, DEAD},
  //     {DEAD, DEAD, DEAD, DEAD, LIVE, LIVE, DEAD, DEAD, DEAD, DEAD},
  //     {DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD},
  //     {DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD},
  //     {DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD},
  //     {DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD}};
  char board[actualSize][actualSize];
  char calculated[actualSize][actualSize];
  char (*show)[actualSize] = board;
  char (*calc)[actualSize] = calculated;
  int max = actualSize - BOARD_OFFSET;

  // Populate board with random cells
  srand(time(NULL));
  for (int i = BOARD_OFFSET; i < max; ++i)
  {
    for (int j = BOARD_OFFSET; j < max; ++j)
    {
      int random = rand() % (100 + 1);
      if (random <= ALIVE_TRESHOLD)
      {
        board[i][j] = LIVE;
      }
      else
      {
        board[i][j] = DEAD;
      }
    }
  }

  for (int iteration = 0; iteration < ITERATIONS; ++iteration)
  {

    // Print the current board state
    printf("Iteration number: %d \n", iteration + 1);
    for (int i = 0; i < actualSize; ++i)
    {
      for (int j = 0; j < actualSize; ++j)
      {
        if (i < BOARD_OFFSET || i >= max)
        {
          printf("=");
          continue;
        }

        if (j < BOARD_OFFSET || j >= max)
        {
          printf("|");
          continue;
        }

        printf("%c", show[i][j]);
      }

      printf("\n");
    }

    for (int i = BOARD_OFFSET; i < max; i++)
    {
      for (int j = BOARD_OFFSET; j < max; j++)
      {
        int alive = 0;
        char current = show[i][j];
        for (int k = i - 1; k <= i + 1; ++k)
        {
          for (int l = j - 1; l <= j + 1; ++l)
          {
            // Skip the current cell
            if (l == j && k == i)
            {
              continue;
            }

            if (show[k][l] == LIVE)
            {
              alive++;
            }
          }
        }

        // Calculate surviving and new cells
        calc[i][j] = DEAD;
        if (current == DEAD)
        {
          if (alive == 3)
          {
            calc[i][j] = LIVE;
          }

          continue;
        }

        if (alive == 3 || alive == 2)
        {
          calc[i][j] = LIVE;
        }
      }
    }

    // Swap pointers
    char (*temp)[actualSize] = show;
    show = calc;
    calc = temp;
    sleep(1);
    if (iteration != ITERATIONS - 1)
    {
      system("clear");
    }
  }

  return 0;
}
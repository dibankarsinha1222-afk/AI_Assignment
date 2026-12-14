
#include <stdio.h>
#include <stdlib.h>

int board[20][20];
int n, count = 0;

int isSafe(int row, int col)
{
    int i, j;


    for(i = 0; i < row; i++)
        if(board[i][col] == 1)
            return 0;


    for(i = row-1, j = col-1; i >= 0 && j >= 0; i--, j--)
        if(board[i][j] == 1)
            return 0;

    for(i = row-1, j = col+1; i >= 0 && j < n; i--, j++)
        if(board[i][j] == 1)
            return 0;

    return 1;
}


void display()
{
    int i, j;

    count++;
    printf("\nSolution %d:\n", count);

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            if(board[i][j] == 1)
                printf(" Q ");
            else
                printf(" . ");
        }
        printf("\n");
    }
}

void solve(int row)
{
    int col;

    if(row == n)
    {
        display();
        return;
    }

    for(col = 0; col < n; col++)
    {
        if(isSafe(row, col))
        {
            board[row][col] = 1;

            solve(row + 1);

            board[row][col] = 0;
        }
    }
}

int main()
{
    int i, j;

    printf("Enter number of queens: ");
    scanf("%d", &n);

    if(n < 1 || n > 20)
    {
        printf("Enter N between 1 and 20");
        return 0;
    }

    solve(0);

    if(count == 0)
        printf("No solution exists\n");
    else
        printf("\nTotal solutions = %d\n", count);

    return 0;
}

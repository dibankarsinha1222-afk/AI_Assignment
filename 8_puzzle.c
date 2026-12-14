
#include <stdio.h>
#include <stdlib.h>

#define MAX 362880

typedef struct {
    int board[9];
    int g, f;
    int rank;
} Node;

int bestG[MAX];
int parent[MAX];
int boards[MAX][9];

// Calculate unique rank of a board
int getRank(int a[])
{
    int rank = 0, fact = 1;
    int i, j, smaller;

    for(i = 8; i >= 0; i--)
    {
        smaller = 0;

        for(j = i + 1; j < 9; j++)
            if(a[j] < a[i])
                smaller++;

        rank += smaller * fact;
        fact *= (9 - i);
    }

    return rank;
}

// Manhattan distance
int heuristic(int a[])
{
    int h = 0, i, value;

    for(i = 0; i < 9; i++)
    {
        value = a[i];

        if(value != 0)
        {
            int goalRow = (value - 1) / 3;
            int goalCol = (value - 1) % 3;

            int row = i / 3;
            int col = i % 3;

            h += abs(row - goalRow)
               + abs(col - goalCol);
        }
    }

    return h;
}

// Min heap functions
Node heap[1000000];
int heapSize = 0;

void push(Node x)
{
    int i = ++heapSize;

    while(i > 1 && heap[i/2].f > x.f)
    {
        heap[i] = heap[i/2];
        i /= 2;
    }

    heap[i] = x;
}

Node pop()
{
    Node result = heap[1];
    Node last = heap[heapSize--];

    int i = 1, child;

    while(i * 2 <= heapSize)
    {
        child = i * 2;

        if(child + 1 <= heapSize &&
           heap[child+1].f < heap[child].f)
            child++;

        if(last.f <= heap[child].f)
            break;

        heap[i] = heap[child];
        i = child;
    }

    heap[i] = last;

    return result;
}

// Display board
void display(int a[])
{
    int i;

    for(i = 0; i < 9; i++)
    {
        if(a[i] == 0)
            printf("   ");
        else
            printf(" %d ", a[i]);

        if(i % 3 == 2)
            printf("\n");
    }

    printf("\n");
}

// Print solution path
void printPath(int r)
{
    if(r == -1)
        return;

    printPath(parent[r]);
    display(boards[r]);
}

// Check solvability
int isSolvable(int a[])
{
    int inv = 0, i, j;

    for(i = 0; i < 9; i++)
    {
        for(j = i+1; j < 9; j++)
        {
            if(a[i] && a[j] && a[i] > a[j])
                inv++;
        }
    }

    return inv % 2 == 0;
}

int main()
{
    int start[9], goal[9] =
    {1,2,3,4,5,6,7,8,0};

    int i, currentRank, newRank;
    int pos, row, col, nr, nc;
    int dr[] = {-1,1,0,0};
    int dc[] = {0,0,-1,1};

    printf("Enter initial state (0 for blank):\n");

    for(i = 0; i < 9; i++)
        scanf("%d", &start[i]);

    if(!isSolvable(start))
    {
        printf("No solution exists!\n");
        return 0;
    }

    for(i = 0; i < MAX; i++)
    {
        bestG[i] = 999999;
        parent[i] = -1;
    }

    currentRank = getRank(start);

    for(i = 0; i < 9; i++)
        boards[currentRank][i] = start[i];

    bestG[currentRank] = 0;

    Node first;

    for(i = 0; i < 9; i++)
        first.board[i] = start[i];

    first.g = 0;
    first.f = heuristic(start);
    first.rank = currentRank;

    push(first);

    while(heapSize > 0)
    {
        Node current = pop();

        currentRank = current.rank;

        if(current.g != bestG[currentRank])
            continue;

        if(currentRank == getRank(goal))
        {
            printf("\nSolution found!\n");
            printf("Total moves: %d\n\n", current.g);
            printPath(currentRank);
            return 0;
        }

        // Find blank position
        for(i = 0; i < 9; i++)
            if(current.board[i] == 0)
                pos = i;

        row = pos / 3;
        col = pos % 3;

        // Generate four possible moves
        for(i = 0; i < 4; i++)
        {
            nr = row + dr[i];
            nc = col + dc[i];

            if(nr >= 0 && nr < 3 &&
               nc >= 0 && nc < 3)
            {
                Node next = current;

                int newPos = nr * 3 + nc;

                // Swap blank with adjacent tile
                next.board[pos] = next.board[newPos];
                next.board[newPos] = 0;

                next.g = current.g + 1;
                next.f = next.g + heuristic(next.board);

                newRank = getRank(next.board);
                next.rank = newRank;

                if(next.g < bestG[newRank])
                {
                    bestG[newRank] = next.g;
                    parent[newRank] = currentRank;

                    for(int j = 0; j < 9; j++)
                        boards[newRank][j] = next.board[j];

                    push(next);
                }
            }
        }
    }

    printf("No solution found!\n");

    return 0;
}

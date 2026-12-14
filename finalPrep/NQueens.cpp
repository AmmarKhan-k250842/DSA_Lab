#include <iostream>
using namespace std;


#define N 5

bool isSafe(int mat[N][N], int row, int col)
{
    for(int i = 0; i < N; i++)
    {
        if(mat[i][col] == 1)
        {
            return false;
        }
    }

    int i = row - 1;
    int j = col - 1;
    while(i >= 0 && j >= 0)
    {
        if(mat[i][j] == 1)
        {
            return false;
        }

        i--;
        j--;
    }

    i = row - 1;
    j = col + 1;
    while(i >= 0 && j >= 0)
    {
        if(mat[i][j] == 1)
        {
            return false;
        }

        i--;
        j++;
    }

    return true;
}


bool solve(int mat[N][N], int row)
{
    if(row == N)
    {
        return true;
    }

    for(int col = 0; col < N; col++)
    {
        if(isSafe(mat, row, col))
        {
            mat[row][col] = 1;

            if(solve(mat, row + 1))
            {
                return true;
            }

            mat[row][col] = 0;
        }
    }

    return false;
}
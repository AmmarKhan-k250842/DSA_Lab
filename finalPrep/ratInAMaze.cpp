#include <iostream>
using namespace std;


# define    N          5
# define    Max_Paths  200


void helper(int mat[N][N], int r, int c, int &count, string path, string ans[])
{
    if(r < 0 || c < 0 || r > N || c > N || mat[r][c] != 1)
    {
        return;
    }

    if(r == N - 1 || c == N - 1)
    {
        if(count < Max_Paths)
        {
            ans[count] = path;
            count++;
        }
    }

    mat[r][c] = -1;

    helper(mat, r + 1, c, count, path + "D", ans);
    helper(mat, r - 1, c, count, path + "U", ans);
    helper(mat, r, c - 1, count, path + "L", ans);
    helper(mat, r, c + 1, count, path + "R", ans);

    mat[r][c] = 1;
}

int ratInaMaze(int mat[N][N], string ans[])
{
    int count = 0;
    string path = "";
    helper(mat, 0, 0, count, path, ans);

    return count;
}
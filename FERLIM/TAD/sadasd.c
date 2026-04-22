#include <stdio.h>
#include <stdlib.h>
int main()
{
    int **m;
    int row = 2;
    int col = 3;
    int count = 0;

    m = (int**)calloc(row, sizeof(int*));

    for(int i = 0; i < row; i++)
    {
        m[i] = (int*)calloc(col, sizeof(int));
    }

    printf("&m = %p | m = %p\n\n", &m, m);

    for (int i = 0; i < row; i++)
    {
        printf("&m[%d] = %p | m[%d] = %p\n\n", i, &m[i], i, m[i]);

        for (int j = 0; j < col; j++)
        {
            m[i][j] = count;
            count++;
            printf("&m[%d][%d] = %p | m[%d][%d] = %d\n\n", i, j, &m[i][j], i, j, m[i][j]);  
        }
        puts("");
    }
    
    return 0;
}
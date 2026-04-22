#include <stdio.h>
#include <stdlib.h>

int main()
{
    int slices = 2;
    int row = 2;
    int col = 3;
    int count = 0;
    
    int***n = (int***)calloc(slices, sizeof(int**));
    printf("&n = %p, n = %p\n\n", &n, n);

    for (int k = 0; k < slices; k++)
    {
        n[k] = (int**)calloc(row,sizeof(int*));

        for (int i = 0; i < row; i++)
        {
            n[k][i] = (int*)calloc(col, sizeof(int));
        }
        
    }
    

    for (int k = 0; k < slices; k++)
    {
        printf("&n[%d] = %p, n[%d] = %p\n", k, &n[k], k, n[k]);
        for (int i = 0; i < row; i++)
        {
            printf("&n[%d][%d] = %p, n[%d][%d] = %p\n", k, i, &n[k][i], k, i, n[k][i]);
            for (int j = 0; j < col; j++)
            {
                n[k][i][j] = count++;
                printf("&n[%d][%d][%d] = %p, n[%d][%d][%d] = %d\n",k,i,j,&n[k][i][j],k,i,j,n[k][i][j]);
            }
            puts("");
        }
        puts("");
    }
    
    return 0;
}
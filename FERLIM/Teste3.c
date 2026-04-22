#include <stdio.h>
#include <stdlib.h>


int main() {
    int vs[5] = {0,10,20,30,40};

    puts("VETOR ESTATICO!!");
    for (int i = 0; i < 5; i++)
    {
        printf("&vs[%d]: %p | vs[%d]: %d\n", i, &vs[i], i,  vs[i]);
    }
    puts("\n");
    
    int *vh = (int*) malloc(5 * sizeof(int));

    puts("VETOR DINAMICO!! MALLOC");
    for (int i = 0; i < 5; i++)
    {
        printf("&vh[%d]: %p | vh[%d]: %d\n", i, &vh[i], i,  vh[i]);
    }
    puts("\n");

    int *vc = (int*) calloc(5, sizeof(int));

    puts("VETOR DINAMICO!! CALLOC");
    for (int i = 0; i < 5; i++)
    {
        printf("&vc[%d]: %p | vc[%d]: %d\n", i, &vc[i], i,  vc[i]);
    }
    puts("\n");

    free(vh);
    free(vc);
    vh = NULL;
    vc = NULL;
    return 0;
}
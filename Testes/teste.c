/******************************************************************************

                            Online C Compiler.
                Code, Compile, Run and Debug C program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <stdio.h>
#include <string.h>

struct Primer
{
    int num;
    char letra;
    char string[30];
};


int main()
{
    struct Primer i = {13, 'B', "Texto"};
    struct Primer i2;

    i2 = i;
    
    /*i.num = 13;
    i.letra = 'B';
    strcpy(i.string, "texto");*/

    printf("Meu numero: %d", i2.num);
    printf("\n\n");
    printf("Minha letra: %c", i2.letra);
    printf("\n\n");
    printf("Meu numero: %s", i2.string);
    printf("\n\n");


    return 0;
}
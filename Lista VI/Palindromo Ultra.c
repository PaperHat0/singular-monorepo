#include <stdio.h>
#include <string.h>

int palin(char *s1);
int palinaux(char *s1, int quant, int i);

void main()
{
    char s1[10] = "abccsa";
    int r = 0;

    r = palin(s1);

    if (r == 0)
    {
        printf("Essa sequencia NAO é um palindromo.");
    }
    else
    {
        printf("Essa sequencia é um palindromo.");
    }

    printf("\n\n");

}

int palin(char *s1)
{
    int i = 0, quant = strlen(s1);
    if (s1[i] == s1[quant - 1])
    {
        return palinaux(s1, quant - 1, i + 1);
    }
    else
    {
        return 0;
    }
}

int palinaux(char *s1, int quant, int i)
{
    if (s1[i] == s1[quant - 1])
    {
        palinaux(s1, quant - 1, i + 1);
        return 1;
    }
    else
    {
        return 0;
    }
}

#include <stdio.h>
#include <string.h>

int rem(char *s1, char n);
int remnaux(char *s1, char n, int i);

void main()
{
    char s1[10] = "abccsa";
    char n;

    printf("Digite a letra que vai ser retirada: ");
    scanf(" %c", &n);

    rem(s1, n);

    printf("%c", *s1);


    printf("\n\n");
    
}

int rem(char *s1, char n)
{
    int i = 0;
    if (i <= strlen(s1))
    {
        if (s1[i] == n){
            s1[i] = '\0';
        }

        return remnaux(s1, n, i + 1);
    }
}

int remnaux(char *s1, char n, int i)
{
    if (i <= strlen(s1))
    {
        if (s1[i] == n){
            s1[i] = '\0';
        }

        return remnaux(s1, n, i + 1);
    }
}

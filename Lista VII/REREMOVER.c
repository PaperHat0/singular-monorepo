#include <stdio.h>
#include <string.h>

int rem(char *s1, int p1, int p2);
int remnaux(char *s1, char n, int i);

void main()
{
    char s1[10] = "abccsa";
    int n;
    int p1, p2;

    
    printf("Digite o inicio do intervalo: ");
    scanf("%d", &p1);
    printf("Digite o fim do intervalo: ");
    scanf("%d", &p2);

    n = rem(s1, p1, p2);

    if (n == 0){
        printf("Desculpe, mas remoção não pode ser realizada.");
    }
    else{
        printf("remoção realizada com sucesso.");
    }

    printf("\n\n");
    
}

int rem(char *s1, int p1, int p2)
{
    if ((p1 <= strlen(s1)) || (p2 <= strlen(s1)))
    {
        if (p1 <= p2){
            s1[p1] = '\0';
            rem(s1, p1 + 1, p2);
            return 1;
        }
    }
    else
    {
        return 0;
    }
}
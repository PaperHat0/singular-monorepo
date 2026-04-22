#include <stdio.h>
#include <string.h>

int palin(char *s1, int p, int n);
int palinaux(char *s1, char *s2, int p, int n, int i);

void main()
{
    char s1[10] = "abccsa";
    int p, n;

    printf("Digite onde você quer que começe essa String: ");
    scanf("%d", &p);
    printf("Digite quantas espaços essa string ocupara: ");
    scanf("%d", &n);

    palin(s1, p ,n);

    

    printf("\n\n");

}

int palin(char *s1, int p, int n)
{
    char s2[n - p];
    int i = 0;

    if (p <= n)
    {
        s2[i] = s1[p]; 
        palinaux(s1, s2, p + 1, n, i + i);
    }
}

int palinaux(char *s1, char *s2, int p, int n, int i)
{
    if (p <= n)
    {
        s2[i] = s1[p]; 
        palinaux(s1, s2, p + 1, n, i + i);
    }
    else
    {
        for(int t=0;t <= n-p; t++)
        {
            printf("%c ", s2[t]);
        }
    }
}
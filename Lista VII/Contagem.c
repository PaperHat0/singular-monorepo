#include <stdio.h>
#include <string.h>

int cont(char *s1, int n);
int is_counted(char *s1, int len, char c);

void main()
{
    char s1[10] = "abccsa";
    int resp;
    

    resp = cont(s1, strlen(s1));

    printf("A string \"%s\" tem %d caracteres distintos.\n", s1, resp);
    

    printf("\n\n");
    
}

int cont(char *s1, int n)
{
    if (n == 0)
    {
        return 0;
    }   

    int conter = cont(s1, n - 1);

    char current_char = s1[n-1];

    if (!is_counted(s1, n - 1, current_char)){
        conter++;
    }

    return conter;
}

int is_counted(char *s1, int len, char c)
{
    if(len == 0)
    {
        return 0;
    }

    if(s1[len - 1] == c)
    {
        return 1;
    }
    return is_counted(s1, len - 1, c);
}
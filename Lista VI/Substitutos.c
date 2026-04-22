#include <stdio.h>
#include <string.h>

char stringlen(char s1[]);
int stringcop(int V[], int quant, int r);
int stringcat(int V[], int quant, int r);
int stringcmp(int V[], int quant, int r);

void main()
{
    char s1[10] = "abcdef";
    char s2[10] = "fghijk";
    int i = 0;
    int resp;

    resp = stringlen(s1);
    printf("Esse é a largura dessa string: %d", resp);

}

   

char stringlen(const char *s) {
    if (*s == '\0') {
        return 0;
    }
    return 1 + my_strlen(s + 1);
}

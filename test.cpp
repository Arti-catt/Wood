#include <stdio.h>

int main()
{
    char str[100] = "str";
    printf("%d\n", scanf("\"%[^\"]\"", str));
    const char *string = str;
    printf("%s/%s\n", str, string);
    printf("%p/%p\n", str, string);
    return 0;
}
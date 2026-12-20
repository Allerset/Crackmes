#include<stdio.h>
#include<string.h>

int main()
{
    char input[15];
    char weare[] = "always";

    while (1)
    {
        fputs("enter the password = ", stdout);
        fgets(input,sizeof(input), stdin);

        input[strcspn(input, "\n")] = '\0';

        if(strcmp(input, weare) == 0)
        {
            fputs("welcome to fsociety\n",stdout);
            break;
        }

        else
        {
            fputs("false try again\n", stdout);
        }
    }
    fputs("press any key to exit...", stdout);
    getchar();
    return 0;
    
}
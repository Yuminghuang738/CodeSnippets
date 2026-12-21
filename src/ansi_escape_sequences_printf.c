#include <stdio.h>
// gcc ansi_escape_sequences_printf.c -lm -o ansi_escape_sequences_printf
int main() 
{
    int n = 100;
    int r1 = 255, g1 = 0, b1 = 0;
    int r2 = 0,   g2 = 0, b2 = 255;
    for (int i = 0; i < n; i++)
    {
        float t = (float)i/n;
        int r = r1*(1 - t) + r2;
        int g = g1*(1 - t) + g2;
        int b = b1*(1 - t) + b2; 

        printf("\033[38;2;%d;%d;%dm*", r, g, b);
    }
    printf("\n\033[0m");
}
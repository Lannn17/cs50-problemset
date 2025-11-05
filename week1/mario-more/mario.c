#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // 定义高度
    int h;
    // 定义此刻格数
    int c;
    // 定义此刻行数
    int l;

    do
    {
        h = get_int("How tall the pyramids should be?");
    }
    while (h < 1 || h > 8);

    for (l = 1; l <= h; l++)
    {
        for (c = 1; c <= h - l; c++)
        {
            printf(" ");
        }
        for (c = 1; c <= l; c++)
        {
            printf("#");
        }
        printf("  ");
        for (c = 1; c <= l; c++)
        {
            printf("#");
        }
        printf("\n");
    }
}

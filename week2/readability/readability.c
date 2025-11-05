#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int compute_index(string text);

int main(void)
{
    string text = get_string("Text: ");
    int index = compute_index(text);

    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index >= 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}

int compute_index(string text)
{
    int l = 0;
    int s = 0;
    int w = 1;
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (isupper(text[i]) || islower(text[i]))
        {
            l = l + 1;
        }
        else if (text[i] == '.' || text[i] == '?' || text[i] == '!')
        {
            s = s + 1;
        }
        else if (text[i] == ' ')
        {
            w = w + 1;
        }
    }
    double L = ((double) l / w) * 100;
    double S = ((double) s / w) * 100;
    int index = round(0.0588 * L - 0.296 * S - 15.8);
    return index;
}

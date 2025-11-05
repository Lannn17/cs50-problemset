#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

string encipher(string text, string key);

int main(int argc, string argv[])
{
    // get key
    // validate key
    // 排除多个指令或无指令
    if (argc != 2)
    {
        printf("Usage: ./substituion key\n");
        return 1;
    }
    // 排除错误长度指令
    if (strlen(argv[1]) != 26)
    {
        printf("Key must contain 26 characters.\n");
        return 1;
    }
    // 排除非字母指令+重复字母指令
    bool seen[26] = {false};
    for (int i = 0; i < 26; i++)
    {
        if (isalpha(argv[1][i]))
        {
            int index = toupper(argv[1][i]) - 'A';
            if (seen[index])
            {
                printf("Key must not contain repeated characters.\n");
                return 1;
            }
            else
            {
                seen[index] = true;
            }
        }
        else
        {
            printf("Key must only contain alphabetic characters.\n");
            return 1;
        }
    }
    // get plaintext
    string text = get_string("plaintext: ");
    string ciphertext = encipher(text, argv[1]);
    // print ciphertext
    printf("ciphertext: %s\n", ciphertext);
    return 0;
}
// encipher
string encipher(string text, string key)
{
    for (int i = 0; i < strlen(text); i++)
    {
        if (isupper(text[i]))
        {
            int index = text[i] - 'A';
            text[i] = toupper(key[index]);
        }
        else if (islower(text[i]))
        {
            int index = text[i] - 'a';
            text[i] = tolower(key[index]);
        }
    }
    return text;
}

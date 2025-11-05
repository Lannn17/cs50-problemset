#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

const int BUFFER_SIZE = 512;

int main(int argc, char *argv[])
{
    // check command-line arguments
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    FILE *card = fopen(argv[1], "rb");
    // check whether the file can be opened
    if (card == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    // define header
    uint8_t buffer[BUFFER_SIZE];
    int count = 0;
    char filename[8];
    FILE *image = NULL;

    // check the header of each block
    while (fread(buffer, 1, BUFFER_SIZE, card) == BUFFER_SIZE)
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && buffer[3] >= 0xe0 &&
            buffer[3] <= 0xef)
        {
            if (image != NULL)
            {
                fclose(image);
            }

            // define ###.jpg
            sprintf(filename, "%03i.jpg", count);
            image = fopen(filename, "wb");
            count++;
        }

        // output image
        if (image != NULL)
        {
            fwrite(buffer, 1, BUFFER_SIZE, image);
        }
    }
    if (image != NULL)
    {
        fclose(image);
    }
    fclose(card);
}

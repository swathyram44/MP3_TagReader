#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mp3_header.h"

int convert_BE_to_LE(int size)
{
    char *ptr = (char *)&size;
    char temp;

    temp = ptr[0]; ptr[0] = ptr[3]; ptr[3] = temp;
    temp = ptr[1]; ptr[1] = ptr[2]; ptr[2] = temp;

    return size;
}

void view_tag(char *filename)
{
    printf("Reading MP3 tag info from: %s\n\n", filename);

    FILE *fp = fopen(filename, "rb");
    if (fp == NULL)
    {
        printf("❌ Error opening file: %s\n", filename);
        return;
    }

    char id3[4] = {0};
    fread(id3, 3, 1, fp);
    if (strcmp(id3, "ID3") != 0)
    {
        printf("❌ Not a valid MP3 file with ID3 tag!\n");
        fclose(fp);
        return;
    }

    // Skip version (2 bytes) + flags (1 byte) + size (4 bytes)
    fseek(fp, 7, SEEK_CUR);

    printf("------------------------------------------\n");
    printf("   MP3 Tag Reader and Editor for ID3v2\n");
    printf("------------------------------------------\n");

    while (1)
    {
        char TAG[5] = {0};
        if (fread(TAG, 4, 1, fp) != 1)
            break; 

        int size = 0;
        if (fread(&size, 4, 1, fp) != 1)
            break;
        size = convert_BE_to_LE(size);

        unsigned char flags[2];
        if (fread(flags, 1, 2, fp) != 2)
            break;

        if (size <= 0)
            break;

        
        unsigned char encoding;
        if (fread(&encoding, 1, 1, fp) != 1)
            break;

        char *info = malloc(size);
        if (!info)
        {
            printf("Memory error.\n");
            break;
        }

        fread(info, 1, size - 1, fp);
        info[size - 1] = '\0';

        if (strcmp(TAG, "TIT2") == 0)
            printf("Title      : %s\n", info);
        else if (strcmp(TAG, "TPE1") == 0)
            printf("Artist     : %s\n", info);
        else if (strcmp(TAG, "TALB") == 0)
            printf("Album      : %s\n", info);
        else if (strcmp(TAG, "TYER") == 0)
            printf("Year       : %s\n", info);
        else if (strcmp(TAG, "TCON") == 0)
            printf("Music      : %s\n", info);
        else if (strcmp(TAG, "COMM") == 0)
            printf("Comment    : %s\n", info);

        free(info);
    }

    printf("------------------------------------------\n");
    fclose(fp);
}

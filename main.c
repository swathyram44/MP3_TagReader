#include <stdio.h>
#include <string.h>
#include "mp3_header.h"

int main(int argc, char *argv[])
{
    if (argc == 3 && strcmp(argv[1], "-v") == 0)
    {
        // View tag details
        view_tag(argv[2]);
    }
    else if (argc == 5 && strcmp(argv[1], "-e") == 0)
    {
        // Edit a specific frame
        edit_tag(argv[2], argv[3], argv[4]);
    }
    else if (argc == 1)
    {
        printf("No arguments given. Reading default file: sample.mp3\n");
        view_tag("sample.mp3");
    }
    else
    {
        printf("Usage:\n");
        printf("  ./mp3_tag_reader -v <mp3 filename>\n");
        printf("  ./mp3_tag_reader -e <mp3 filename> <frame> <new_value>\n\n");
        printf("Examples:\n");
        printf("  ./mp3_tag_reader -v sample.mp3\n");
        printf("  ./mp3_tag_reader -e sample.mp3 TIT2 \"New Song Title\"\n");
    }

    return 0;
}

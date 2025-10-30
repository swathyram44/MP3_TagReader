#ifndef MP3_HEADER_H
#define MP3_HEADER_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void view_tag(char *filename);
void edit_tag(char *filename, char *frame, char *new_value);
int convert_BE_to_LE(int size);

#endif



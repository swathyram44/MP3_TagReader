#include "mp3_header.h"

void edit_tag(char *filename, char *frame, char *new_value)
{
    FILE *fp_src = fopen(filename, "rb");
    if (!fp_src)
    {
        printf("❌ Error opening source file: %s\n", filename);
        return;
    }

    FILE *fp_temp = fopen("temp.mp3", "wb+");
    if (!fp_temp)
    {
        printf("❌ Error creating temporary file!\n");
        fclose(fp_src);
        return;
    }

    // Copy ID3 header (first 10 bytes)
    unsigned char header[10];
    if (fread(header, 1, 10, fp_src) != 10)
    {
        printf("❌ Failed to read ID3 header!\n");
        fclose(fp_src);
        fclose(fp_temp);
        return;
    }
    fwrite(header, 1, 10, fp_temp);

    char TAG[5] = {0};
    int size, found = 0;

    while (fread(TAG, 4, 1, fp_src) == 1)
    {
        TAG[4] = '\0';

        // Read frame size
        if (fread(&size, 4, 1, fp_src) != 1)
            break;
        size = convert_BE_to_LE(size);

        if (size <= 0 || size > 100000)
            break;

        unsigned char flags[2];
        if (fread(flags, 1, 2, fp_src) != 2)
            break;

        unsigned char encoding;
        if (fread(&encoding, 1, 1, fp_src) != 1)
            break;

        // Read old content
        char *content = malloc(size);
        if (!content)
        {
            printf("❌ Memory allocation failed!\n");
            break;
        }

        fread(content, 1, size - 1, fp_src);

        if (strcmp(TAG, frame) == 0 && !found)
        {
            found = 1;
            printf("Found frame: %s | Old size: %d bytes\n", TAG, size);

            // Calculate new frame size
            int new_size = strlen(new_value) + 1; 
            printf("New size: %d bytes\n", new_size);

            
            fwrite(TAG, 1, 4, fp_temp);

            int be_new_size = convert_BE_to_LE(new_size);
            fwrite(&be_new_size, 4, 1, fp_temp);
            fwrite(flags, 1, 2, fp_temp);
            fputc(encoding, fp_temp);

            // Write new content
            fwrite(new_value, 1, strlen(new_value), fp_temp);

            printf("✅ Updated %s → %s\n", TAG, new_value);
        }
        else
        {
            
            fwrite(TAG, 1, 4, fp_temp);
            int be_size = convert_BE_to_LE(size);
            fwrite(&be_size, 4, 1, fp_temp);
            fwrite(flags, 1, 2, fp_temp);
            fputc(encoding, fp_temp);
            fwrite(content, 1, size - 1, fp_temp);
        }

        free(content);
    }

    unsigned char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), fp_src)) > 0)
        fwrite(buffer, 1, bytes, fp_temp);

    fclose(fp_src);
    fclose(fp_temp);

    if (found)
    {
        remove(filename);
        rename("temp.mp3", filename);
        printf("✅ Edit complete. %s successfully updated.\n", filename);
    }
    else
    {
        printf("❌ Frame %s not found.\n", frame);
        remove("temp.mp3");
    }
}


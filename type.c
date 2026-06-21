#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"type.h"

/* Function to convert Big Endian value to Little Endian
 * ID3 tags store frame size in Big Endian format.
 */
unsigned int swap_endian(unsigned int value)
{
    return ((value >> 24) & 0x000000FF) |  // Move byte 4 to byte 1
           ((value >> 8)  & 0x0000FF00) |  // Move byte 3 to byte 2
           ((value << 8)  & 0x00FF0000) |  // Move byte 2 to byte 3
           ((value << 24) & 0xFF000000);   // Move byte 1 to byte 4
}

/* Validate whether the input file is an MP3 file */
name validation_mp3_file(char *argv[])
{
    // Check whether filename is provided
    if(argv[2] == NULL)
    {
        printf("Error : no file provided\n");
        return failure;
    }

    // Get length of filename
    int len = strlen(argv[2]);

    // Minimum length should be at least "a.mp3"
    if(len < 5)
    {
        printf("Error : Invalid file type\n");
        return failure;
    }

    // Point to extension part of filename
    char *check = argv[2] + (len - 4);

    // Verify extension is ".mp3"
    if(strcmp(check, ".mp3") != success)
    {
        printf("Error : File must be a .mp3 file\n");
        return failure;
    }

    return success;
}

/* Read a specific MP3 frame tag */
name read_mp3_tag(char *filename, mp3info *tag)
{
    // Open MP3 file in binary read mode
    FILE *file = fopen(filename, "rb");

    if(file == NULL)
    {
        return failure;
    }

    // Skip ID3 header (10 bytes)
    fseek(file, 10, SEEK_SET);

    // Store current frame ID (e.g. TIT2, TPE1)
    char cur_frame_id[5];

    // Store frame size
    unsigned int be_size = 0;

    while(1)
    {
        // Read frame ID (4 bytes)
        if(fread(cur_frame_id, 1, 4, file) != 4)
        {
            fclose(file);
            return failure;
        }

        // Make it a valid string
        cur_frame_id[4] = '\0';

        // Check for padding area (end of frames)
        if(cur_frame_id[0] == 0x00)
        {
            fclose(file);
            return failure;
        }

        // Read frame size
        fread(&be_size, 1, 4, file);

        // Convert frame size to Little Endian
        unsigned int le_size = swap_endian(be_size);

        // Check if current frame matches requested tag
        if(strcmp(cur_frame_id, tag->tag_name) == 0)
        {
            // Skip frame flags + encoding byte
            fseek(file, 3, SEEK_CUR);

            // Actual text size
            tag->data_size = le_size - 1;

            // Allocate memory for tag data
            tag->tag_data = malloc(tag->data_size + 1);

            if(tag->tag_data == NULL)
            {
                fclose(file);
                return failure;
            }

            // Read tag content
            fread(tag->tag_data, 1, tag->data_size, file);

            // Add string terminator
            tag->tag_data[tag->data_size] = '\0';

            fclose(file);
            return success;
        }
        else
        {
            // Skip:
            // 2 bytes flags
            // frame data of size le_size
            fseek(file, 2 + le_size, SEEK_CUR);
        }
    }

    fclose(file);
    return failure;
}
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"type.h"

// Function to edit a specific MP3 ID3 tag
name edit_mp3_tag(char *src_fname, editor *edit)
{
    // Open source MP3 file in read binary mode
    edit->fp = fopen(src_fname, "rb");
    if(edit->fp == NULL)
    {
        printf("Error : Failed to open source file\n");
        return failure;
    }

    // Create temporary file for modified data
    edit->temp = fopen("temp.mp3", "wb");
    if(edit->temp == NULL)
    {
        printf("Error : Failed to open file\n");
        return failure;
    }

    // Read and copy the first 10 bytes (ID3 header)
    char header[10];
    fread(header, 1, 10, edit->fp);
    fwrite(header, 1, 10, edit->temp);

    // Buffer to store current frame ID (e.g., TIT2, TPE1)
    char cur_frame_id[5] = {0};

    // Variable to store frame size
    unsigned int be_size = 0;

    // Traverse all frames
    while(1)
    {
        // Read frame ID (4 bytes)
        if(fread(cur_frame_id, 1, 4, edit->fp) != 4)
        {
            // End of tag reached
            break;
        }

        // Add null terminator for string comparison
        cur_frame_id[4] = '\0';

        // Check for padding area
        if(cur_frame_id[0] == '\0')
        {
            fwrite(cur_frame_id, 1, 4, edit->temp);
            break;
        }

        // Check whether current frame is the one user wants to edit
        if(strcmp(cur_frame_id, edit->frame_tag) == 0)
        {
            // Copy frame ID
            fwrite(cur_frame_id, 1, 4, edit->temp);

            // Read original frame size
            fread(&be_size, 1, 4, edit->fp);

            // Convert big endian size to little endian
            unsigned int original_size_le = swap_endian(be_size);

            // Calculate new frame size (+1 for encoding byte)
            unsigned int new_size_le = strlen(edit->new_data) + 1;

            // Convert new size back to big endian
            unsigned int new_size_be = swap_endian(new_size_le);

            // Write updated frame size
            fwrite(&new_size_be, 1, 4, edit->temp);

            // Read and copy frame flags
            char flag[3];
            fread(flag, 1, 3, edit->fp);
            fwrite(flag, 1, 3, edit->temp);

            // Write new tag data
            fwrite(edit->new_data, 1,
                   strlen(edit->new_data), edit->temp);

            // Skip old frame data in source file
            fseek(edit->fp, original_size_le - 1, SEEK_CUR);
        }
        else
        {
            // Frame is not being edited

            // Copy frame ID
            fwrite(cur_frame_id, 1, 4, edit->temp);

            // Read frame size
            fread(&be_size, 1, 4, edit->fp);

            // Write frame size unchanged
            fwrite(&be_size, 1, 4, edit->temp);

            // Convert size to little endian
            unsigned int size_le = swap_endian(be_size);

            // Read and copy frame flags
            char flag[3];
            fread(flag, 1, 3, edit->fp);
            fwrite(flag, 1, 3, edit->temp);

            // Data size excluding encoding byte
            unsigned int datalen = size_le - 1;

            // Allocate memory for frame data
            char *data = malloc(datalen);

            if(data != NULL)
            {
                // Read frame content
                fread(data, 1, datalen, edit->fp);

                // Write frame content unchanged
                fwrite(data, 1, datalen, edit->temp);

                // Free allocated memory
                free(data);
            }
        }
    }

    // Copy remaining MP3 audio data
    char data[1024];
    int bytes;

    while((bytes = fread(data, 1, 1024, edit->fp)) > 0)
    {
        fwrite(data, 1, bytes, edit->temp);
    }

    // Close files
    fclose(edit->fp);
    fclose(edit->temp);

    // Delete original file
    remove(src_fname);

    // Rename temp file to original filename
    rename("temp.mp3", src_fname);

    return success;
}
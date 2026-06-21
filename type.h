#ifndef TYPE_H
#define TYPE_H
#include <stdio.h>
// Enum used to indicate function status.
typedef enum 
{
    success,
    failure
}name;
// Structure used to store MP3 tag information.
typedef struct
{
    char tag_name[5];           //tag_name  -> Frame ID (e.g., TIT2, TPE1, TALB)
    char *tag_data;             //tag_data  -> Actual tag content
    unsigned int data_size;     //data_size -> Size of tag content
}mp3info;
// Structure used during tag editing.
typedef struct
{
    FILE *fp;                   //Source MP3 file pointer
    FILE *temp;                 //Temporary MP3 file pointer
    char frame_tag[5];          //Frame to be modified
    char *new_data;             //New tag value
}editor;
// Validates whether the given file
name validate_mp3_file(char *argv[]);
//Reads a specific MP3 tag from the file.
name read_mp3_tag(char *filename,mp3info *tag);
//Edits a specific MP3 frame/tag.
name edit_mp3_tag(char *src_frame,editor *edit);
//Converts a 32-bit integer between
//Big Endian and Little Endian format.
unsigned int swap_endian(unsigned int value);
#endif
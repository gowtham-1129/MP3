#include<stdio.h>      // For printf()
#include<string.h>     // For strcmp(), strcpy()
#include"type.h"       // User-defined header file

int main(int argc, char* argv[])
{
    // Check whether at least one command-line argument is given
    if(argc < 2)
    {
        printf("Error : Invalid arguments\n");
    }

    // If user enters "-h", display help menu
    if(strcmp(argv[1], "-h") == 0)
    {
        printf("To view : -v\n");
        printf("To Edit : -e\n");
        printf("To edit title   : -t\n");
        printf("To edit artist  : -T\n");
        printf("To edit album   : -A\n");
        printf("To edit year    : -y\n");
        printf("To edit content : -c\n");
        printf("To edit comment : -C\n");

        return success;
    }

    // Store command-line arguments into local variables
    char *ar1 = argv[1];   // Operation (-v or -e)
    char *ar2 = argv[2];   // MP3 file name
    char *ar3 = argv[3];   // Tag option
    char *ar4 = argv[4];   // New tag data

    // Check whether user selected View operation
    if(strcmp(ar1, "-v") == 0)
    {
        // Frame IDs used in ID3 tags
        const char *frame_id[6] =
        {
            "TIT2", // Title
            "TPE1", // Artist
            "TALB", // Album
            "TYER", // Year
            "TCON", // Content/Genre
            "COMM"  // Comment
        };

        // Labels to display on screen
        const char *labels[6] =
        {
            "Title",
            "Artist",
            "Album",
            "Year",
            "Content",
            "Comment"
        };

        mp3info tag;

        // Read all six tags one by one
        for(int i = 0; i < 6; i++)
        {
            // Copy current frame ID into structure
            strcpy(tag.tag_name, frame_id[i]);

            // Read corresponding tag
            if(read_mp3_tag(ar2, &tag) == success)
            {
                // Display tag data
                printf("%-10s : %s\n",
                       labels[i],
                       tag.tag_data);
            }
            else
            {
                // Display if tag not found
                printf("%-10s [%s] : Not found\n",
                       labels[i],
                       tag.tag_name);
            }
        }
    }

    // Check whether user selected Edit operation
    else if(strcmp(ar1, "-e") == 0)
    {
        // Verify all required arguments exist
        if(argc < 5)
        {
            printf("Error : Missing arguments\n");
            return failure;
        }

        // Initialize editor structure
        editor edit = {0};

        // Store new value to be updated
        edit.new_data = ar4;

        // Map command-line option to frame ID

        if(strcmp(ar3, "-t") == 0)
        {
            strcpy(edit.frame_tag, "TIT2");
        }
        else if(strcmp(ar3, "-T") == 0)
        {
            strcpy(edit.frame_tag, "TPE1");
        }
        else if(strcmp(ar3, "-A") == 0)
        {
            strcpy(edit.frame_tag, "TALB");
        }
        else if(strcmp(ar3, "-y") == 0)
        {
            strcpy(edit.frame_tag, "TYER");
        }
        else if(strcmp(ar3, "-c") == 0)
        {
            strcpy(edit.frame_tag, "TCON");
        }
        else if(strcmp(ar3, "-C") == 0)
        {
            strcpy(edit.frame_tag, "COMM");
        }
        else
        {
            // Invalid edit option
            printf("Error : Invalid option '%s'. Use -h for help\n",
                   ar3);
            return failure;
        }

        // Start editing process
        printf("Info : Editing tag %s started...\n",
               edit.frame_tag);

        // Call edit function
        if(edit_mp3_tag(ar2, &edit) == success)
        {
            printf("Info : saved successfully\n");
        }
        else
        {
            printf("Error : Editing failed\n");
            return failure;
        }
    }
    else
    {
        // Invalid command entered
        printf("Error : Invalid arguments\n");
        printf(" -v : To view mp3 tags\n");
        printf(" -e : To edit mp3 tags\n");
        printf(" -h : To show the options\n");

        return failure;
    }

    return 0;
}
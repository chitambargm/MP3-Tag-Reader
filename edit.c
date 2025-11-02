#include "header.h"

void edit(char *file_name, char *ch, char *str, struct song *S)
{
    char tag[5]; // To store the tag ID (e.g., "TIT2")

    // Open the original MP3 file in read mode
    FILE *sample_fptr = fopen(file_name, "r");
    if (sample_fptr == NULL)
    {
        printf("File is not present\n");
        return;
    }

    // Determine the tag based on the user option
    if (strcmp(ch, "-t") == 0)
    {
        printf("Title is selected:\n");
        strcpy(tag, "TIT2");
    }
    else if (strcmp(ch, "-A") == 0)
    {
        printf("Album is selected:\n");
        strcpy(tag, "TALB");
    }
    else if (strcmp(ch, "-a") == 0)
    {
        printf("Artist is selected:\n");
        strcpy(tag, "TPE1");
    }
    else if (strcmp(ch, "-y") == 0)
    {
        printf("Year is selected:\n");
        strcpy(tag, "TYER");
    }
    else if (strcmp(ch, "-C") == 0)
    {
        printf("Genre is selected:\n");
        strcpy(tag, "TCON");
    }
    else if (strcmp(ch, "-c") == 0)
    {
        printf("Content is selected:\n");
        strcpy(tag, "COMM");
    }
    else
    {
        printf("Invalid tag option!\n");
        printf("\t 1.Title -> '-t'\t 2.Album -> '-A'\t 3.Artist -> '-a'\t 4.Year -> '-y'\t 5.Comment -> '-C'\t 6.Content -> '-c'\n");
        fclose(sample_fptr);
        return;
    }

    // Create a temporary file to write the edited content
    FILE *temp_fptr = fopen("temp.mp3", "w");
    if (temp_fptr == NULL)
    {
        printf("Error creating temporary file\n");
        fclose(sample_fptr);
        return;
    }

    // Copy the 10-byte ID3v2 header from original to temp
    char header[10];
    fread(header, 10, 1, sample_fptr);
    fwrite(header, 10, 1, temp_fptr);

    int i = 0;
    // Loop through the first 6 ID3 tag frames
    while (i < 6)
    {
        read_tag(S, sample_fptr);       // Read 4-byte tag
        read_size(S, sample_fptr);      // Read 4-byte size (big-endian)
        fread(S->flag, 3, 1, sample_fptr); // Read 3-byte flag
        read_data(S, sample_fptr);      // Read actual data based on size

        // If this is the tag to be edited
        if (strcmp(tag, S->tag) == 0)
        {
            fwrite(S->tag, 4, 1, temp_fptr); // Write tag name

            int size = strlen(str) + 1;      // New size (with null terminator)
            int temp_size = size;            // Store original size for writing
            convert(&size);                  // Convert to big-endian
            fwrite(&size, 4, 1, temp_fptr);  // Write size
            fwrite(S->flag, 3, 1, temp_fptr); // Write flags
            fwrite(str, temp_size - 1, 1, temp_fptr); // Write new data

            printf("\n=== Edited Successfully ===\n");
        }
        else
        {
            // Write the original tag and data as is
            fwrite(S->tag, 4, 1, temp_fptr);
            int temp_size = S->size;         // Store original size
            convert(&S->size);               // Convert to big-endian
            fwrite(&S->size, 4, 1, temp_fptr);
            fwrite(S->flag, 3, 1, temp_fptr);
            fwrite(S->data, temp_size - 1, 1, temp_fptr); // Write original data
        }
        i++;
    }

    // Copy the remaining MP3 data (audio content)
    char buffer[1000];
    int res;
    while ((res = fread(buffer, 1, sizeof(buffer), sample_fptr)) > 0)
    {
        fwrite(buffer, res, 1, temp_fptr);
    }

    // Close both files
    fclose(sample_fptr);
    fclose(temp_fptr);

    // Replace original file with the edited temp file
    remove(file_name);
    rename("temp.mp3", file_name);
}

#include "header.h"

// Read 4-byte tag name (e.g., TIT2, TALB) and null-terminate it
void read_tag(struct song *S, FILE *fptr)
{
    fread(S->tag, 4, 1, fptr);
    S->tag[4] = '\0'; // Null-terminate
}

// Read 4-byte size and convert it from big-endian to little-endian
void read_size(struct song *S, FILE *fptr)
{
    fread(&S->size, 4, 1, fptr);
    convert(&(S->size)); // Convert to little-endian
}

// Convert 4-byte integer between big-endian ↔ little-endian
void convert(int *size)
{
    char *ch = (char *)size;
    for (int i = 0; i < 2; i++) // Swap bytes
    {
        char temp = ch[i];
        ch[i] = ch[3 - i];
        ch[3 - i] = temp;
    }
}

// Read actual tag data (excluding 1 byte for encoding type) and null-terminate it
void read_data(struct song *S, FILE *fptr)
{
    fread(S->data, S->size - 1, 1, fptr); // Skip 1st byte (text encoding info)
    S->data[S->size - 1] = '\0'; // Null-terminate
}


void view(char *file_name, struct song *S)
{
    FILE *fptr = fopen(file_name, "r");
    if (fptr == NULL)
    {
        printf("File is not present\n");
        return;
    }

    printf("\n-------------------------------------------------------------\n");
    printf(" MP3 TAG READER AND EDITOR - ID3v2.3\n");
    printf("-------------------------------------------------------------\n");

    fseek(fptr, 10, SEEK_SET);
    int i = 0;

    while (i < 6)
    {
        read_tag(S, fptr);

        char label[10] = "Unknown";

        if (strcmp(S->tag, "TIT2") == 0)
        {
            strcpy(label, "Title");
        }
        else if (strcmp(S->tag, "TALB") == 0)
        {
            strcpy(label, "Album");
        }
        else if (strcmp(S->tag, "TPE1") == 0)
        {
            strcpy(label, "Artist");
        }
        else if (strcmp(S->tag, "TYER") == 0)
        {
            strcpy(label, "Year");
        }
        else if (strcmp(S->tag, "TCON") == 0)
        {
            strcpy(label, "Genre");
        }
        else if (strcmp(S->tag, "COMM") == 0)
        {
            strcpy(label, "Content");
        }

        read_size(S, fptr);
        fseek(fptr, 3, SEEK_CUR); // Skip flags
        read_data(S, fptr);

        printf("| %-8s | %-45s |\n", label, S->data);

        i++;
    }

    printf("-------------------------------------------------------------\n");

    fclose(fptr);
}

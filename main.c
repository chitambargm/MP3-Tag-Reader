/*  Chitambar.G.M
    25008_020
    Description-  This project is an MP3 Tag Reader and Editor built in C that works with the ID3v2.3 metadata standard.
    It allows users to view and modify information embedded in MP3 files, such as Title, Album, Artist, Year, Genre, and Comment.
    The program supports three main operations:
    View (-v) – Reads and displays the first six ID3 tags in a neatly formatted table.
    Edit (-e) – Updates a specific tag with a new value while preserving the rest of the file content. 
                Changes are first written to a temporary file, which then replaces the original.
    Help (-h) – Displays usage instructions and available tag options.
    It uses binary file handling to read and write MP3 data, performs endianness conversion for tag sizes, and validates command-line arguments to ensure correct usage. 
    This tool provides a simple, command-line way to inspect and manage MP3 metadata without affecting the audio content.*/

#include "header.h"

// Validate arguments for view option
int validation_view(int argc, char *argv[])
{
    if (argc == 3) // ./a.out -v file.mp3
    {
        if (strstr(argv[2], ".mp3")) // Check if filename ends with .mp3
        {
            printf("The file is in mp3 format\n");
            return 0; // Valid
        }
        else
        {
            printf("Please upload the file in mp3 format\n");
            return 1;
        }
    }
    else
    {
        printf("Error: 3 arguments required for view: ./a.out -v <filename.mp3>\n");
        return 1;
    }
}

// Validate arguments for edit option
int validation_edit(int argc, char *argv[])
{
    if (argc == 5) // ./a.out -e file.mp3 -t "new title"
    {
        if (strstr(argv[2], ".mp3")) // Check if filename ends with .mp3
        {
            printf("The file is in mp3 format\n");
            return 0; // Valid
        }
        else
        {
            printf("Please upload the file in mp3 format\n");
            return 1;
        }
    }
    else
    {
        printf("Error: 5 arguments required for edit: ./a.out -e <file.mp3> <tag> <new_value>\n");
        return 1;
    }
}

// Validate help option
int validation_help(int argc, char *argv[])
{
    if (argc == 2) // ./a.out -h
    {
        printf("....Help....\n");
        return 0;
    }
    return 1;
}

// Main function to handle command-line arguments
int main(int argc, char *argv[])
{
    struct song S;

    if (argc >= 3)
    {
        // View operation
        if (strcmp(argv[1], "-v") == 0)
        {
            if (validation_view(argc, argv) == 0)
            {
                printf("View option is selected\n");
                view(argv[2], &S);
            }
        }
        // Edit operation
        else if (strcmp(argv[1], "-e") == 0)
        {
            if (validation_edit(argc, argv) == 0)
            {
                printf("Edit option is selected\n");
                edit(argv[2], argv[3], argv[4], &S);
            }
        }
        else
        {
            printf("Invalid option provided\n");
            printf("Usage:\n");
            printf("  ./a.out -v <file.mp3>\n");
            printf("  ./a.out -e <file.mp3> <tag> <new_value>\n");
            printf("  ./a.out -h\n");
        }
    }
    else if (argc == 2)
    {
        // Help operation
        if (strcmp(argv[1], "-h") == 0)
        {
            if (validation_help(argc, argv) == 0)
            {
                printf("Help option is selected\n");
                help(argv[0]); // Pass program name to help()
            }
        }
        else
        {
            printf("Invalid argument.\n");
            printf("Hints:\n  View: '-v'\n  Edit: '-e'\n  Help: '-h'\n");
        }
    }
    else
    {
        printf("Error: Not enough arguments.\n");
        printf("Usage:\n");
        printf("  ./a.out -v <file.mp3>\n");
        printf("  ./a.out -e <file.mp3> <tag> <new_value>\n");
        printf("  ./a.out -h\n");
    }

    return 0;
}

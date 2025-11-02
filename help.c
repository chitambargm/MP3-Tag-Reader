#include "header.h"

/*
 * Function: help
 * --------------------
 * Displays usage instructions and tag options for the MP3 Tag Editor.
 * 
 * Parameters:
 *  - argv: The program name passed from main (usually argv[0])
 */
void help(char *argv)
{
    printf("\n=== MP3 Tag Editor Help ===\n");

    // Display usage instructions
    printf("\nUsage:\n");
    printf("  View Tags : %s -v <filename.mp3>\n", argv);
    printf("  Edit Tags : %s -e <filename.mp3> <tag_option> <new_value>\n", argv);

    // Display available tag options
    printf("\nTag Options:\n");
    printf("  -t : Title\n");
    printf("  -A : Album\n");
    printf("  -a : Artist\n");
    printf("  -y : Year\n");
    printf("  -C : Genre\n");
    printf("  -c : Comment\n");
}

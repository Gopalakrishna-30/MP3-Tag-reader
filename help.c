#include "mp3.h"  // Includes header file with function declarations and color macros

void print_help_display(void) // Function to display help menu and usage instructions
{
    printf(PURPLE"============================================================\n"RESET);     // Print top border line in purple color
    printf(YELLOW"                  MP3 TAG READER | HELP EDITOR MENU              \n"RESET);  // Print help menu title in yellow
    printf(PURPLE"============================================================\n"RESET);       // Print another border line
    printf(GREEN"\n USAGE: \n"RESET);                  // Print usage heading in green color
    printf("  Help : ./a.out  -h or ./a.out --h\n");    // Show command to display help menu
    printf("  View : ./a.out  -v <file.mp3> \n");       // Show command to view MP3 tags
    printf("  Edit : ./a.out  -e <file.mp3> <option> <new_value>\n\n"); // Show command to edit MP3 tags

    printf(GREEN " Tags Edit options\n" RESET);  // Print section heading for edit option
    printf("  -t  Title   (TIT2)\n");            // Option to edit title tag
    printf("  -a  Artist  (TPE1)\n");            // Option to edit artist tag
    printf("  -A  Album   (TALB)\n");            // Option to edit album tag
    printf("  -y  Year    (TYER)\n");            // Option to edit year tag
    printf("  -g  Genre(content) (TCON)\n");     // Option to edit comment tag
    printf("  -c  Comment (COMM)\n");

    printf(PURPLE"=============================================================\n"RESET); // Print bottom border line
}
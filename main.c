#include "mp3.h"   // Include header file containing function declarations and color macros

int main(int argc ,char *argv[])   // Main function where program execution starts
{
    printf(PURPLE"\n 🎵 MP3 TAG READER 🎵 \n"RESET);   // Print program title in purple color
    /* CSAE 1 : NO ARGUEMENTS */
    if(argc < 2)  // Check if user entered fewer than required arguments
    {
        printf(RED" ERROR(❌) : Invalid Arguements !\n"RESET YELLOW" Please Refer 🔍 Menu and use it\n"RESET);   // Print error message
        print_help_display();    // Show help menu to guide the user
        return 0;                // Exit program
    }

    /* CASE 2 : HELP OPTION MENU*/
    if(strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--h") == 0)  // Check if user selected help option
    {
        print_help_display();  // Display help menu
    }

    /* CASE 3 : VIEW MP3 TAGS */
    else if (strcmp(argv[1], "-v") == 0)  // Check if user selected view option
    {
        if (argc == 3)                    // If user wants to view all tags
        {
            // Show all tags
            view_mp3_tag(argv[2]);       // Call function to display all MP3 tags
        }
        else if (argc == 4)              // If user wants to view a single tag
        {
            // Show single tag
            view_single_tag(argv[2], argv[3]);  // Call function to display selected tag
        }
        else   // If arguments are incorrect
        {
            printf(RED" ERROR: Invalid Arguments!\n"RESET); // print error Message
            print_help_display();                           // show help menu
        }

        return 0;  // Exit program after the view operation
    }

    /* CASE 4 : EDUT MP3 TAGS */
    else if(strcmp(argv[1], "-e") == 0)  // Check if user selected edit option
    {
        if(argc != 5)                   // Verify correct number of arguments for editing
        {
            printf(RED" ERROR(❌) Invalid Arguements !\n"RESET YELLOW" Please Refer 🔍 Menu and use it\n" RESET); // print Error Message
            print_help_display(); // Show help menu
            return 0;             // Exit program
        }
        else{
            edit_mp3_tag(argc, argv);   // Call function to edit MP3 tag
            return 0;                   // Exit program after editing
        } 
    }
    
    /* CASE 5 : Invalid Option */
    else
    {
        printf(RED"\nERROR(❌) Invalid Arguements !\n"RESET YELLOW"\nPlease Refer 🔍 Menu and use it\n\n" RESET); // print Error Message
        print_help_display();  // Show help menu
        return 0;              // Exit program
    }
    return 0;
}
#include "mp3.h"  // Include header file with function declarations and color macros

// Function to view and display all MP3 tag information
void view_mp3_tag(char *filename)
{
    FILE *fptr = fopen(filename, "r");   // open the MP3 file in read mode
    int comment_found = 0;               // variable to check whether comment tag is found or not

    if(fptr == NULL)                    // checks if file opening failed
    {
        printf(RED"ERROR : ⚠️  Unable to open file: %s\n"RESET,filename); // Error message
        return;  // Exit function if file cannot be opened
    }
    

    /* Step 1 : Read and verify ID3 tag header */
    char tag[3];                     // Array to Store first 3 bytes of file(ID3 identifier)
    fread(tag, 1, 3,fptr);           // Reads first 3 bytes from file
    if(strncmp(tag, "ID3",3) != 0)   // Checks if file is a valid ID3 MP3 file
    {
        printf(RED"ERROR : ❌ Not Valid ID3 File\n"RESET); // Error Message
        fclose(fptr);        // close file before exiting
        return;              // exit the function
    }

    /* Step 2 : Check ID3 Version */
    unsigned char version[2];       // Array to Stores ID3 versions bytes
    fread(version, 1, 2, fptr);     // Read version information fro file

    if(version[0] != 3)             // chack and supports only ID3v2.3 version
    {
        printf(RED "ERROR: ❌ Unsupported ID3 version\n\n" RESET); // Error Message
        fclose(fptr);    // close file before exiting
        return;          // exit the function
    }

    printf(YELLOW"\n========== MP3 TAG INFORMATION ==========\n"RESET); // print heading
    printf(WHITE"File   : %s\n" RESET, filename); // print file name
    /* step 3 : Skip the 10 bytes ID3 header */
    fseek(fptr, 10, SEEK_SET);    // Moves file pointer after header

    /* Step 4 : Read frames one by one in a loop  */

     while (1)  // to run loop to read frames one by one
    {
        char frame_id[5] = {0};   // Array to stores frames ID (like TIT2,TPE1,etc..)

        /* stop loop if frame ID cannot be read */
        if (fread(frame_id, 1, 4, fptr) != 4)  // try to read frame ID
            break;                             // Exit loop if frame ID cannot be read

        unsigned char size_bytes[4];   // Array to stores frame size bytes
        fread(size_bytes, 1, 4, fptr); // Read frame size from file

        // convert size bytes into integer frame size
        int frame_size =
            (size_bytes[0] << 24) |   // Shift first byte to correct position
            (size_bytes[1] << 16) |   // Shift second byte
            (size_bytes[2] << 8) |    // Shift third byte
            size_bytes[3];            // Add fourth byte

        fseek(fptr, 2, SEEK_CUR); // skip 2 bytes of frame flags

        /* Stop if frame size is invalid  */
        if (frame_size <= 0)  // check if frame size is invalid
            break;            // exit llop if invalid frame size

        char *data = malloc(frame_size + 1);  // Allocate memory for frame data
        fread(data, 1, frame_size, fptr);     // REad frame data
        data[frame_size] = '\0';              // Add null terminator
        
        if (strcmp(frame_id, "TIT2") == 0)                  // Check if frame is title
            printf(WHITE "Title  : %s\n" RESET, data + 1);  // print title tag

        else if (strcmp(frame_id, "TPE1") == 0)             // Check if frame is artist
            printf(WHITE "Artist : %s\n" RESET, data + 1);  // print artist tag

        else if (strcmp(frame_id, "TALB") == 0)               // Check if frame is album
            printf(WHITE "Album  : %s\n" RESET, data + 1);   // print album tag

        else if (strcmp(frame_id, "TYER") == 0)             // Check if frame is year
            printf(WHITE "Year   : %s\n" RESET, data + 1);  // print year tag

        else if (strcmp(frame_id, "TCON") == 0)              // Check if frame is genre
            printf(WHITE "Genre  : %s\n" RESET, data + 1);   // print genre tag

        else if (strcmp(frame_id, "COMM") == 0)             // Check if frame is comment
        {
            if (strlen(data + 4) == 0)   // Check if comment is empty
                printf(WHITE "Comment : <Empty>\n\n" RESET); // print comment tag
            else    // if comment exists
                printf(WHITE "Comment : %s\n\n" RESET, data + 4); // print comment tag

            comment_found = 1;  // Mark comment as found
        }

        free(data);            // free allocated memory
    }

    fclose(fptr);             // close file after reading
}

 // Function to display only one selected MP3 tag
void view_single_tag(char *filename, char *option)
{
    FILE *fptr = fopen(filename, "r");  // open the MP3 file in read mode
    if (!fptr)                          // check if file opening failed
    {
        printf(RED "ERROR: ❌ Unable to open file\n" RESET); // Error message
        return;  // exit function if file cannot be opened
    }

    char tag[3];             // Array to store first 3 bytes (ID3 header)
    fread(tag, 1, 3, fptr);  // Read first 3 bytes from file

    if (strncmp(tag, "ID3", 3) != 0)  // Check if file is a valid ID3 MP3 file
    {
        printf(RED "ERROR: ❌ Not a valid ID3 file\n" RESET); // Error message
        fclose(fptr);  // clpse file before exiting
        return;        // exit function
    }

    char target_frame[5] = {0};    // Store the frame ID we want to search (like TIT2, TPE1)

    if (strcmp(option, "-t") == 0)      // if user selected title option       
        strcpy(target_frame, "TIT2");   // copy title frame ID

    else if (strcmp(option, "-a") == 0)     // if user selected artist option 
        strcpy(target_frame, "TPE1");       // copy artist frame ID

    else if (strcmp(option, "-A") == 0) // if user selected album option 
        strcpy(target_frame, "TALB");   // copy album frame ID

    else if (strcmp(option, "-y") == 0)     // if user selected year option 
        strcpy(target_frame, "TYER");       // copy year frame ID

    else if (strcmp(option, "-g") == 0)  // if user selected genre option 
        strcpy(target_frame, "TCON");    // copy genre frame ID

    else if (strcmp(option, "-c") == 0)     // if user selected comment option 
        strcpy(target_frame, "COMM");       // copy comment frame ID
    else         // if option is invalid
    {
        printf(RED "ERROR: ❌ Invalid option\n" RESET);  // Error Message
        fclose(fptr);  // close file
        return;        // exit function
    }

    fseek(fptr, 10, SEEK_SET); // Skip the 10-byte ID3 header and move to frame 

    while (1)   // loop to read frames continuously
    {
        char frame_id[5] = {0};   // store current frame ID

        if (fread(frame_id, 1, 4, fptr) != 4) // try to read frame ID
            break;                            // exit loop if frame 

        unsigned char size_bytes[4];     // Store frame size bytes
        fread(size_bytes, 1, 4, fptr);   // read frame size

        int frame_size =             // convert 4 bytes into integer size
            (size_bytes[0] << 24) |  // Shift first byte
            (size_bytes[1] << 16) |  // Shift Second byte
            (size_bytes[2] << 8) |   // Shift third byte
            size_bytes[3];           // Add last byte

        fseek(fptr, 2, SEEK_CUR);   // Skip 2 bytes of frame flags

        if (frame_size <= 0)       // Check if frame size is invalid
            break;                 // exit loop if invalid

        char *data = malloc(frame_size + 1);  // Allocate memory for frame data
        fread(data, 1, frame_size, fptr);     // Read frame data into memory
        data[frame_size] = '\0';              // Add null character to make it a string

        if (strcmp(frame_id, target_frame) == 0)  // Check if this is the required frame
        {
            // ✅ PRINT CORRECT TAG NAME
            if (strcmp(frame_id, "TIT2") == 0)                 // if frame is titlte 
                printf(GREEN "Title  : %s\n" RESET, data + 1); // print title tag

            else if (strcmp(frame_id, "TPE1") == 0)            // if frame is artist
                printf(GREEN "Artist : %s\n" RESET, data + 1); // print artist tag

            else if (strcmp(frame_id, "TALB") == 0)             // if frame is album
                printf(GREEN "Album  : %s\n" RESET, data + 1); // print album atg

            else if (strcmp(frame_id, "TYER") == 0)            // if frame is year
                printf(GREEN "Year   : %s\n" RESET, data + 1); // print year tag

            else if (strcmp(frame_id, "TCON") == 0)             // if frame is genre
                printf(GREEN "Genre  : %s\n" RESET, data + 1); // print genre tag

            else if (strcmp(frame_id, "COMM") == 0)             // if frame is comment
                printf(GREEN "Comment: %s\n" RESET, data + 4); // print comment tag

            free(data);     // free allocated memory
            fclose(fptr);   // close file 
            return;         // Exit after printing tag
        }

        free(data);  // free memory if frame is not matched
    }

    printf(RED "ERROR: ❌ Tag not found\n" RESET); //Error Message
    fclose(fptr); // close file
}

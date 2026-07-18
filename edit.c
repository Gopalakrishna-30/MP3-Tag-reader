#include "mp3.h"  // Include header file with declarations and color macros

void edit_mp3_tag(int argc, char *argv[])  // Function to edit a specific MP3 tag
{
    char *filename = argv[2];    // Get MP3 filename from command-line arguments
    char *option = argv[3];      // Get tag option to edit (like -t, -a, etc.)
    char *new_text = argv[4];    // Get new text value for the tag

    FILE *fptr = fopen(filename, "r+"); // open file in read / write mode
    if (!fptr)                          // Check if file opening failed
    {
        printf(RED "ERROR: ❌ Unable to open file\n\n" RESET);  // Print error message
        return;  // exit function
    }

    char tag[3];             // Array to store first 3 bytes (ID3 header)
    fread(tag, 1, 3, fptr);  // Read ID3 header

    if (strncmp(tag, "ID3", 3) != 0)   // Check if file is valid MP3 with ID3 tag
    {
        printf(RED "ERROR: ❌ Not a valid ID3 file\n\n" RESET);  // Print error message
        fclose(fptr);    // close file
        return;          // exit function
    }

    fseek(fptr, 10, SEEK_SET);     // Skip 10-byte ID3 header and move to frames

    char target_frame[5] = {0};    // Store frame ID to edit

    if (strcmp(option, "-t") == 0)       // If option is title
        strcpy(target_frame, "TIT2");    // Set target frame as title

    else if (strcmp(option, "-a") == 0)   // If option is artist
        strcpy(target_frame, "TPE1");     // Set target frame as artist

    else if (strcmp(option, "-A") == 0)   // If option is album
        strcpy(target_frame, "TALB");     // Set target frame as album

    else if (strcmp(option, "-y") == 0)   // If option is year
        strcpy(target_frame, "TYER");     // Set target frame as year

    else if (strcmp(option, "-g") == 0)   // If option is genre
        strcpy(target_frame, "TCON");     // Set target frame as genre

    else if (strcmp(option, "-c") == 0)   // If option is comment
        strcpy(target_frame, "COMM");     // Set target frame as comment
    else
    {
        printf(RED "ERROR: ❌ Invalid edit option\n\n" RESET);  // Print error message
        fclose(fptr);    // close file
        return;          // exit function
    }

    while (1)     // Loop to search for the target frame
    {
        char frame_id[5] = {0};                   // Store current frame ID
        if (fread(frame_id, 1, 4, fptr) != 4)     // Read frame ID
            break;                                // Exit loop if cannot read

        unsigned char size_bytes[4];  // Array toStore frame size bytes
        fread(size_bytes, 1, 4, fptr); //Read frame size

        int frame_size =     // Convert size bytes to integer
            (size_bytes[0] << 24) | //Shift first byte
            (size_bytes[1] << 16) | // Shift second byte
            (size_bytes[2] << 8) |  // Shift third byte
            size_bytes[3];          // Add last byte

        fseek(fptr, 2, SEEK_CUR);   // Skip frame flags

        if (strcmp(frame_id, target_frame) == 0)  // Check if this is target frame
        {
            long pos = ftell(fptr);  // Get current file pointer position

            if (strcmp(target_frame, "COMM") == 0)   // Special case for comment tag
                fseek(fptr, pos + 4, SEEK_SET);      // Skip encoding and language bytes
            else
                fseek(fptr, pos + 1, SEEK_SET); // Skip encoding byte

            int new_len = strlen(new_text); // get length of new tag text
            if (new_len > frame_size - 1)  // Check if new text is too long
                new_len = frame_size - 1;  // Limit text size to frame size

            fwrite(new_text, 1, new_len, fptr);        // wite new text into file

            int remaining = frame_size - 1 - new_len; // calculate remaining space
            for (int i = 0; i < remaining; i++)      // Fill remaining bytes with null
                fputc('\0', fptr); 

            printf(GREEN "\nSUCCESS: ✅ Tag updated successfully\n\n" RESET);  // Print success message

            fclose(fptr);             // close file after editing
            view_mp3_tag(filename);  // Display updated tag information
            return;                 // Exit function
        }
        else  // if frame does not matched
        {
            fseek(fptr, frame_size, SEEK_CUR); // skip to next frame
        }
    }

    printf(RED "ERROR: ❌ Frame not found\n\n" RESET);  // Print error message
    fclose(fptr);  // close file
}
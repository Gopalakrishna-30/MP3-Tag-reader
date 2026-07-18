/*
Name : T.Gopalakrishna
Batch_no : 25031C_216
Date : 08-20-206

PROJECT DESCRIPTION:

Project Tilte : 🎵 MP3 Tag Reader and Editor 🎵

Project Overview :  The MP3 Tag Reader and Editor is a command-line based application developed in the C programming language that allows users to view and modify metadata tags of MP3 files. 
                    These metadata tags include information such as Title, Artist, Album, Year, Genre, and Comment stored in the ID3 format.
                    The project reads MP3 file headers, extracts tag information, and allows editing of selected tags without damaging the audio content of the file.
                    
Obejective of the Project :  The main objective of this project is to:
                            ----> Understand file handling in C
                            ----> Learn binary file processing
                            ----> Work with ID3 tag structures
                            ----> Implement command-line argument parsing
                            ----> Practice dynamic memory management
                            ----> Build a real-world utility application
                            
Key Features    : 
                ----> View all MP3 metadata tags
                ----> View a single selected tag
                ----> Edit specific tag values
                ----> Validate MP3 file format
                ----> Error handling for invalid inputs
                ----> User-friendly help menu
                ----> Colorful terminal output
                            
Technologies Used :
                ----> Programming Language: C
                ---->Concepts Used:
                        File handling (fopen, fread, fwrite)
                        Dynamic memory allocation
                        String manipulation
                        Command-line arguments
                        Pointer operations
                        ID3 tag parsing 
                                
How the Project works ?
                        The program first checks whether the file is a valid MP3 file by verifying the ID3 header. 
                        It then reads metadata frames sequentially. Each frame contains a tag identifier and its corresponding data.
                        When editing, the program locates the target frame and replaces the old tag value with the new value provided by the user.
                        The application supports options for viewing all tags, viewing a single tag, and editing tags using command-line commands.    
Conclusion :    
                In this project, we developed an MP3 Tag Reader and Editor using the C programming language. 
                Through this project, we learned how to read and edit MP3 metadata using file handling and memory management concepts.
                It improved our understanding of binary file processing and gave us practical experience in building a useful command-line application.

Sample Commands :   --> Display help menu (./a.out -h)
                    --> Display all tags  (./a.out -v sample.mp3)
                    --> Display only title (./a.out -v sample.mp3 -t)
                    --> Edit the year tag (./a.out -e sample.mp3 -y 2025)
 */



#ifndef MP3_H
#define MP3_H

#include <stdio.h>      // Includes Standard input / output functions
#include <stdlib.h>    // Include Memory allocation and utility Functions
#include <string.h>   // Includes String Handling Functions

// Color codes used to print colored text in terminal output
#define RED "\033[1;31m"         // Red color for Error Messages
#define GREEN "\033[1;38;5;46m"  // Green color for success messages
#define YELLOW "\033[1;33m"      // yellow color for headings and warnings
#define PURPLE "\033[1;35m"      // purple color for title display
#define WHITE "\033[1;37m"       // white color for normal test
#define RESET "\033[0m"          // Reset text color back to to default

// Function Prototypes or Declerations used in mp3 tag reader

void view_mp3_tag(char *filename);                   // Function to Display all MP3 tag information from a file
void edit_mp3_tag(int argc ,char *argv[]);           // Function to edit a specific MP3 tag based on command-line arguments
void print_help_display(void);                       // Function to Diplay Menu and usage instructions
void view_single_tag(char *filename, char *option);  //Function to Display only one one Selected MP3 tag (title,artist,year, etc..)

#endif
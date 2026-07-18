# MP3-Tag-reader and editor using C
🎵 MP3 Tag Reader & Editor using C
Overview :
The MP3 Tag Reader & Editor is a command-line application developed in C that allows users to view and edit ID3v2 metadata of MP3 files without modifying the original audio content. The project demonstrates binary file handling, structured metadata parsing, and file pointer manipulation in C.

Features:
View MP3 metadata
Title
Artist
Album
Year
Genre
Comment
Edit individual metadata fields
Preserve original audio data during editing
Command-line interface
Robust error handling for invalid files and inputs

Technologies Used:
C Programming
Linux
GCC Compiler
Binary File Handling
File Pointer Manipulation
Command-Line Arguments
ID3v2 Metadata Parsing
📂 Project Structure
MP3_Tag_Reader_Editor/
│── main.c
│── view.c
│── edit.c
│── common.c
│── *.h
│── Makefile
│── sample.mp3
└── README.md

The file names may vary depending on your implementation.
How It Works :
Read Operation
Opens the MP3 file in binary mode.
Validates the ID3v2 header.
Reads each metadata frame.
Displays the metadata information.
Edit Operation
Parses the ID3v2 metadata frames.
Locates the selected tag.
Updates only the required metadata field.
Copies the remaining metadata and audio data unchanged.
Generates the updated MP3 file while preserving audio integrity.

Key Challenges: 
Updating ID3v2 metadata while preserving the original MP3 audio content.
Parsing variable-length metadata frames using binary file operations and precise file pointer manipulation.

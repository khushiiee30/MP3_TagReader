#ifndef MP3_HEADER_H
#define MP3_HEADER_H

#include <stdio.h>  // Standard library for file operations (fopen, fread, etc.)
#include <string.h> // Standard library for handling text (strcmp, strcpy)

// Constant numbers used to identify the user's choice
#define VIEW 	1
#define EDIT 	2

// The standard ID3v2 header is always 10 bytes long
#define HEADER_SIZE 10

// A Structure to keep all file-related information in one place
struct MP3
{
    char *mp3_filename;  // Stores the name of the file (e.g., "song.mp3")
    FILE *org_mp3_fptr;  // A pointer to the original file we are reading
    FILE *dup_mp3_fptr;  // A pointer to a temporary/new file (used during editing)
};

/* --- Function Prototypes (The 'Menu' of what this program can do) --- */

// Checks if the user typed the right commands in the terminal
int validate_cla(int argc, char *argv[], struct MP3 *mp3);

// Displays the MP3 tags on the screen
void view(struct MP3 *mp3, int argc, char *argv[]);

// Changes the MP3 tags inside the file
void edit(struct MP3 *mp3, int argc, char *argv[]);

// Flips the order of bytes so the computer reads the tag size correctly
void toggle_endianess(struct MP3 *mp3, int *size);

// Reads and prints the actual text (Title/Artist) for a specific tag
void print_tag_data(FILE *fp, int size);

// Converts 4-letter codes (like TIT2) into human words (like Title)
void tag_to_name(char *);

#endif
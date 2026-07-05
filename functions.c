#include "mp3_header.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

// This function checks if the user typed the command correctly in the terminal
int validate_cla(int argc, char *argv[], struct MP3 *mp3)
{
    // If the user just typed the program name without any instructions
    if( argc == 1 )
    {
		printf("------------------------------------------------------------------------------\n");
		printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
		printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
		printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
		printf("To get help pass like : ./a.out --help\n");
		printf("------------------------------------------------------------------------------\n");
		return 0; // Stop the program
    }

    // If the user typed "--help", show them a list of all available commands
    if(strcmp(argv[1], "--help") == 0)
    {
		printf("------------------------------->HELP<-----------------------------------------\n");
		printf("1. -v -> to view mp3 file contents\n");
		printf("2. -e -> to edit mp3 file contents\n");
		printf("\t\t2.1. -t -> to edit song title\n");
		printf("\t\t2.2. -a -> to edit artist name\n");
		printf("\t\t2.3. -A -> to edit album name\n");
		printf("\t\t2.4. -y -> to edit year\n");
		printf("\t\t2.5. -m -> to edit content\n");
		printf("\t\t2.6. -c -> to edit comment\n");
		printf("------------------------------------------------------------------------------\n");
		return 0; 
    }

    // If the user wants to VIEW the file (-v)
    if(strcmp(argv[1], "-v") == 0)
    {
		// Check if they forgot to provide the filename
		if(argc != 3)
		{
			printf("Usage: ./a.out -v <file.mp3>\n");
			return 0;
		}
		
		// Look for the last '.' in the filename to check the extension
		char *ext = strrchr(argv[2], '.');
		// Make sure the file actually ends in ".mp3"
		if(ext == NULL || strcmp(ext, ".mp3") != 0)
		{
			printf("Error: Not an MP3 file\n");
			return 0;
		}
		return VIEW; // Success: Tell main() to run the view function
    }
    
    // If the user wants to EDIT the file (-e)
    // EDIT operation
if(strcmp(argv[1], "-e") == 0)
{
    // Check argument count
    if(argc != 5)
    {
        printf("Usage : ./a.out -e -t/-a/-A/-m/-y/-c <new_text> <file.mp3>\n");

        return 0;
    }

    // Validate edit option
    if(strcmp(argv[2], "-t") != 0 &&
       strcmp(argv[2], "-a") != 0 &&
       strcmp(argv[2], "-A") != 0 &&
       strcmp(argv[2], "-y") != 0 &&
       strcmp(argv[2], "-m") != 0 &&
       strcmp(argv[2], "-c") != 0)
    {
        printf("ERROR : Invalid edit option\n");

        printf("Valid options are:\n");

        printf("-t -> Title\n");
        printf("-a -> Artist\n");
        printf("-A -> Album\n");
        printf("-y -> Year\n");
        printf("-m -> Content\n");
        printf("-c -> Comment\n");

        return 0;
    }

    // Check .mp3 extension
    char *ext = strrchr(argv[4], '.');

    if(ext == NULL || strcmp(ext, ".mp3") != 0)
    {
        printf("Error: Not an MP3 file\n");

        return 0;
    }

    return EDIT;
}
	// If the user typed something else (like -x)
	printf("Invalid option\n");
	return 0;
}

// MP3 files store numbers in "Big Endian" (Reverse), so we flip them for our PC
void toggle_endianess(struct MP3 *mp3, int *size)
{
	// Treat the integer as a list of 4 individual bytes
	unsigned char *p = (unsigned char*) size;
	
	// Rearrange the bytes from [0,1,2,3] to [3,2,1,0] to get the correct number
	*size = (p[0] << 24) |
			(p[1] << 16) |
			(p[2] << 8) |
			(p[3]);
}
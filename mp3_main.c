/*
   Name : Khushi Kumari
   Register Number : 25048_075
    
   Project Description:

        The MP3 Tag Reader & Editor is a C-based console application
        designed to read and modify metadata information stored inside
        MP3 audio files using ID3v2 tags. The project provides an easy
        command-line interface to view and edit important audio details
        such as title, artist, album, year, content type, and comments.

    This application supports the following key functionalities:


    1. View MP3 Tag Details:

        - Reads metadata information from MP3 files.
        - Displays Title, Artist, Album, Year, Content, and Comment tags.
        - Verifies whether the file is a valid MP3 file using the ID3 identifier.
        - Converts big-endian frame sizes into little-endian format for processing.


    2. Edit MP3 Tag Details:

        - Allows modification of existing MP3 tag contents.
        - Supports editing of:
                * Title
                * Artist
                * Album
                * Year
                * Content Type
                * Comment
        - Updates only the selected tag without affecting other data.
        - Uses a temporary duplicate file to safely rewrite updated contents.


    3. Command Line Argument Validation:

        - Validates the number of arguments passed.
        - Verifies valid operation modes:
                * -v  -> View mode
                * -e  -> Edit mode
        - Checks valid edit options:
                * -t  -> Title
                * -a  -> Artist
                * -A  -> Album
                * -y  -> Year
                * -m  -> Content
                * -c  -> Comment
        - Ensures only valid .mp3 files are processed.


    4. File Handling Operations:

        - Opens MP3 files in binary mode for accurate processing.
        - Reads and writes ID3v2 frames safely.
        - Performs endian conversion during frame size handling.
        - Removes old files and renames updated temporary files automatically.


    5. Memory Management and Error Handling:

        - Dynamically allocates memory for frame contents.
        - Handles memory allocation failures properly.
        - Displays meaningful error messages for invalid files and arguments.
        - Prevents corruption of MP3 files during editing operations.


    6. User-Friendly Console Output:

        - Displays formatted view and edit menus.
        - Prints successful operation messages clearly.
        - Provides help instructions using:
                ./a.out --help

*/

#include "mp3_header.h" // Includes the custom header file containing structures and function prototypes

int main(int argc, char *argv[])
{
   // Create a variable 'mp3' based on the MP3 structure to hold all our file data
   struct MP3 mp3;     
    
   // Check the command line arguments to see if the user wants to VIEW or EDIT
   int ret = validate_cla(argc, argv, &mp3);

   // If the user asked to VIEW the tags
   if(ret == VIEW)
   {
      // Take the last word typed in the command line (the filename) and save it
      mp3.mp3_filename = argv[argc-1];

      // Call the function that prints the MP3 information to the screen
	   view(&mp3, argc, argv);
   }
   // If the user asked to EDIT the tags
   else if(ret == EDIT)
   {
      // Take the last word typed in the command line (the filename) and save it
      mp3.mp3_filename = argv[argc-1];

      // Call the function that changes the tag information in the file
      edit(&mp3, argc, argv);
   }
   // If the user typed something wrong or gave too few arguments
   else
   {
      printf("Invalid input\n");
   }

   return 0; // End the program
}
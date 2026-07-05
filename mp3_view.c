#include "mp3_header.h"
#include<stdlib.h>

// Translates the 4-letter ID3 codes (like TIT2) into readable words (like Title)
void tag_to_name(char *tag)
{
    
    // If the tag code is "TIT2", it means this is the Song Title
    if(strcmp(tag, "TIT2") == 0)
        printf("Title\t: ");

    // If the tag code is "TPE1", it means this is the Artist Name
    else if(strcmp(tag, "TPE1") == 0)
        printf("Artist\t: ");

    // If the tag code is "TALB", it means this is the Album Name
    else if(strcmp(tag, "TALB") == 0)
        printf("Album\t: ");

    // If the tag code is "TYER", it means this is the Release Year
    else if(strcmp(tag, "TYER") == 0)
        printf("Year\t: ");

    // If the tag code is "COMM", it means this is a Comment
    else if(strcmp(tag, "COMM") == 0)
        printf("Comment\t: ");

    // If the tag code is "TCON", then it will print content
    else if(strcmp(tag, "TCON") == 0)
        printf("Music\t: ");
    else
        printf("Invalid tag");
}

// Reads the actual text content of a tag from the file and prints it
void print_tag_data(FILE *fp, int size)
{
    // Ask the computer for enough memory to hold the tag's text
    char *content = malloc(size);
    if(content == NULL)
    {
        perror("Memory Error");
        return;
    }

    // Read the text from the file into our memory buffer
    fread(content, 1, size, fp);
    
    // Print the text starting from the second character (skips the "encoding byte")
    printf("%s\n", content + 1);    
    
    // Give the memory back to the computer
    free(content);
}

// The main function that handles displaying all file information
void view(struct MP3 *mp3, int argc, char *argv[])
{
    // Visual headers for the user interface
    printf("--------------------------------------------SELECTED VIEW DETAILS-------------------------------------------\n");
    printf("\v");
    printf("------------------------------------------------------------------------------------------------------------\n");
    printf("                                    MP3 TAG READER AND EDITOR FOR ID3v2                     \n");
    printf("------------------------------------------------------------------------------------------------------------\n");
    
    // Open the MP3 file in "Read Binary" mode
    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");
    if(mp3->org_mp3_fptr == NULL)
    {
        printf("Error opening file\n");
        return;
    }

    // Check if the first 3 letters are "ID3" to confirm it's a real MP3 file
    char id[4] = {0};
    fread(id, 1, 3, mp3->org_mp3_fptr);
    if(strcmp(id, "ID3") != 0)
    {
        printf("Not a valid MP3 file\n");
        fclose(mp3->org_mp3_fptr);
        return;
    }
    printf("Valid MP3 file\n\n");

    // Jump past the rest of the file header to get to where the tags start
    fseek(mp3->org_mp3_fptr, HEADER_SIZE - 3, SEEK_CUR);
    
    // Loop to read the 6 main tags (Title, Artist, Album, etc.)
    for(int i = 0; i < 6; i++)      
    {
        // Read the 4-letter tag ID (e.g., TIT2)
        char tag[5] = {0};
        fread(tag, 1, 4, mp3->org_mp3_fptr);
        
        // If we hit an empty space, stop reading
        if(tag[0] == 0)
            break;

        int content_size;

        // Read the next 4 bytes which tell us how long the text is
        fread(&content_size, 4, 1, mp3->org_mp3_fptr);

        // Fix the number format so the computer reads the size correctly
        toggle_endianess(mp3, &content_size);

        // Skip 2 bytes of "flags" that we don't need to show the user
        fseek(mp3->org_mp3_fptr, 2, SEEK_CUR);

        // Print the tag name (like "Title:")
        tag_to_name(tag);

        // Print the actual tag data (like "Bohemian Rhapsody")
        print_tag_data(mp3->org_mp3_fptr, content_size);
    }
    
    // Close the file to save resources
    fclose(mp3->org_mp3_fptr);

    printf("------------------------------------------------------------------------------------------------------------\n");
    printf("\n");
    printf("---------------------------------DETAILS DISPLAYED SUCESSFULLY----------------------------------------------\n");
}
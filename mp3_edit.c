#include "mp3_header.h"
#include <stdlib.h>

// Function Convert edit option to frame tag
void get_edit_tag(char *option, char *tag)
{
    if (strcmp(option, "-t") == 0)          // Check for title option 
        strcpy(tag, "TIT2");

    else if (strcmp(option, "-a") == 0)     // Check for artist option
        strcpy(tag, "TPE1");

    else if (strcmp(option, "-A") == 0)     // Check for album option
        strcpy(tag, "TALB");

    else if (strcmp(option, "-y") == 0)     // Check for year option
        strcpy(tag, "TYER");

    else if (strcmp(option, "-c") == 0)     // Check for comment option
        strcpy(tag, "COMM");

    else if (strcmp(option, "-m") == 0)     // Check for content option
        strcpy(tag, "TCON");
}

// ---------------- EDIT FUNCTION ----------------
void edit(struct MP3 *mp3, int argc, char *argv[])
{

    char edit_tag[20] = {0};                // Buffer to store frame tag

    get_edit_tag(argv[2], edit_tag);        // Get corresponding frame tag

    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");     // Open original MP3 file in read binary mode

    if (mp3->org_mp3_fptr == NULL)          // Check whether file opened successfully
    {
        printf("Error: Unable to open MP3 file\n");     // Print error message
        return;                             // Exit function
    }

    mp3->dup_mp3_fptr = fopen("temp.mp3", "wb");        // Open temporary dup file in write binary mode

    if (mp3->dup_mp3_fptr == NULL)                      // Check whether temp file created successfully
    {
        printf("Error: Unable to create temp file\n");  // Print error message

        fclose(mp3->org_mp3_fptr);                      // Close original file
        return;                                         // Exit function
    }

    // ---------------- COPY HEADER ----------------

    char header[HEADER_SIZE];           // Buffer to store 10-byte header

    fread(header, 1, HEADER_SIZE, mp3->org_mp3_fptr);   // Read ID3 header from ORG file

    fwrite(header, 1, HEADER_SIZE, mp3->dup_mp3_fptr);  // Write header into temp file

    // ---------------- READ FRAMES ----------------

    while (1)
    {
        char tag[5] = {0};      // Buffer to store frame tag

        fread(tag, 1, 4, mp3->org_mp3_fptr);    // Read frame tag

        if (tag[0] == 0)        // Stop if empty rame encountered
            break;

        fwrite(tag, 1, 4, mp3->dup_mp3_fptr);   // Write frame tag to temp

        int old_size;           // Variable to store old frame size

        fread(&old_size, 4, 1, mp3->org_mp3_fptr);  // Read Original frame size

        int original_size = old_size;   // Store original big-endian size

        toggle_endianess(mp3, &old_size);   // Convert BIG-ENDIAN to LITTLE-ENDIAN

        char flags[2];      // Read flags

        fread(flags, 1, 2, mp3->org_mp3_fptr);  // Read 2-byte flags

        // ---------------- IF TAG MATCHES ----------------

        if (strcmp(tag, edit_tag) == 0)
        {
            fseek(mp3->org_mp3_fptr, old_size, SEEK_CUR);   // Skip old content

            int new_size = strlen(argv[3]) + 1; // New content size

            unsigned char size_bytes[4];        // Buffer to store size in big-endian format

            // Convert size into big-endian bytes
            size_bytes[0] = (new_size >> 24) & 0xFF;
            size_bytes[1] = (new_size >> 16) & 0xFF;
            size_bytes[2] = (new_size >> 8) & 0xFF;
            size_bytes[3] = new_size & 0xFF;

            fwrite(size_bytes, 1, 4, mp3->dup_mp3_fptr);    // Write new frame size

            fwrite(flags, 1, 2, mp3->dup_mp3_fptr);         // Write frame flags

            char enc = 0;           // Encoding byte

            fwrite(&enc, 1, 1, mp3->dup_mp3_fptr);          // Write encoding byte

            fwrite(argv[3], 1, strlen(argv[3]), mp3->dup_mp3_fptr);     // // Write updated tag content

            printf("Tag Edited Successfully\n");            // Print success message
        }

        // ---------------- NORMAL COPY ----------------

        else
        {
            fwrite(&original_size, 4, 1, mp3->dup_mp3_fptr);    // Write original frame size

            fwrite(flags, 1, 2, mp3->dup_mp3_fptr);             // Write frame flags

            char *buffer = malloc(old_size);                    // Dynamically allocate memory for frame content

            fread(buffer, 1, old_size, mp3->org_mp3_fptr);      // Read original frame content

            fwrite(buffer, 1, old_size, mp3->dup_mp3_fptr);     // Write frame content into temp file

            free(buffer);           // Free allocated memory
        }
    }

    // ---------------- COPY REMAINING DATA ----------------

    char ch;        // To store single byte

    while (fread(&ch, 1, 1, mp3->org_mp3_fptr))     // Copy remaining audio data till EOF
    {
        fwrite(&ch, 1, 1, mp3->dup_mp3_fptr);       // Write remaining data into temp file
    }

    fclose(mp3->org_mp3_fptr);      // Close original MP3 file
    fclose(mp3->dup_mp3_fptr);      // Close duplicate MP3 file

    remove(mp3->mp3_filename);      // Delete original MP3 file
    rename("temp.mp3", mp3->mp3_filename);  // Rename temp file as original MP3 

    // Convert edit option into readable name
    if(strcmp(argv[2], "-t") == 0)          
        strcpy(edit_tag, "TITLE");        

    else if(strcmp(argv[2], "-a") == 0)
        strcpy(edit_tag, "ARTIST");

    else if(strcmp(argv[2], "-A") == 0)
        strcpy(edit_tag, "ALBUM");

    else if(strcmp(argv[2], "-y") == 0)
        strcpy(edit_tag, "YEAR");

    else if(strcmp(argv[2], "-m") == 0)
        strcpy(edit_tag, "CONTENT");

    else if(strcmp(argv[2], "-c") == 0)
        strcpy(edit_tag, "COMMENT");

    // Display edit opearation heading
    printf("------------------------------------------SELECT EDIT OPTION--------------------------------------------------\n");
    // Display selected edit field
    printf("------------------------------------------SELECT %s CHANGE OPTION-------------------------------------------\n", edit_tag);
    // Display updated value
    printf("%s : %s\n", edit_tag, argv[3]);
    // Display success message
    printf("-------------------------------------------%s CHANGED SUCCESSFULLY------------------------------------------\n", edit_tag);
}
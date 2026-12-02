// morse.c
// Loads the Morse code table into the BST and translates a text file into Morse code.

#include <stdio.h>     // For FILE, fopen(), fscanf(), fgetc(), fclose(), printf()
#include <ctype.h>     // For toupper()
#include "morse.h"     // For loadMorseTable() and translateFile() prototypes (also brings in bst.h)

// Opens the Morse table file, inserts every line into the BST, and returns the root
BSTNode *loadMorseTable(const char *filename)
{
    FILE *file = fopen(filename, "r");    // Open the file for reading
    BSTNode *root = NULL;                 // The tree starts out empty
    char character;                       // Holds the character read from each line (e.g. 'M')
    char code[10];                        // Holds the Morse code read from each line (e.g. "--")

    if (file == NULL)                     // fopen() returns NULL if the file could not be opened
    {
        printf("Error: could not open %s\n", filename);   // Show an error message
        return NULL;                                        // Return an empty tree
    }

    // " %c" skips whitespace/newlines then reads one character;
    // " %9s" skips whitespace then reads the Morse code (max 9 chars so it fits in code[10]).
    // fscanf() returns 2 when both items were read; anything else means end of file.
    while (fscanf(file, " %c %9s", &character, code) == 2)
    {
        root = insertNode(root, character, code);   // Add this character and code to the BST
    }

    fclose(file);                         // Close the file now that we are done with it
    return root;                          // Return the finished tree
}

// Reads the input file one character at a time and prints the Morse code version
void translateFile(const BSTNode *root, const char *filename)
{
    FILE *file = fopen(filename, "r");    // Open the file to translate
    int ch;                               // The current character (int, because fgetc() can return EOF)
    int printedOnLine = 0;                // 1 if a Morse code has already been printed on this line
    int spaceWaiting = 0;                 // 1 if we saw a space since the last Morse code we printed
    const char *code;                     // The Morse code found in the tree for the current character

    if (file == NULL)                     // Could not open the file
    {
        printf("Error: could not open %s\n", filename);   // Show an error message
        return;                                             // Stop translating
    }

    while ((ch = fgetc(file)) != EOF)     // Read one character at a time until the end of the file
    {
        if (ch == '\n')                   // Newline in the input...
        {
            printf("\n");                 // ...so print a newline in the output too
            printedOnLine = 0;            // The new line has nothing printed on it yet
            spaceWaiting = 0;             // Forget any spaces from the old line (no trailing spaces)
        }
        else if (ch == ' ')               // A space between words...
        {
            spaceWaiting = 1;             // ...just remember it; we print the gap before the NEXT code
        }
        else                              // Any other character: try to translate it
        {
            code = searchMorse(root, (char)toupper(ch));   // Make it uppercase, then look it up in the BST

            if (code != NULL)             // Only print supported characters (unsupported ones are skipped)
            {
                if (printedOnLine && spaceWaiting)   // Starting a new word on a line that already has words
                {
                    printf("   ");                   // Three spaces between words
                }
                else if (printedOnLine)              // Next letter in the same word
                {
                    printf(" ");                     // One space between letters
                }
                // If nothing is printed on this line yet, print no space (no leading spaces)

                printf("%s", code);       // Print the Morse code for this character
                printedOnLine = 1;        // Now this line has something on it
                spaceWaiting = 0;         // The space (if any) has been used up
            }
        }
    }

    fclose(file);                         // Close the file after processing
}

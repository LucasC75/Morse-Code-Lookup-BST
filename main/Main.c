// main.c
// Controls the program: builds the BST, prints it, translates the input file, then frees memory.

#include <stdio.h>     // For printf()
#include "bst.h"       // For printInOrder() and freeTree()
#include "morse.h"     // For loadMorseTable() and translateFile()

int main(int argc, char *argv[])
{
    const char *inputFile = "Convert.txt";       // By default, translate Convert.txt
    BSTNode *root;                               // Will point to the root of the BST

    if (argc > 1)                                // If a file name was typed after ./morse ...
    {
        inputFile = argv[1];                     // ...translate that file instead (used for testing)
    }

    root = loadMorseTable("MorseTable.txt");     // Read the Morse table and build the BST

    if (root == NULL)                            // Table could not be loaded
    {
        return 1;                                // End the program with an error code
    }

    printf("Morse Code BST (inorder traversal):\n");   // Heading for the tree printout
    printInOrder(root);                          // Print all 39 characters in ASCII order

    printf("\nTranslation of %s:\n", inputFile); // Heading for the translation
    translateFile(root, inputFile);              // Translate the input file into Morse code

    freeTree(root);                              // Release all the memory used by the BST
    return 0;                                    // End the program successfully
}

// morse.h
// Declarations for loading the Morse table from a file and translating a text file.

#ifndef MORSE_H              // If MORSE_H has not been defined yet...
#define MORSE_H              // ...define it now, so this file is only included once

#include "bst.h"             // Needed because these functions use BSTNode

// Reads MorseTable.txt and builds the BST; returns the root (or NULL on error)
BSTNode *loadMorseTable(const char *filename);

// Reads a text file one character at a time and prints it in Morse code
void translateFile(const BSTNode *root, const char *filename);

#endif                       // End of the include guard


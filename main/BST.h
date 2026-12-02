// bst.h
// This header holds the BSTNode structure and the prototypes (declarations)
// of every Binary Search Tree function. Other files #include this to use the tree.

#ifndef BST_H                // If BST_H has not been defined yet...
#define BST_H                // ...define it now, so this file is only included once

// One node of the Binary Search Tree
typedef struct BSTNode {
    char character;          // The English character (letter, digit, or punctuation)
    char morseCode[10];      // The Morse code for that character, e.g. ".-" for 'A'
    struct BSTNode *left;    // Pointer to the left child (holds SMALLER characters)
    struct BSTNode *right;   // Pointer to the right child (holds LARGER characters)
} BSTNode;

// Makes a new node with malloc() and fills it in
BSTNode *createNode(char character, const char *morseCode);

// Puts a character and its Morse code into the correct spot in the tree
BSTNode *insertNode(BSTNode *root, char character, const char *morseCode);

// Finds a character in the tree and returns its Morse code (or NULL if not found)
const char *searchMorse(const BSTNode *root, char character);

// Prints every node in ascending ASCII order (inorder traversal)
void printInOrder(const BSTNode *root);

// Frees every node in the tree
void freeTree(BSTNode *root);

#endif                       // End of the include guard

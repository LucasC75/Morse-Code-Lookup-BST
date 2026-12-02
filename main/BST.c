// bst.c
// Implements the Binary Search Tree: create a node, insert, search, print, and free.

#include <stdio.h>     // For printf()
#include <stdlib.h>    // For malloc() and free()
#include <string.h>    // For strncpy()
#include "bst.h"       // For the BSTNode structure and the function prototypes

// Creates one new node on the heap and returns a pointer to it
BSTNode *createNode(char character, const char *morseCode)
{
    BSTNode *newNode = malloc(sizeof(BSTNode));   // Ask for enough memory to hold one node

    if (newNode == NULL)                          // malloc() returns NULL if memory ran out
    {
        printf("Error: memory allocation failed.\n");   // Tell the user what went wrong
        return NULL;                                     // Return NULL so the caller knows it failed
    }

    newNode->character = character;               // Store the English character
    strncpy(newNode->morseCode, morseCode, 9);    // Copy up to 9 Morse symbols into the array
    newNode->morseCode[9] = '\0';                 // Last slot is always '\0' so the string always ends
    newNode->left = NULL;                         // No left child yet
    newNode->right = NULL;                        // No right child yet

    return newNode;                               // Hand the finished node back
}

// Inserts a character into the tree and returns the (possibly new) root
BSTNode *insertNode(BSTNode *root, char character, const char *morseCode)
{
    if (root == NULL)                             // Found an empty spot in the tree...
    {
        return createNode(character, morseCode);  // ...so make the new node here
    }

    if (character < root->character)              // Smaller character? It belongs on the left
    {
        root->left = insertNode(root->left, character, morseCode);    // Keep going down the left side
    }
    else if (character > root->character)         // Larger character? It belongs on the right
    {
        root->right = insertNode(root->right, character, morseCode);  // Keep going down the right side
    }
    // If the character is EQUAL, it is a duplicate, so we do nothing (no new node)

    return root;                                  // Return this node so the links above stay the same
}

// Recursively searches for a character; returns its Morse code or NULL
const char *searchMorse(const BSTNode *root, char character)
{
    if (root == NULL)                             // Reached the end of a branch...
    {
        return NULL;                              // ...so the character is not in the tree
    }

    if (character == root->character)             // Found the character
    {
        return root->morseCode;                   // Return its Morse code string
    }

    if (character < root->character)              // Target is smaller...
    {
        return searchMorse(root->left, character);    // ...so search the left subtree
    }

    return searchMorse(root->right, character);   // Otherwise it is larger, so search the right subtree
}

// Prints the tree in order: left subtree, current node, right subtree
void printInOrder(const BSTNode *root)
{
    if (root == NULL)                             // Empty branch: nothing to print
    {
        return;                                   // Go back up
    }

    printInOrder(root->left);                     // 1. Print everything smaller first
    printf("%c : %s\n", root->character, root->morseCode);   // 2. Print this node, e.g. "A : .-"
    printInOrder(root->right);                    // 3. Print everything larger last
}

// Frees every node: left subtree, right subtree, then the current node
void freeTree(BSTNode *root)
{
    if (root == NULL)                             // Empty branch: nothing to free
    {
        return;                                   // Go back up
    }

    freeTree(root->left);                         // 1. Free the whole left subtree
    freeTree(root->right);                        // 2. Free the whole right subtree
    free(root);                                   // 3. Free this node last (its children are already gone)
}


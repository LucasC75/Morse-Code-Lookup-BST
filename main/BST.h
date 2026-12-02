#ifndef BST_H                
#define BST_H                

// One node of the Binary Search Tree
typedef struct BSTNode {
    char character;          
    char morseCode[10];     
    struct BSTNode *left;   
    struct BSTNode *right;  
} BSTNode;

BSTNode *createNode(char character, const char *morseCode);
BSTNode *insertNode(BSTNode *root, char character, const char *morseCode);
const char *searchMorse(const BSTNode *root, char character);

void printInOrder(const BSTNode *root);
void freeTree(BSTNode *root);

#endif                    

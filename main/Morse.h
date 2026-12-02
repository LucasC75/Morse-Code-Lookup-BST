#ifndef MORSE_H             
#define MORSE_H         
#include "bst.h"             


BSTNode *loadMorseTable(const char *filename);
void translateFile(const BSTNode *root, const char *filename);

#endif                   


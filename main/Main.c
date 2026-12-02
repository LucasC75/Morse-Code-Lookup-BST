#include <stdio.h>  
#include "bst.h"       
#include "morse.h"   

int main(int argc, char *argv[]){
    const char *inputFile = "Convert.txt";     
    BSTNode *root;                             

    if (argc > 1){
        inputFile = argv[1];                   
    }

    root = loadMorseTable("MorseTable.txt");    

    if (root == NULL){
        return 1;                              
    }

    printf("Morse Code BST (inorder traversal):\n");   
    printInOrder(root);                    

    printf("\nTranslation of %s:\n", inputFile); 
    translateFile(root, inputFile);              

    freeTree(root);                             
    return 0;                                
}

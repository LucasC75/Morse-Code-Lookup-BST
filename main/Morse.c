#include <stdio.h>   
#include <ctype.h>   
#include "morse.h"    


BSTNode *loadMorseTable(const char *filename)
{
    FILE *file = fopen(filename, "r");   
    BSTNode *root = NULL;                
    char character;                       
    char code[10];                        

    if (file == NULL)                   
    {
        printf("Error: could not open %s\n", filename);   
        return NULL;                                       
    }


    while (fscanf(file, " %c %9s", &character, code) == 2)
    {
        root = insertNode(root, character, code);  
    }

    fclose(file);                        
    return root;                      
}


void translateFile(const BSTNode *root, const char *filename)
{
    FILE *file = fopen(filename, "r");   
    int ch;                               
    int printedOnLine = 0;             
    int spaceWaiting = 0;            
    const char *code;                   

    if (file == NULL)                  
    {
        printf("Error: could not open %s\n", filename); 
        return;                                            
    }

    while ((ch = fgetc(file)) != EOF){
        
        if (ch == '\n'){
            printf("\n");                
            printedOnLine = 0;           
            spaceWaiting = 0;          
        }
        else if (ch == ' '){
            spaceWaiting = 1;           
        }

            
        else{
            code = searchMorse(root, (char)toupper(ch));   

            if (code != NULL){
                if (printedOnLine && spaceWaiting){
                    printf("   ");             
                }
                else if (printedOnLine){
                    printf(" ");                  
                }
                

                printf("%s", code);       
                printedOnLine = 1;       
                spaceWaiting = 0;        
            }
        }
    }

    fclose(file);                         // Close the file after processing
}

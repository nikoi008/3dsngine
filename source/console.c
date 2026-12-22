#include <string.h>
#include <stdlib.h>
#include <stdio.h>
void printTextConsole(char* string , int row, int column, int color){

    char position[16];
    snprintf(position,sizeof(position),"\x1b[%d;%dH",row,column); 
    char* newString = malloc(sizeof(char) * strlen(string) + 16);
    snprintf(newString,sizeof(char) * strlen(string) + 16,"%s%s",position,string );
    printf("%s",newString);
    free(newString);
}


#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>
#include<stdbool.h>

#define BIT_WIDTH 32

void clear_input_buffer(void){
    int c;
    while((c = getchar()) != '\n' && c != EOF );
}


int main(void){

    printf("Hello World\n");
    
    return 0;
}
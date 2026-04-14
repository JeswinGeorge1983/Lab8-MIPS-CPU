/*
 ============================================================================
 Name        : main.c
 Author      : Austin Tian
 Revised by  :
 Version     :
 Copyright   : Copyright 2023
 Description : main code in C
 ============================================================================
 */
#include "header.h"

int main (int argc, char *argv[]) {
        // Don't touch the commented code until told so in lab 7

        char *mem = NULL;  // memory space pointer
        FILE *fp = NULL;
        int stopChar;

        // Step 1: Parse the ASM code
        if (argc < 2) {
            puts("\nIncorrect number of arguments.");
            puts("Usage: ProgramName.exe MIPSCode.asm \n");
            stopChar = getchar();
            return EXIT_FAILURE;
        }

        if ((fp = fopen(argv[1], "r")) == NULL) {  // read asm file
            printf("Input file could not be opened.");
            stopChar = getchar();
            return EXIT_FAILURE;
        }

        parse_MIPS(fp);  // parse code into Data_storage, Instruction_storage and labelTab

        // Step 2: Setup the memory (lab 6)
        mem = init_memory();  // start the memory to hold the code

        // Step 3: Load the code into memory (lab 7)
        puts("----Lab 7 Code Starts to Parse the ASM Code----");
        loadCodeToMem(mem);

        puts("----Lab 8 Code Starts to Fetch and Decode the Code ----");
        CPU(mem);

        fclose(fp);
        free_memory(mem);  // free the memory
        return 0;
}

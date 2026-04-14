/*
 ============================================================================
 Name        : Lab6.c
 Author      : Austin Tian
 Revised by  :
 Version     :
 Copyright   : Copyright 2023
 Description : Lab 6 in C, ANSI-C Style
 ============================================================================
 */

// Name: Jeswin Sajan George
// Student ID: N01661983
// Lab 6 - Memory Systems

#include "header.h"

// menu
char *menu =    "\n" \
                " ***********Please select the following options**********************\n" \
                " *    This is the memory operation menu (Lab 6)                     *\n" \
                " ********************************************************************\n" \
                " *    1. Write a double-word (32-bit) to the memory                 *\n"  \
                " ********************************************************************\n" \
                " *    2. Read a byte (8-bit) data from the memory                   *\n" \
                " *    3. Read a double-word (32-bit) data from the memory           *\n" \
                " ********************************************************************\n" \
                " *    4. Generate a memory dump from any memory location            *\n" \
                " ********************************************************************\n" \
                " *    e. To Exit, Type 'e'  or 'E'                                  *\n" \
                " ********************************************************************\n";

// random byte
unsigned char rand_generator()
{
    return rand() % 255;
}

// free memory
void free_memory(char *base_address)
{
    free(base_address);
    return;
}

// create memory
char *init_memory()
{
    char *mem = malloc(MEM_SIZE);

    // for lab 7 and later, fill memory with 0
    for (int i = 0; i < MEM_SIZE; i++)
    {
        mem[i] = 0;
    }

    return mem;
}

// write 1 byte
void write_byte(const char *base_address, const int offset, const unsigned char byte_data)
{
    *(unsigned char *)(base_address + offset) = byte_data;
}

// write 4 bytes
void write_dword(const char *base_address, const int offset, const unsigned int dword_data)
{
    *(unsigned int *)(base_address + offset) = dword_data;
}

// read 1 byte
unsigned char read_byte(const char *base_address, int offset)
{
    unsigned char value;

    value = *(unsigned char *)(base_address + offset);
    printf("The byte value is: %02Xh\n", value);

    return value;
}

// read 4 bytes
unsigned int read_dword(const char *base_address, int offset)
{
    unsigned int value;

    value = *(unsigned int *)(base_address + offset);
    printf("The double-word value is: %08Xh\n", value);

    return value;
}

// show memory dump
void memory_dump(const char *base_address, const int offset, unsigned int dumpsize)
{
    if (dumpsize < MIN_DUMP_SIZE || dumpsize > MEM_SIZE)
        dumpsize = MIN_DUMP_SIZE;

    for (unsigned int i = 0; i < dumpsize; i += 16)
    {
        printf("%08Xh  ", offset + i);

        for (int j = 0; j < 16; j++)
        {
            printf("%02X ", (unsigned char)*(base_address + offset + i + j));
        }

        printf(" ");

        for (int j = 0; j < 16; j++)
        {
            unsigned char ch = *(base_address + offset + i + j);

            if (ch >= 0x20 && ch <= 0x7E)
                printf("%c", ch);
            else
                printf(".");
        }

        printf("\n");
    }

    return;
}

// main memory setup menu
void setup_memory()
{
    char *mem = init_memory();
    char options = 0;
    unsigned int offset, dumpsize;
    char tempchar;
    unsigned int dword_data;

    do{
        if (options != 0x0a)
        {
            puts(menu);
            printf("\nThe base address of your memory is: %I64Xh (HEX)\n", (long long unsigned int)(mem));
            puts("Please make a selection:");
        }

        options = getchar();

        switch (options)
        {
            case '1':
                puts("Please input your memory's offset address (in HEX):");
                scanf("%x", &offset);

                puts("Please input your DOUBLE WORD data to be written (in HEX):");
                scanf("%x", &dword_data);

                write_dword(mem, offset, dword_data);
                continue;

            case '2':
                puts("Please input your memory's offset address (in HEX):");
                scanf("%x", &offset);

                read_byte(mem, offset);
                continue;

            case '3':
                puts("Please input your memory's offset address (in HEX):");
                scanf("%x", &offset);

                read_dword(mem, offset);
                continue;

            case '4':
                puts("Please input your memory's offset address (in HEX, should be a multiple of 0x10h):");
                scanf("%x", &offset);

                puts("Please input the size of the memory to be dumped (a number between 256 and 1024):");
                scanf("%d", &dumpsize);

                memory_dump(mem, offset, dumpsize);
                continue;

            case 'e':
            case 'E':
                puts("Code finished, press any key to exit");
                free_memory(mem);
                while ((tempchar = getchar()) != '\n' && tempchar != EOF);
                tempchar = getchar();
                return;

            default:
                continue;
        }

    } while (1);

    return;
}

/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
// Please finish the following functions for lab 8.
// Lab 8 will perform the following functions:
//   1. Fetch the code stored in memory
//   2. Decode the code and prepare for the execution of the code.
//   3. Setup the execution function for CPU.

// Lab 9 will perform the following functions:
//   4. Execute the code stored in the memory and print the results.
#include "header.h"
#include "lab8header.h"

extern char *regNameTab[N_REG];
extern unsigned int PCRegister; // PC register, always pointing to the next instruction.

void CPU(char *mem){
    unsigned int machineCode = 0;
    unsigned char opcode = 0;
    PCRegister = CODESECTION;  // at the beginning, PCRegister is the starting point

    do{
        printf("\nPC:%x\n", PCRegister);
        machineCode = CPU_fetchCode(mem, PCRegister);

        if (machineCode == 0)  // end of code
            break;

        PCRegister += 4;   // move to next instruction
        opcode = CPU_Decode(machineCode);
        printf("Decoded Opcode is: %02X. \n", opcode);

        // Lab 9
        // CPU_Execution(opcode, machineCode, mem);

    } while (1);

    printRegisterFiles();
    printDataMemoryDump(mem);
}

// Lab 8 - Step 1
unsigned int CPU_fetchCode(char *mem, int codeOffset){
    unsigned int machineCode = 0;

    // getting instruction from memory using read_dword
    machineCode = read_dword(mem, codeOffset);

    return machineCode;
}

// Lab 8 - Step 2
unsigned char CPU_Decode(unsigned int machineCode){
    unsigned char opcode = 0;
    unsigned char function = 0;

    // get top 6 bits
    opcode = (machineCode >> 26) & 0x3F;

    // R-type uses function field
    if (opcode == 0){
        function = machineCode & 0x3F;
        return function;
    }

    // I-type and J-type return opcode directly
    return opcode;
}

// Lab 9
void CPU_Execution(unsigned char opcode, unsigned int machineCode, char *mem){
    unsigned char rt = 0;
    switch (opcode)
    {
        case 0b101111:   //"la" instruction.
            rt = (machineCode & 0x001F0000) >> 16;
            regFile[rt] = machineCode & 0x0000FFFF;
            PCRegister += 4;

            if (DEBUG_CODE){
                printf("Code Executed: %08X\n", machineCode);
                printf("****** PC Register is %08X ******\n", PCRegister);
            }
            break;

        case 0b100000: //"lb" instruction.
            //....
            break;

        default:
            printf("Wrong instruction! You need to fix this instruction %02X %08X\n", opcode, machineCode);
            system("PAUSE");
            exit(3);
            break;
    }
}

// Lab 8 - Step 3
void printRegisterFiles(){
    int i;

    printf("\n----- Register File Dump -----\n");
    for (i = 0; i < 32; i++){
        printf("%-5s = 0x%08X\n", regNameTab[i], regFile[i]);
    }
    printf("----- End Register Dump -----\n");
}

// Lab 8 - Step 4
void printDataMemoryDump(char *mem){
    printf("\n----- Data Section Memory Dump -----\n");
    memory_dump(mem, DATASECTION, 256);
    printf("----- End Data Dump -----\n");
}

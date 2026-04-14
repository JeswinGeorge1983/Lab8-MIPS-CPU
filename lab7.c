/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
#include "header.h"

// this function puts data section into memory
void setupDataMemory(char* base_address,
                     unsigned int offset,
                     char *datasection,
                     unsigned int numberOfBytes){
    unsigned int i = 0;

    // just copy byte by byte into memory
    for (i = 0; i < numberOfBytes; i++){
        write_byte(base_address, offset + i, datasection[i]);
    }

    return;
}

// build I type instruction
unsigned int buildIInstruction(unsigned char opcode,
                               unsigned char rs,
                               unsigned char rt,
                               int immediate){
    unsigned int machineCode = 0;
    unsigned int mask = 0;

    // lower 16 bits for immediate
    machineCode = immediate & 0x0000FFFF;

    // rs goes to bits 25..21
    mask = ((unsigned int)(rs & 0x000000FF)) << 21;
    machineCode = machineCode | mask;

    // rt goes to bits 20..16
    mask = ((unsigned int)(rt & 0x000000FF)) << 16;
    machineCode = machineCode | mask;

    // opcode goes to bits 31..26
    mask = ((unsigned int)(opcode & 0x000000FF)) << 26;
    machineCode = machineCode | mask;

    return machineCode;
}

// build J type instruction
unsigned int buildJInstruction(unsigned char opcode,
                               int immediate){
    unsigned int machineCode = 0;
    unsigned int mask = 0;

    // lower 26 bits are jump address / immediate
    machineCode = ((unsigned int)immediate) & 0x03FFFFFF;

    // opcode goes on top 6 bits
    mask = ((unsigned int)(opcode & 0x000000FF)) << 26;
    machineCode = machineCode | mask;

    return machineCode;
}

// build R type instruction
unsigned int buildRInstruction(unsigned char opcode,
                               unsigned char rs,
                               unsigned char rt,
                               unsigned char rd,
                               unsigned char shamt,
                               unsigned char function){
    unsigned int machineCode = 0;
    unsigned int mask = 0;

    // function is lower 6 bits
    machineCode = (unsigned int)(function & 0x3F);

    // shamt bits 10..6
    mask = ((unsigned int)(shamt & 0x1F)) << 6;
    machineCode = machineCode | mask;

    // rd bits 15..11
    mask = ((unsigned int)(rd & 0x1F)) << 11;
    machineCode = machineCode | mask;

    // rt bits 20..16
    mask = ((unsigned int)(rt & 0x1F)) << 16;
    machineCode = machineCode | mask;

    // rs bits 25..21
    mask = ((unsigned int)(rs & 0x1F)) << 21;
    machineCode = machineCode | mask;

    // opcode bits 31..26
    mask = ((unsigned int)(opcode & 0x3F)) << 26;
    machineCode = machineCode | mask;

    return machineCode;
}

// this function stores instructions into memory
void setupInstructionMemory(char* base_memory_address,
                            int codeOffset,
                            MIPS_Instruction *instructionStorage){
    int i = 0;
    unsigned int totalinstruction = 0;
    unsigned char opcode = 0;
    unsigned int machineCode = 0;

    do {
        // if la instruction
        if (strcmp(instructionStorage[i].instruction, "la") == 0 ){
            // First, Answer this: what type of instruction is this? J, R or I instruction?
            // Answer: I instruction

            // Secondly, what kind of machine language data format should it be?
            // Answer: ooooooss sssttttt iiiiiiii iiiiiiii
            // needs: opcode, rs, rt and immediate number as address.

            // Thirdly, what is the opcode of this instruction?
            // Answer: 0b101111

            opcode = 0b101111;
            machineCode = buildIInstruction(opcode,
                                            instructionStorage[i].rs,
                                            instructionStorage[i].rt,
                                            instructionStorage[i].immediate);

            write_dword(base_memory_address, codeOffset + i * 4, machineCode);
        }

        else if (strcmp(instructionStorage[i].instruction, "lb") == 0 ){
            // First, Answer this: what type of instruction is this? J, R or I instruction?
            // Answer: I instruction

            // Secondly, what kind of machine language data format should it be and what registers/numbers are needed?
            // Answer: ooooooss sssttttt iiiiiiii iiiiiiii
            // needs: opcode, rs, rt and immediate

            // Thirdly, what is the opcode of this instruction?
            // Answer: 0b100000

            opcode = 0b100000;
            machineCode = buildIInstruction(opcode,
                                            instructionStorage[i].rs,
                                            instructionStorage[i].rt,
                                            instructionStorage[i].immediate);

            write_dword(base_memory_address, codeOffset + i * 4, machineCode);
        }

        else if (strcmp(instructionStorage[i].instruction, "bge") == 0 ){
            // First, Answer this: what type of instruction is this? J, R or I instruction?
            // Answer: I instruction

            // Secondly, what kind of machine language data format should it be and what registers/numbers are needed?
            // Answer: ooooooss sssttttt iiiiiiii iiiiiiii
            // needs: opcode, rs, rt and immediate

            // Thirdly, what is the opcode of this instruction?
            // Answer: 0b000001

            // note:
            // bge is not in normal reference sheet we got.
            // for this lab using branch family style opcode.
            opcode = 0b000001;
            machineCode = buildIInstruction(opcode,
                                            instructionStorage[i].rs,
                                            instructionStorage[i].rt,
                                            instructionStorage[i].immediate);

            write_dword(base_memory_address, codeOffset + i * 4, machineCode);
        }

        else if (strcmp(instructionStorage[i].instruction, "lw") == 0 ){
            // First, Answer this: what type of instruction is this? J, R or I instruction?
            // Answer: I instruction

            // Secondly, what kind of machine language data format should it be and what registers/numbers are needed?
            // Answer: ooooooss sssttttt iiiiiiii iiiiiiii
            // needs: opcode, rs, rt and immediate

            // Thirdly, what is the opcode of this instruction?
            // Answer: 0b100011

            opcode = 0b100011;
            machineCode = buildIInstruction(opcode,
                                            instructionStorage[i].rs,
                                            instructionStorage[i].rt,
                                            instructionStorage[i].immediate);

            write_dword(base_memory_address, codeOffset + i * 4, machineCode);
        }

        else if (strcmp(instructionStorage[i].instruction, "sw") == 0 ){
            // First, Answer this: what type of instruction is this? J, R or I instruction?
            // Answer: I instruction

            // Secondly, what kind of machine language data format should it be and what registers/numbers are needed?
            // Answer: ooooooss sssttttt iiiiiiii iiiiiiii
            // needs: opcode, rs, rt and immediate

            // Thirdly, what is the opcode of this instruction?
            // Answer: 0b101011

            opcode = 0b101011;
            machineCode = buildIInstruction(opcode,
                                            instructionStorage[i].rs,
                                            instructionStorage[i].rt,
                                            instructionStorage[i].immediate);

            write_dword(base_memory_address, codeOffset + i * 4, machineCode);
        }

        else if (strcmp(instructionStorage[i].instruction, "add") == 0 ){
            // First, Answer this: what type of instruction is this? J, R or I instruction?
            // Answer: R instruction

            // Secondly, what kind of machine language data format should it be and what registers/numbers are needed?
            // Answer: ooooooss sssttttt dddddaaa aaffffff
            // needs: opcode, rs, rt, rd, shamt and function

            // Thirdly, what is the opcode of this instruction?
            // Answer: opcode = 0b000000, function = 0b100000

            opcode = 0b000000;
            machineCode = buildRInstruction(opcode,
                                            instructionStorage[i].rs,
                                            instructionStorage[i].rt,
                                            instructionStorage[i].rd,
                                            instructionStorage[i].shamt,
                                            0b100000);

            write_dword(base_memory_address, codeOffset + i * 4, machineCode);
        }

        else if (strcmp(instructionStorage[i].instruction, "addi") == 0 ){
            // First, Answer this: what type of instruction is this? J, R or I instruction?
            // Answer: I instruction

            // Secondly, what kind of machine language data format should it be and what registers/numbers are needed?
            // Answer: ooooooss sssttttt iiiiiiii iiiiiiii
            // needs: opcode, rs, rt and immediate

            // Thirdly, what is the opcode of this instruction?
            // Answer: 0b001000

            opcode = 0b001000;
            machineCode = buildIInstruction(opcode,
                                            instructionStorage[i].rs,
                                            instructionStorage[i].rt,
                                            instructionStorage[i].immediate);

            write_dword(base_memory_address, codeOffset + i * 4, machineCode);
        }

        else if (strcmp(instructionStorage[i].instruction, "j") == 0 ){
            // First, Answer this: what type of instruction is this? J, R or I instruction?
            // Answer: J instruction

            // Secondly, what kind of machine language data format should it be and what registers/numbers are needed?
            // Answer: ooooooii iiiiiiii iiiiiiii iiiiiiii
            // needs: opcode and immediate/address

            // Thirdly, what is the opcode of this instruction?
            // Answer: 0b000010

            opcode = 0b000010;
            machineCode = buildJInstruction(opcode,
                                            instructionStorage[i].immediate);

            write_dword(base_memory_address, codeOffset + i * 4, machineCode);
        }

        else if (strcmp(instructionStorage[i].instruction, "syscall") == 0 ||
                 (strcmp(instructionStorage[i].instruction, "END") == 0 ))
        {
            // end of code
            break;
        }

        i++;
    } while (1);

    totalinstruction = i;
}

// load code and data into memory
void loadCodeToMem(char *mem){
    // this lab already parsed file in main
    // just move data and code into memory now

    unsigned int dataSection = DATASECTION;
    unsigned int instructionSection = CODESECTION;

    // put data section into memory at 0x2000
    setupDataMemory(mem, dataSection, Data_storage, totalDataByte);

    // convert instructions and store from 0x0000
    setupInstructionMemory(mem, instructionSection, Instruction_storage);

    // print dump for report
    puts("\n---- Data Section ----\n");
    memory_dump(mem, DATASECTION, 256);

    puts("\n---- Code Section ----\n");
    memory_dump(mem, CODESECTION, 256);
}

// HOW TO RUN THIS PROGRAM ON UBUNTU
// 1. Open your terminal.
// 2. Navigate to the folder containing this file.
// 3. Compile the C source code using GCC:
//    gcc pass1.c -o pass1
// 4. Run the compiled executable binary:
//    ./pass1
//
// REQUIRED DEPENDENCIES
// - GCC compiler installed (Standard on Ubuntu lab machines).
// - A file named "input.txt" containing assembly code must exist in this folder.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_LINE_LEN 100

// Define structure layout for tracking components inside data tables
struct OpcodeEntry {
    char mnemonic[10];
    char class[3];
    int code;
};

struct SymbolEntry {
    char label[20];
    int address;
};

struct LiteralEntry {
    char value[10];
    int address;
};

// Fixed system Opcode Table (OPTAB) structure mapping classes and operational values
struct OpcodeEntry OPTAB[] = {
    {"STOP", "IS", 0}, {"ADD", "IS", 1}, {"SUB", "IS", 2},
    {"MOVER", "IS", 4}, {"MOVEM", "IS", 5},
    {"DC", "DL", 1}, {"DS", "DL", 2},
    {"START", "AD", 1}, {"END", "AD", 2},
    {"ORIGIN", "AD", 3}, {"LTORG", "AD", 4}
};
int optab_count = 11;

// Global tracking references and data metrics accumulators
int LC = 0;
struct SymbolEntry SYMTAB[MAX_ENTRIES];
int symtab_count = 0;

struct LiteralEntry LITTAB[MAX_ENTRIES];
int littab_count = 0;

int POOLTAB[MAX_ENTRIES] = {0};
int pooltab_count = 1;

// Helper function to query instruction codes inside the system mapping arrays
int find_optab(char *mnemonic) {
    for (int i = 0; i < optab_count; i++) {
        if (strcmp(OPTAB[i].mnemonic, mnemonic) == 0) return i;
    }
    return -1;
}

// Helper function to fetch or register unique tracking records for symbol elements
int find_or_add_symtab(char *label, int init_addr) {
    for (int i = 0; i < symtab_count; i++) {
        if (strcmp(SYMTAB[i].label, label) == 0) return i;
    }
    strcpy(SYMTAB[symtab_count].label, label);
    SYMTAB[symtab_count].address = init_addr;
    return symtab_count++;
}

// Helper block handling memory assignments for pending literals inside active structural pools
void process_literal_pool(FILE *f_ic) {
    int start_index = POOLTAB[pooltab_count - 1];
    for (int i = start_index; i < littab_count; i++) {
        if (LITTAB[i].address == -1) {
            LITTAB[i].address = LC;
            LC++;
        }
    }
    POOLTAB[pooltab_count++] = littab_count;
}

int main() {
    printf("Processing Pass 1 of the Assembler\n");

    FILE *f_in = fopen("input.txt", "r");
    FILE *f_ic = fopen("intermediate.txt", "w");

    if (!f_in || !f_ic) {
        printf("Error: The source file input.txt was not found in this folder\n");
        return 1;
    }

    char line[MAX_LINE_LEN];

    while (fgets(line, sizeof(line), f_in)) {
        // Uniform string isolation: cleanse comma syntax delimiters into clean space blocks
        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == ',') line[i] = ' ';
        }

        char parts[5][20];
        int part_count = 0;
        char *token = strtok(line, " \t\n\r");
        
        while (token != NULL && part_count < 5) {
            strcpy(parts[part_count++], token);
            token = strtok(NULL, " \t\n\r");
        }

        if (part_count == 0) continue;

        int op_idx = -1;
        int part_offset = 0;

        // Match Assembler Directive parameters: START
        if (strcmp(parts[0], "START") == 0) {
            LC = atoi(parts[1]);
            fprintf(f_ic, "%d (AD,01) (C,%d)\n", LC, LC);
            continue;
        }
        // Match Assembler Directive parameters: END
        else if (strcmp(parts[0], "END") == 0) {
            process_literal_pool(f_ic);
            fprintf(f_ic, "%d (AD,02)\n", LC);
            continue;
        }
        // Match Assembler Directive parameters: ORIGIN
        else if (strcmp(parts[0], "ORIGIN") == 0) {
            LC = atoi(parts[1]);
            fprintf(f_ic, "%d (AD,03) (C,%d)\n", LC, LC);
            continue;
        }
        // Match Assembler Directive parameters: LTORG
        else if (strcmp(parts[0], "LTORG") == 0) {
            process_literal_pool(f_ic);
            fprintf(f_ic, "%d (AD,04)\n", LC);
            continue;
        }

        // If current parameter matches an isolated Label key mapping definition
        op_idx = find_optab(parts[0]);
        if (op_idx == -1) {
            int sym_idx = find_or_add_symtab(parts[0], LC);
            SYMTAB[sym_idx].address = LC; // Bind active statement memory index context
            part_offset = 1;
            op_idx = find_optab(parts[1]);
        }

        char *opcode = parts[part_offset];

        // Process Declarative Statements: Define Constant (DC)
        if (strcmp(opcode, "DC") == 0) {
            fprintf(f_ic, "%d (DL,01) (C,%s)\n", LC, parts[part_offset + 1]);
            LC += 1;
        }
        // Process Declarative Statements: Define Storage (DS)
        else if (strcmp(opcode, "DS") == 0) {
            int size = atoi(parts[part_offset + 1]);
            fprintf(f_ic, "%d (DL,02) (C,%d)\n", LC, size);
            LC += size;
        }
        // Process Imperative Statements (Machine Instructions)
        else {
            int reg_code = 0;
            char *reg_str = parts[part_offset + 1];
            
            if (strcmp(reg_str, "AREG") == 0) reg_code = 1;
            else if (strcmp(reg_str, "BREG") == 0) reg_code = 2;
            else if (strcmp(reg_str, "CREG") == 0) reg_code = 3;

            char *operand = parts[part_offset + 2];

            // Evaluate if instruction target parameter matches literal format criteria
            if (operand[0] == '=') {
                char lit_value[10];
                int len = strlen(operand);
                int k = 0;
                
                // Extract inner clean literal token characters
                for (int m = 0; m < len; m++) {
                    if (operand[m] != '=' && operand[m] != '\'') {
                        lit_value[k++] = operand[m];
                    }
                }
                lit_value[k] = '\0';

                strcpy(LITTAB[littab_count].value, lit_value);
                LITTAB[littab_count].address = -1;
                int lit_index = littab_count;
                littab_count++;

                fprintf(f_ic, "%d (IS,%02d) (R,%d) (L,%d)\n", LC, OPTAB[op_idx].code, reg_code, lit_index);
            }
            // Parse instruction operand parameter directly as a structural variable identifier
            else {
                int sym_idx = find_or_add_symtab(operand, -1);
                fprintf(f_ic, "%d (IS,%02d) (R,%d) (S,%d)\n", LC, OPTAB[op_idx].code, reg_code, sym_idx);
            }
            LC += 1;
        }
    }

    fclose(f_in);
    fclose(f_ic);

    // Save final output data maps directly to standard project tracking text logs
    FILE *f_sym = fopen("symtab.txt", "w");
    for (int i = 0; i < symtab_count; i++) {
        fprintf(f_sym, "%d %s %d\n", i, SYMTAB[i].label, SYMTAB[i].address);
    }
    fclose(f_sym);

    FILE *f_lit = fopen("littab.txt", "w");
    for (int i = 0; i < littab_count; i++) {
        fprintf(f_lit, "%d %s %d\n", i, LITTAB[i].value, LITTAB[i].address);
    }
    fclose(f_lit);

    FILE *f_pool = fopen("pooltab.txt", "w");
    for (int i = 0; i < pooltab_count; i++) {
        fprintf(f_pool, "%d %d\n", i, POOLTAB[i]);
    }
    fclose(f_pool);

    print("PASS 1 completed successfully\n");
    return 0;
}
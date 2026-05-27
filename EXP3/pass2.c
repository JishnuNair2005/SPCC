// HOW TO RUN THIS PROGRAM ON UBUNTU
// 1. Open your terminal.
// 2. Navigate to the folder containing this file.
// 3. Compile the C source code using GCC:
//    gcc pass2.c -o pass2
// 4. Run the compiled executable binary:
//    ./pass2
//
// REQUIRED DEPENDENCIES
// - GCC compiler installed (Standard on Ubuntu lab machines).
// - Files "intermediate.txt", "symtab.txt", and "littab.txt" must exist in this folder.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_LINE_LEN 150

// Data structures to maintain our memory maps dynamically
int SYMTAB[MAX_ENTRIES];
int LITTAB[MAX_ENTRIES];

int main() {
    printf("Starting Pass 2\n");

    FILE *f_sym = fopen("symtab.txt", "r");
    FILE *f_lit = fopen("littab.txt", "r");
    FILE *f_inter = fopen("intermediate.txt", "r");
    FILE *f_mach = fopen("machinecode.txt", "w");

    // Graceful error verification check for required files
    if (!f_sym || !f_lit || !f_inter || !f_mach) {
        printf("Error: Missing required tracking tables or output permissions.\n");
        return 1;
    }

    char line[MAX_LINE_LEN];
    int index, addr;
    char symbol[50];

    // Load the Symbol Table records directly into our structural array using indices
    while (fgets(line, sizeof(line), f_sym)) {
        if (sscanf(line, "%d %s %d", &index, symbol, &addr) == 3) {
            SYMTAB[index] = addr;
        }
    }

    // Load the Literal Table records directly into our structural array using indices
    while (fgets(line, sizeof(line), f_lit)) {
        if (sscanf(line, "%d %s %d", &index, symbol, &addr) == 3) {
            LITTAB[index] = addr;
        }
    }

    // Process each line of the intermediate representation step-by-step
    while (fgets(line, sizeof(line), f_inter)) {
        char part1[50] = "", part2[50] = "", part3[50] = "", part4[50] = "";
        int tokens = sscanf(line, "%s %s %s %s", part1, part2, part3, part4);
        
        if (tokens < 2) continue;

        // Condition Check: Identify if statement belongs to Imperative Statement (IS) class
        if (strstr(part2, "(IS,") != NULL) {
            char LC[20], opcode[5], reg[5];
            int final_addr = 0;

            strcpy(LC, part1);
            
            // Extract the two-digit opcode substring from position index 4 to 6
            strncpy(opcode, part2 + 4, 2);
            opcode[2] = '\0';

            // Extract the dynamic register structural token number
            strncpy(reg, part3 + 3, 1);
            reg[1] = '\0';

            // Parse operand memory destination mapping if targeting a Symbol variable index
            if (strstr(part4, "(S,") != NULL) {
                int sym_index;
                sscanf(part4, "(S,%d)", &sym_index);
                final_addr = SYMTAB[sym_index];
            }
            // Parse operand memory destination mapping if targeting a Literal variable index
            else if (strstr(part4, "(L,") != NULL) {
                int lit_index;
                sscanf(part4, "(L,%d)", &lit_index);
                final_addr = LITTAB[lit_index];
            }

            // Flush the structured executable machine assembly string row to log file
            fprintf(f_mach, "%s %s %s %d\n", LC, opcode, reg, final_addr);
        }
        
        // Condition Check: Process Declarative Statement containing Define Constant (DL,01)
        else if (strstr(part2, "(DL,01)") != NULL) {
            char LC[20], value[20];
            strcpy(LC, part1);

            // Extract actual static runtime constant value configuration
            sscanf(part3, "(C,%[^)])", value);
            
            // Format declarative values under specific machine instruction schema
            fprintf(f_mach, "%s 00 0 %s\n", LC, value);
        }
    }

    // Housekeeping routines: release stream references safely
    fclose(f_sym);
    fclose(f_lit);
    fclose(f_inter);
    fclose(f_mach);

    printf("Machine code generated successfully\n");
    return 0;
}
// HOW TO RUN THIS PROGRAM ON UBUNTU
// 1. Open your terminal.
// 2. Navigate to the folder containing this file.
// 3. Compile the C code using GCC:
//    gcc macro_processor.c -o macro_processor
// 4. Execute the compiled binary:
//    ./macro_processor
//
// REQUIRED DEPENDENCIES
// - GCC compiler installed (Standard on Ubuntu lab machines).
// - A file named "input.txt" containing macro definitions must exist in this folder.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_PARAMS 10
#define MAX_NAME_LEN 50
#define MAX_LINE_LEN 100

// Macro Name Table (MNT) Data Structure
struct MacroNameTable {
    char name[MAX_NAME_LEN];
    int mdt_index;
} mnt[MAX_LINES];
int mnt_count = 0;

// Macro Definition Table (MDT) Data Structure
char mdt[MAX_LINES][MAX_LINE_LEN];
int mdt_count = 0;

// Argument List Array (ALA) Data Structure for Pass 1 (Formal Parameters)
struct ArgumentListArray {
    char macro_name[MAX_NAME_LEN];
    char formal_params[MAX_PARAMS][MAX_NAME_LEN];
    int param_count;
} ala[MAX_LINES];
int ala_count = 0;

// Main Program Assembly Statements (Non-macro lines)
char program[MAX_LINES][MAX_LINE_LEN];
int program_count = 0;

// Helper function to find a macro index in MNT
int find_mnt(char *name) {
    for (int i = 0; i < mnt_count; i++) {
        if (strcmp(mnt[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Helper function to replace parameter strings with positional notations (#1, #2...)
void replace_parameters(char *line, char params[MAX_PARAMS][MAX_NAME_LEN], int param_count) {
    char buffer[MAX_LINE_LEN];
    for (int idx = 0; idx < param_count; idx++) {
        char *ptr;
        while ((ptr = strstr(line, params[idx])) != NULL) {
            char temp[MAX_LINE_LEN];
            char positional[5];
            sprintf(positional, "#%d", idx + 1);
            
            // Isolate parts and rebuild the string with positional flags
            size_t prefix_len = ptr - line;
            strncpy(temp, line, prefix_len);
            temp[prefix_len] = '\0';
            
            strcat(temp, positional);
            strcat(temp, ptr + strlen(params[idx]));
            strcpy(line, temp);
        }
    }
}

// Pass 1: Parse definitions, populate structural tables, and handle positional notations
void pass1() {
    FILE *f = fopen("input.txt", "r");
    if (!f) {
        printf("Error: Could not open input.txt\n");
        exit(1);
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), f)) {
        // Remove trailing newline character safely
        line[strcspn(line, "\n")] = 0;
        if (strlen(line) == 0) continue;

        char line_copy[MAX_LINE_LEN];
        strcpy(line_copy, line);
        
        char *token = strtok(line_copy, " ,");
        if (token && strcmp(token, "MACRO") == 0) {
            token = strtok(NULL, " ,");
            char m_name[MAX_NAME_LEN];
            strcpy(m_name, token);

            // Populate MNT entry
            strcpy(mnt[mnt_count].name, m_name);
            mnt[mnt_count].mdt_index = mdt_count;
            mnt_count++;

            // Populate ALA Formal Entry
            strcpy(ala[ala_count].macro_name, m_name);
            int p_idx = 0;
            while ((token = strtok(NULL, " ,")) != NULL) {
                strcpy(ala[ala_count].formal_params[p_idx], token);
                p_idx++;
            }
            ala[ala_count].param_count = p_idx;
            ala_count++;

            // Read lines inside Macro Definition block until MEND
            while (fgets(line, sizeof(line), f)) {
                line[strcspn(line, "\n")] = 0;
                if (strcmp(line, "MEND") == 0) {
                    strcpy(mdt[mdt_count++], "MEND");
                    break;
                }
                // Perform variable substitution using tracked formal parameters list
                replace_parameters(line, ala[ala_count - 1].formal_params, ala[ala_count - 1].param_count);
                strcpy(mdt[mdt_count++], line);
            }
        } else {
            strcpy(program[program_count++], line);
        }
    }
    fclose(f);
}

// Print runtime actual arguments to terminal console for Pass 2 verification
void print_ala_pass2(char *macro_name, char formal[MAX_PARAMS][MAX_NAME_LEN], char actual[MAX_PARAMS][MAX_NAME_LEN], int count) {
    printf("\nALA (Pass 2) for %s\n", macro_name);
    printf("%-10s %-20s %-20s\n", "Position", "Formal Parameter", "Actual Argument");
    for (int i = 0; i < count; i++) {
        char positional[5];
        sprintf(positional, "#%d", i + 1);
        printf("%-10s %-20s %-20s\n", positional, formal[i], actual[i]);
    }
}

// Unroll positional codes inside MDT with the specific call arguments
void expand_macro(char *macro_name, char actual_args[MAX_PARAMS][MAX_NAME_LEN], int arg_count, char expanded_lines[MAX_LINES][MAX_LINE_LEN], int *expanded_count) {
    int mnt_idx = find_mnt(macro_name);
    int ala_idx = -1;
    for (int i = 0; i < ala_count; i++) {
        if (strcmp(ala[i].macro_name, macro_name) == 0) {
            ala_idx = i;
            break;
        }
    }

    print_ala_pass2(macro_name, ala[ala_idx].formal_params, actual_args, arg_count);

    int i = mnt[mnt_idx].mdt_index;
    while (strcmp(mdt[i], "MEND") != 0) {
        char working_line[MAX_LINE_LEN];
        strcpy(working_line, mdt[i]);

        // Replace positional parameters like #1, #2 with running actual values
        for (int idx = 0; idx < arg_count; idx++) {
            char placeholder[5];
            sprintf(placeholder, "#%d", idx + 1);
            char *ptr;
            while ((ptr = strstr(working_line, placeholder)) != NULL) {
                char temp[MAX_LINE_LEN];
                size_t prefix_len = ptr - working_line;
                strncpy(temp, working_line, prefix_len);
                temp[prefix_len] = '\0';
                strcat(temp, actual_args[idx]);
                strcat(temp, ptr + strlen(placeholder));
                strcpy(working_line, temp);
            }
        }
        strcpy(expanded_lines[(*expanded_count)++], working_line);
        i++;
    }
}

// Pass 2: Expand macros found in the main program segment sequentially
void pass2() {
    printf("\nExpanded Code\n");
    for (int i = 0; i < program_count; i++) {
        char line_copy[MAX_LINE_LEN];
        strcpy(line_copy, program[i]);

        char *token = strtok(line_copy, " ,");
        if (!token) continue;

        int mnt_idx = find_mnt(token);
        if (mnt_idx != -1) {
            char m_name[MAX_NAME_LEN];
            strcpy(m_name, token);

            char actual_args[MAX_PARAMS][MAX_NAME_LEN];
            int arg_count = 0;
            while ((token = strtok(NULL, " ,")) != NULL) {
                strcpy(actual_args[arg_count++], token);
            }

            char expanded[MAX_LINES][MAX_LINE_LEN];
            int expanded_count = 0;
            expand_macro(m_name, actual_args, arg_count, expanded, &expanded_count);

            // Re-evaluate expanded items to verify if nested macro configurations exist
            for (int k = 0; k < expanded_count; k++) {
                char exp_copy[MAX_LINE_LEN];
                strcpy(exp_copy, expanded[k]);
                char *nested_token = strtok(exp_copy, " ,");
                
                int nested_mnt_idx = find_mnt(nested_token);
                if (nested_mnt_idx != -1) {
                    char nested_name[MAX_NAME_LEN];
                    strcpy(nested_name, nested_token);
                    
                    char nested_actual_args[MAX_PARAMS][MAX_NAME_LEN];
                    int nested_arg_count = 0;
                    while ((nested_token = strtok(NULL, " ,")) != NULL) {
                        strcpy(nested_actual_args[nested_arg_count++], nested_token);
                    }
                    
                    char nested_expanded[MAX_LINES][MAX_LINE_LEN];
                    int nested_expanded_count = 0;
                    expand_macro(nested_name, nested_actual_args, nested_arg_count, nested_expanded, &nested_expanded_count);
                    
                    for (int n = 0; n < nested_expanded_count; n++) {
                        printf("%s\n", nested_expanded[n]);
                    }
                } else {
                    printf("%s\n", expanded[k]);
                }
            }
        } else {
            printf("%s\n", program[i]);
        }
    }
}

int main() {
    // Run Pass 1 parsing routine
    pass1();

    // Print gathered table structures to console
    printf("MNT\n");
    printf("%-15s %-10s\n", "Macro Name", "MDT Index");
    for (int i = 0; i < mnt_count; i++) {
        printf("%-15s %-10d\n", mnt[i].name, mnt[i].mdt_index);
    }

    printf("\nMDT\n");
    printf("%-10s %-30s\n", "Index", "Definition");
    for (int i = 0; i < mdt_count; i++) {
        printf("%-10d %-30s\n", i, mdt[i]);
    }

    printf("\nALA (Pass 1)\n");
    printf("%-15s %-30s\n", "Macro Name", "Parameters");
    for (int i = 0; i < ala_count; i++) {
        printf("%-15s ", ala[i].macro_name);
        for (int j = 0; j < ala[i].param_count; j++) {
            printf("%s%s", ala[i].formal_params[j], (j == ala[i].param_count - 1) ? "" : ", ");
        }
        printf("\n");
    }

    // Run Pass 2 expansion routine
    pass2();

    return 0;
}
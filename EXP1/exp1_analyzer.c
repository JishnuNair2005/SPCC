// HOW TO RUN THIS PROGRAM ON UBUNTU
// 1. Open your terminal.
// 2. Navigate to the folder containing this file.
// 3. Compile the C program using GCC:
//    gcc exp1_analyzer.c -o exp1_analyzer
// 4. Run the compiled executable:
//    ./exp1_analyzer
//
// REQUIRED DEPENDENCIES
// - GCC compiler installed (Standard on Ubuntu lab machines).
// - A file named "even.c" containing C source code must exist in this exact folder.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEYWORDS 32
#define MAX_LINE_LEN 256

// Predefined array containing standard C language keywords for validation
const char *C_KEYWORDS[MAX_KEYWORDS] = {
    "int", "float", "double", "char", "void",
    "if", "else", "while", "for", "do",
    "switch", "case", "break", "continue",
    "return", "static", "const", "struct",
    "typedef", "union", "enum", "extern",
    "unsigned", "signed", "long", "short",
    "sizeof", "goto", "default"
};

// Data structures to track structural frequencies manually
char unique_keywords[MAX_KEYWORDS][50];
int keyword_counts[MAX_KEYWORDS] = {0};
int unique_kw_count = 0;

// Helper function to check if a word is a standard C keyword
int is_keyword(const char *word) {
    for (int i = 0; i < MAX_KEYWORDS; i++) {
        if (C_KEYWORDS[i] != NULL && strcmp(C_KEYWORDS[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}

// Helper function to keep track of individual keyword frequencies (simulating Python dictionary)
void add_to_frequency_map(const char *word) {
    for (int i = 0; i < unique_kw_count; i++) {
        if (strcmp(unique_keywords[i], word) == 0) {
            keyword_counts[i]++;
            return;
        }
    }
    // If the keyword is encountered for the first time
    strcpy(unique_keywords[unique_kw_count], word);
    keyword_counts[unique_kw_count] = 1;
    unique_kw_count++;
}

int main() {
    const char *INPUT_FILE = "even.c";
    const char *OUTPUT_FILE = "output.txt";

    // Initialize global counters for structural statistics
    int line_count = 0;
    int space_count = 0;
    int capital_letters = 0;
    int small_letters = 0;
    int keyword_count = 0;

    printf("Reading and analyzing %s\n", INPUT_FILE);

    // Open the input source file in read-only mode
    FILE *file = fopen(INPUT_FILE, "r");
    if (file == NULL) {
        printf("Could not find %s Please verify that you created the file in this directory\n", INPUT_FILE);
        return 1;
    }

    char line[MAX_LINE_LEN];

    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        line_count++;

        // Read each line character by character
        for (int i = 0; line[i] != '\0'; i++) {
            char char_to_check = line[i];
            
            // Check for blank spaces
            if (char_to_check == ' ') {
                space_count++;
            }
            // Check for uppercase letters
            else if (isupper(char_to_check)) {
                capital_letters++;
            }
            // Check for lowercase letters
            else if (islower(char_to_check)) {
                small_letters++;
            }

            // Lexical Cleaning: Replace brackets, semicolons, and commas with empty space to isolate words
            if (char_to_check == '(' || char_to_check == ')' || 
                char_to_check == ';' || char_to_check == ',' || 
                char_to_check == '{' || char_to_check == '}') {
                line[i] = ' ';
            }
        }

        // Split the cleaned line by whitespace into standalone words
        char *word = strtok(line, " \t\n\r");
        while (word != NULL) {
            // Check each isolated word against our C keyword set
            if (is_keyword(word)) {
                keyword_count++;
                add_to_frequency_map(word);
            }
            word = strtok(NULL, " \t\n\r");
        }
    }
    fclose(file);

    // Open the output file in write mode to store metrics results
    FILE *out_file = fopen(OUTPUT_FILE, "w");
    if (out_file == NULL) {
        printf("Error: Could not generate output report file.\n");
        return 1;
    }

    fprintf(out_file, "LEXICAL ANALYSIS REPORT\n\n");
    fprintf(out_file, "Total Lines: %d\n", line_count);
    fprintf(out_file, "Blank Spaces: %d\n", space_count);
    fprintf(out_file, "Capital Letters: %d\n", capital_letters);
    fprintf(out_file, "Small Letters: %d\n", small_letters);
    fprintf(out_file, "Total C Keywords: %d\n\n", keyword_count);

    fprintf(out_file, "Keyword Breakdown Frequencies\n");
    // Write individual keyword occurrences to the file if any were found
    if (unique_kw_count > 0) {
        for (int i = 0; i < unique_kw_count; i++) {
            fprintf(out_file, "Keyword %s appears %d time(s)\n", unique_keywords[i], keyword_counts[i]);
        }
    } else {
        fprintf(out_file, "No standard C keywords identified\n");
    }
    fclose(out_file);

    printf("Metrics compiled perfectly Review results in %s\n", OUTPUT_FILE);
    return 0;
}
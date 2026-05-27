# HOW TO RUN THIS PROGRAM
# 1. Open your terminal or command prompt.
# 2. Navigate to the folder containing this file.
# 3. Execute the following command:
#    python exp1_analyzer.py or python3 exp1_analyzer.py
#
# REQUIRED DEPENDENCIES
# - Python 3.x installed on your system.
# - A file named "even.c" containing C source code must exist in this exact folder.

# Set the name of the input source file to read
INPUT_FILE = "even.c"

# Set the name of the output text file to create
OUTPUT_FILE = "output.txt"

# Define a set containing standard C language keywords for validation
C_KEYWORDS = {
    "int", "float", "double", "char", "void",
    "if", "else", "while", "for", "do",
    "switch", "case", "break", "continue",
    "return", "static", "const", "struct",
    "typedef", "union", "enum", "extern",
    "unsigned", "signed", "long", "short",
    "sizeof", "goto", "default"
}

# Initialize global counters for structural statistics
line_count = 0
space_count = 0
capital_letters = 0
small_letters = 0
keyword_count = 0

# Initialize an empty dictionary to store the frequency of each keyword
keyword_freq = {}

print(f"Reading and analyzing {INPUT_FILE}")

try:
    # Open the input source file in read-only mode
    with open(INPUT_FILE, "r") as file:
        
        # Read the file line by line
        for line in file:
            line_count += 1
            
            # Read each line character by character
            for char in line:
                # Check for blank spaces
                if char == " ":
                    space_count += 1
                # Check for uppercase letters
                elif char.isupper():
                    capital_letters += 1
                # Check for lowercase letters
                elif char.islower():
                    small_letters += 1

            # Remove brackets, semicolons, and commas to isolate actual words
            cleaned_line = line.replace("(", " ").replace(")", " ")\
                               .replace(";", " ").replace(",", " ").replace("{", " ").replace("}", " ")
            
            # Split the cleaned line by whitespace into a list of strings
            words = cleaned_line.split()

            # Check each isolated word against our C keyword set
            for word in words:
                if word in C_KEYWORDS:
                    keyword_count += 1
                    # Increment the specific keyword count in our frequency tracking dictionary
                    keyword_freq[word] = keyword_freq.get(word, 0) + 1

    # Open the output file in write mode to store results
    with open(OUTPUT_FILE, "w") as file:
        file.write("LEXICAL ANALYSIS REPORT\n\n")
        file.write(f"Total Lines: {line_count}\n")
        file.write(f"Blank Spaces: {space_count}\n")
        file.write(f"Capital Letters: {capital_letters}\n")
        file.write(f"Small Letters: {small_letters}\n")
        file.write(f"Total C Keywords: {keyword_count}\n\n")
        
        file.write("Keyword Breakdown Frequencies\n")
        # Write individual keyword occurrences to the file if any were found
        if keyword_freq:
            for kw, freq in keyword_freq.items():
                file.write(f"Keyword {kw} appears {freq} time(s)\n")
        else:
            file.write("No standard C keywords identified\n")

    print(f"Metrics compiled perfectly Review results in {OUTPUT_FILE}")

# Handle errors gracefully if the specified input file is missing
except FileNotFoundError:
    print(f"Could not find {INPUT_FILE} Please verify that you created the file in this directory")
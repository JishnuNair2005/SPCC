# HOW TO RUN THIS PROGRAM
# 1. Open your terminal or command prompt.
# 2. Navigate to the folder containing this file.
# 3. Execute the following command:
#    python pass1.py or python3 pass1.py
#
# REQUIRED DEPENDENCIES
# - Python 3.x installed on your system.
# - A file named "input.txt" containing assembly code must exist in this folder.

# Opcode Table storing mnemonic classes and their respective machine opcodes
OPTAB = {
    "STOP": ("IS", 0), "ADD": ("IS", 1), "SUB": ("IS", 2),
    "MOVER": ("IS", 4), "MOVEM": ("IS", 5),
    "DC": ("DL", 1), "DS": ("DL", 2),
    "START": ("AD", 1), "END": ("AD", 2),
    "ORIGIN": ("AD", 3), "LTORG": ("AD", 4)
}

# Register table mapping string representations to numeric codes
REG = {"AREG": 1, "BREG": 2, "CREG": 3}

# Initialize global data structures and counters
LC = 0
SYMTAB = {}
LITTAB = []
POOLTAB = [0]
IC = []

def process_literal_pool():
    # Helper function to assign memory addresses to all unresolved literals in the current pool
    global LC
    start_index = POOLTAB[-1]
    for i in range(start_index, len(LITTAB)):
        if LITTAB[i][1] == -1:
            LITTAB[i][1] = LC
            LC += 1
    # Establish the starting boundary index for the next upcoming literal pool
    POOLTAB.append(len(LITTAB))

print("Processing Pass 1 of the Assembler")

try:
    with open("input.txt", "r") as f:
        lines = f.readlines()

    for line in lines:
        parts = line.replace(",", " ").split()
        if not parts:
            continue

        # Handle Assembler Directive: START
        if parts[0] == "START":
            LC = int(parts[1])
            IC.append(f"{LC} (AD,01) (C,{LC})")

        # Handle Assembler Directive: END
        elif parts[0] == "END":
            process_literal_pool()
            IC.append(f"{LC} (AD,02)")

        # Handle Assembler Directive: ORIGIN
        elif parts[0] == "ORIGIN":
            LC = int(parts[1])
            IC.append(f"{LC} (AD,03) (C,{LC})")

        # Handle Assembler Directive: LTORG
        elif parts[0] == "LTORG":
            process_literal_pool()
            IC.append(f"{LC} (AD,04)")

        # Handle Instructions, Declarative statements, or Label definitions
        else:
            # If the first string token is not an operation mnemonic, it is a Label definition
            if parts[0] not in OPTAB:
                symbol = parts[0]
                if symbol not in SYMTAB:
                    SYMTAB[symbol] = LC
                parts = parts[1:]

            opcode = parts[0]

            # Handle Declarative Statement: Define Constant (DC)
            if opcode == "DC":
                IC.append(f"{LC} (DL,01) (C,{parts[1]})")
                LC += 1

            # Handle Declarative Statement: Define Storage (DS)
            elif opcode == "DS":
                IC.append(f"{LC} (DL,02) (C,{parts[1]})")
                LC += int(parts[1])

            # Handle Imperative Statements (Executable Machine Instructions)
            else:
                reg_code = REG.get(parts[1], 0)
                operand = parts[2]

                # Evaluate if the operand string is a literal expression
                if operand.startswith("="):
                    lit_value = operand.strip("='")
                    LITTAB.append([lit_value, -1])
                    lit_index = len(LITTAB) - 1
                    IC.append(f"{LC} (IS,{OPTAB[opcode][1]:02}) (R,{reg_code}) (L,{lit_index})")
                
                # Treat operand as a normal symbolic variable identifier
                else:
                    if operand not in SYMTAB:
                        SYMTAB[operand] = -1
                    sym_index = list(SYMTAB.keys()).index(operand)
                    IC.append(f"{LC} (IS,{OPTAB[opcode][1]:02}) (R,{reg_code}) (S,{sym_index})")
                LC += 1

    # Save output data structures to their respective system log files
    with open("symtab.txt", "w") as f:
        for i, (sym, addr) in enumerate(SYMTAB.items()):
            f.write(f"{i} {sym} {addr}\n")

    with open("littab.txt", "w") as f:
        for i, (lit, addr) in enumerate(LITTAB):
            f.write(f"{i} {lit} {addr}\n")

    with open("pooltab.txt", "w") as f:
        for i, val in enumerate(POOLTAB):
            f.write(f"{i} {val}\n")

    with open("intermediate.txt", "w") as f:
        for line in IC:
            f.write(line + "\n")

    print("PASS 1 completed successfully")

except FileNotFoundError:
    print("Error: The source file input.txt was not found in this folder")
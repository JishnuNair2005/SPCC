# HOW TO RUN THIS PROGRAM
# 1. Open your terminal or command prompt.
# 2. Navigate to the folder containing this file.
# 3. Execute the following command:
#    python pass2.py or python3 pass2.py
#
# REQUIRED DEPENDENCIES
# - Python 3.x installed on your system.
# - Files "intermediate.txt", "symtab.txt", and "littab.txt" must exist in this folder.

print("Starting Pass 2")

SYMTAB = {}
LITTAB = {}

# Load the symbol table into memory mapping the index to its absolute address
with open("symtab.txt", "r") as f:
    for line in f:
        line = line.strip()
        if not line:
            continue
        index, sym, addr = line.split()
        SYMTAB[int(index)] = int(addr)

# Load the literal table into memory mapping the index to its absolute address
with open("littab.txt", "r") as f:
    for line in f:
        line = line.strip()
        if not line:
            continue
        index, lit, addr = line.split()
        LITTAB[int(index)] = int(addr)

machine_code = []

# Read and process the intermediate code line by line
with open("intermediate.txt", "r") as f:
    lines = f.readlines()

for line in lines:
    parts = line.split()
    if not parts:
        continue

    # Process Imperative Statements (Executable instructions)
    if "(IS," in line:
        LC = parts[0]
        opcode = parts[1][4:6]
        reg = parts[2][3:-1]
        
        # If the instruction operand references a symbol index
        if "(S," in line:
            sym_index = int(parts[3][3:-1])
            addr = SYMTAB[sym_index]
            
        # If the instruction operand references a literal index
        elif "(L," in line:
            lit_index = int(parts[3][3:-1])
            addr = LITTAB[lit_index]
            
        else:
            addr = 0
            
        # Append the formatted machine instruction row
        machine_code.append(f"{LC} {opcode} {reg} {addr}")
        
    # Process Declarative Statement: Define Constant (DC)
    elif "(DL,01)" in line:
        LC = parts[0]
        value = parts[2][3:-1]
        machine_code.append(f"{LC} 00 0 {value}")

# Write the final compiled execution records to the machine code text file
with open("machinecode.txt", "w") as f:
    for line in machine_code:
        f.write(line + "\n")

print("Machine code generated successfully")
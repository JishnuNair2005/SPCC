# HOW TO RUN THIS PROGRAM
# 1. Open your terminal or command prompt.
# 2. Navigate to the folder containing this file.
# 3. Execute the following command:
#    python macro_processor.py or python3 macro_processor.py
#
# REQUIRED DEPENDENCIES
# - Python 3.x installed on your system.
# - A file named "input.txt" containing macro definitions must exist in this folder.

def pass1():
    # Setup global tracking tables for storing macro names, definitions, and arguments
    mnt = {}
    mdt = []
    ala = {}
    program = []
    
    with open("input.txt", "r") as f:
        lines = f.readlines()
        
    i = 0
    while i < len(lines):
        line = lines[i].strip()
        
        # When a new MACRO keyword flag is discovered
        if line.startswith("MACRO"):
            parts = line.split()
            macro_name = parts[1]
            params = parts[2:]
            
            # Record macro entry address metadata and formal arguments list
            mnt[macro_name] = len(mdt)
            ala[macro_name] = params
            i += 1
            
            # Map macro body variables into clean positional parameters until MEND tag
            while not lines[i].strip().startswith("MEND"):
                def_line = lines[i].strip()
                for index, param in enumerate(params):
                    def_line = def_line.replace(param, f"#{index + 1}")
                mdt.append(def_line)
                i += 1
            mdt.append("MEND")
        else:
            if line != "":
                program.append(line)
        i += 1
        
    return mnt, mdt, ala, program

def print_ala_pass2(macro_name, formal_params, actual_args):
    # Formats and displays actual run-time parameters mapped to formal variables
    print(f"\nALA (Pass 2) for {macro_name}")
    print("{:<10} {:<20} {:<20}".format("Position", "Formal Parameter", "Actual Argument"))
    for i in range(len(actual_args)):
        print("{:<10} {:<20} {:<20}".format(f"#{i+1}", formal_params[i], actual_args[i]))

def expand_macro(macro_name, arguments, mnt, mdt, ala):
    expanded_code = []
    formal_params = ala[macro_name]
    
    print_ala_pass2(macro_name, formal_params, arguments)
    
    mdt_index = mnt[macro_name]
    i = mdt_index
    
    # Process code body lines substituting standard variables with runtime parameters
    while mdt[i] != "MEND":
        line = mdt[i]
        for idx, arg in enumerate(arguments):
            line = line.replace(f"#{idx+1}", arg)
        expanded_code.append(line)
        i += 1
        
    return expanded_code

def pass2(mnt, mdt, ala, program):
    final_output = []
    
    for line in program:
        parts = line.split()
        
        # Expand macro calls when matching identifiers are tracked within MNT
        if len(parts) > 0 and parts[0] in mnt:
            macro_name = parts[0]
            arguments = parts[1:]
            
            expanded = expand_macro(macro_name, arguments, mnt, mdt, ala)
            temp_output = []
            
            # Handle depth expansion if nested macro definitions exist inside instructions
            for exp_line in expanded:
                exp_parts = exp_line.split()
                if len(exp_parts) > 0 and exp_parts[0] in mnt:
                    nested_expanded = expand_macro(exp_parts[0], exp_parts[1:], mnt, mdt, ala)
                    temp_output.extend(nested_expanded)
                else:
                    temp_output.append(exp_line)
                    
            final_output.extend(temp_output)
        else:
            final_output.append(line)
            
    return final_output

# Execution control routine
mnt, mdt, ala, program = pass1()

print("MNT")
print("{:<15} {:<10}".format("Macro Name", "MDT Index"))
for key, value in mnt.items():
    print("{:<15} {:<10}".format(key, value))

print("\nMDT")
print("{:<10} {:<30}".format("Index", "Definition"))
for index, line in enumerate(mdt):
    print("{:<10} {:<30}".format(index, line))

print("\nALA (Pass 1)")
print("{:<15} {:<30}".format("Macro Name", "Parameters"))
for key, value in ala.items():
    print("{:<15} {:<30}".format(key, ", ".join(value)))

expanded_program = pass2(mnt, mdt, ala, program)

print("\nExpanded Code")
for line in expanded_program:
    print(line)
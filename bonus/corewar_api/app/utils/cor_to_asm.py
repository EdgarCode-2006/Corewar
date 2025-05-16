EXEC_MAGIC = 0xea83f3
PROG_NAME_LENGTH = 128
COMMENT_LENGTH = 2048

T_DIR = 2
T_IND = 3
T_REG = 1

label = ["zjmp", "fork", "lfork", "sti", "ldi", "lldi"]
label_address = []
instruction = []

op_tab = [
    {"name": "live", "args_count": 1, "args_types": [T_DIR], "opcode": 0x01, "coding_byte": 0, "size": 4, "cycles": 10, "description": "alive"},
    {"name": "ld", "args_count": 2, "args_types": [T_DIR | T_IND, T_REG], "opcode": 0x02, "coding_byte": 1, "size": 4, "cycles": 5, "description": "load"},
    {"name": "st", "args_count": 2, "args_types": [T_REG, T_IND | T_REG], "opcode": 0x03, "coding_byte": 1, "size": 4, "cycles": 5, "description": "store"},
    {"name": "add", "args_count": 3, "args_types": [T_REG, T_REG, T_REG], "opcode": 0x04, "coding_byte": 1, "size": 4, "cycles": 10, "description": "addition"},
    {"name": "sub", "args_count": 3, "args_types": [T_REG, T_REG, T_REG], "opcode": 0x05, "coding_byte": 1, "size": 4, "cycles": 10, "description": "soustraction"},
    {"name": "and", "args_count": 3, "args_types": [T_REG | T_DIR | T_IND, T_REG | T_IND | T_DIR, T_REG], "opcode": 0x06, "coding_byte": 1, "size": 4, "cycles": 6, "description": "and"},
    {"name": "or", "args_count": 3, "args_types": [T_REG | T_IND | T_DIR, T_REG | T_IND | T_DIR, T_REG], "opcode": 0x07, "coding_byte": 1, "size": 4, "cycles": 6, "description": "or"},
    {"name": "xor", "args_count": 3, "args_types": [T_REG | T_IND | T_DIR, T_REG | T_IND | T_DIR, T_REG], "opcode": 0x08, "coding_byte": 1, "size": 4, "cycles": 6, "description": "xor"},
    {"name": "zjmp", "args_count": 1, "args_types": [T_DIR], "opcode": 0x09, "coding_byte": 0, "size": 2, "cycles": 20, "description": "jump if zero"},
    {"name": "ldi", "args_count": 3, "args_types": [T_REG | T_DIR | T_IND, T_DIR | T_REG, T_REG], "opcode": 0x0A, "coding_byte": 1, "size": 2, "cycles": 25, "description": "load index"},
    {"name": "sti", "args_count": 3, "args_types": [T_REG, T_REG | T_DIR | T_IND, T_DIR | T_REG], "opcode": 0x0B, "coding_byte": 1, "size": 2, "cycles": 25, "description": "store index"},
    {"name": "fork", "args_count": 1, "args_types": [T_DIR], "opcode": 0x0C, "coding_byte": 0, "size": 2, "cycles": 800, "description": "fork"},
    {"name": "lld", "args_count": 2, "args_types": [T_DIR | T_IND, T_REG], "opcode": 0x0D, "coding_byte": 1, "size": 4, "cycles": 10, "description": "long load"},
    {"name": "lldi", "args_count": 3, "args_types": [T_REG | T_DIR | T_IND, T_DIR | T_REG, T_REG], "opcode": 0x0E, "coding_byte": 1, "size": 2, "cycles": 50, "description": "long load index"},
    {"name": "lfork", "args_count": 1, "args_types": [T_DIR], "opcode": 0x0F, "coding_byte": 0, "size": 2, "cycles": 1000, "description": "long fork"},
    {"name": "aff", "args_count": 1, "args_types": [T_REG], "opcode": 0x10, "coding_byte": 1, "size": 4, "cycles": 2, "description": "aff"},
]

def get_value(read, pc, size):
    value = 0
    for _ in range(size):
        value = (value << 8) | read[pc]
        pc += 1
    return value, pc

def fill_label_address(pc, addr):
    for label in label_address:
        if label["label_address"] == addr:
            label["label_call"].append(pc)
            return
    label_address.append({"label_address": addr, "label_call": [pc]})

def write_instructions(op, read, pc):
    if pc >= len(read):
        return -1
    temp = pc
    pc += 1
    name = op["name"]
    instruction.append({"name": name, "address": temp})
    if op["coding_byte"] == 0:
        value, pc = get_value(read, pc, op["size"])
        if name in label:
            if value >= (1 << (op["size"] * 8 - 1)):
                value = value - (1 << (op["size"] * 8))
            fill_label_address(pc - 1, temp + value)
        instruction.append({"name": f"%{value}", "address": pc - 1})
        return pc

    coding_bytes = read[pc]
    pc += 1
    for i in range(3):
        type_val = (coding_bytes >> (6 - 2 * i) & 0x03)
        if (type_val & op["args_types"][i]) == 0:
            return -1
        if type_val == T_REG:
            value, pc = get_value(read, pc, T_REG)
            instruction.append({"name": f"r{value}", "address": pc})
        elif type_val == T_IND:
            value, pc = get_value(read, pc, 2)
            instruction.append({"name": f"{value}", "address": pc})
        elif type_val == T_DIR:
            value, pc = get_value(read, pc, op["size"])
            if name in label:
                if value >= (1 << (op["size"] * 8 - 1)):
                    value = value - (1 << (op["size"] * 8))
                fill_label_address(pc, temp + value)
            instruction.append({"name": f"%{value}", "address": pc})
        if pc >= len(read) or (i + 1 == op["args_count"]):
            break
    if pc >= len(read):
        return -1
    return pc

def get_op(instruction_byte):
    for op in op_tab:
        if op["opcode"] == instruction_byte:
            return op
    return None

def check_exec_magic(read, pc):
    value = 0
    for _ in range(4):
        value = (value << 8) | read[pc]
        pc += 1
    return value == EXEC_MAGIC, pc

def read_name(read, pc):
    name = ""
    for _ in range(PROG_NAME_LENGTH):
        if read[pc] != 0:
            name += chr(read[pc])
        pc += 1
    return name, pc

def padding(read, pc):
    for _ in range(4):
        if read[pc] == 0:
            pc += 1
    return pc

def get_prog_size(read, pc):
    size = 0
    for _ in range(4):
        size = (size << 8) | read[pc]
        pc += 1
    return (size if size != 0 else -1), pc

def get_comment(read, pc):
    comment = ""
    for _ in range(COMMENT_LENGTH):
        if read[pc] != 0:
            comment += chr(read[pc])
        pc += 1
    return comment, pc

def create_file(output_file, name, comment):
    with open(output_file, "w") as f:
        f.write(f'.name\t"{name}"\n')
        f.write(f'.comment\t"{comment}"\n\n')
        i = 0
        while i < len(instruction):
            name = instruction[i]["name"]
            line = ("" if "label" in name else "\t") + name
            for op in op_tab:
                if name.endswith(op["name"]):
                    args = []
                    for _ in range(op["args_count"]):
                        i += 1
                        args.append(instruction[i]["name"])
                    line += "\t" + ", ".join(args) + "\n"
                    break
            f.write(line)
            i += 1

def cor_to_asm(temp_file):
    global instruction, label_address
    instruction = []
    label_address = []

    with open(temp_file, "rb") as f:
        read = f.read()

    try:
        pc = 0
        is_valid, pc = check_exec_magic(read, pc)
        if not is_valid:
            raise ValueError("Invalid magic header")

        name, pc = read_name(read, pc)
        pc = padding(read, pc)
        prog_size, pc = get_prog_size(read, pc)
        if prog_size == -1:
            raise ValueError("Invalid program size")
        comment, pc = get_comment(read, pc)
        pc = padding(read, pc)

        while pc < len(read):
            op = get_op(read[pc])
            if op:
                pc = write_instructions(op, read, pc)
                if pc < 0:
                    raise ValueError("Invalid syntax during instructions")
            else:
                break

        index = 0
        for addr in label_address:
            for instr in instruction:
                if instr["address"] == addr["label_address"]:
                    for op in op_tab:
                        if instr["name"] == op["name"]:
                            instr["name"] = f"label{index}:\n\t{instr['name']}"
                            for call in addr["label_call"]:
                                for i in instruction:
                                    if i["address"] == call:
                                        i["name"] = f"%:label{index}"
                            index += 1
        output = temp_file.replace(".cor", ".s")
        create_file(output, name, comment)
        return output

    except Exception as e:
        print(f"Exception during cor_to_asm: {e}")
        return None
# 🏆 Corewar Virtual Machine

![Corewar Banner](bonus/Corewar.png) 

## 🌟 Introduction
Welcome to **Corewar**, a virtual battlefield where compiled champions fight for memory dominance! This project implements a virtual machine that loads and executes bytecode programs in a shared memory arena, with the last surviving champion declared winner.

## Compilation
```bash
make
./corewar [-dump nbr_cycle] [[-n prog_number] [-a load_address] prog_name]
```

## Testing
```bash
make tests_run
```

## 📜 Complete Instruction Set

| Hex | Mnemonic | Parameters | Description | Modifies Carry | Cycles |
|-----|----------|------------|-------------|----------------|--------|
| 0x01 | `live`   | 1 (4B num) | Declares player is alive | ❌ | 10 |
| 0x02 | `ld`     | 2 (val, reg) | Loads value into register | ✔️ | 5 |
| 0x03 | `st`     | 2 (reg, reg/ind) | Stores register value | ❌ | 5 |
| 0x04 | `add`    | 3 (reg, reg, reg) | Adds two registers | ✔️ | 10 |
| 0x05 | `sub`    | 3 (reg, reg, reg) | Subtracts two registers | ✔️ | 10 |
| 0x06 | `and`    | 3 (val, val, reg) | Bitwise AND | ✔️ | 6 |
| 0x07 | `or`     | 3 (val, val, reg) | Bitwise OR | ✔️ | 6 |
| 0x08 | `xor`    | 3 (val, val, reg) | Bitwise XOR | ✔️ | 6 |
| 0x09 | `zjmp`   | 1 (ind) | Jumps if carry=1 | ❌ | 20 |
| 0x0A | `ldi`    | 3 (val/reg, val/reg, reg) | Load with index | ✔️ | 25 |
| 0x0B | `sti`    | 3 (reg, val/reg, val/reg) | Store with index | ❌ | 25 |
| 0x0C | `fork`   | 1 (ind) | Creates new process | ❌ | 800 |
| 0x0D | `lld`    | 2 (val, reg) | Long load (no IDX_MOD) | ✔️ | 10 |
| 0x0E | `lldi`   | 3 (val/reg, val/reg, reg) | Long load index | ✔️ | 50 |
| 0x0F | `lfork`  | 1 (ind) | Long fork (no IDX_MOD) | ❌ | 1000 |
| 0x10 | `aff`    | 1 (reg) | Displays ASCII character | ❌ | 2 |

### Key:
- **Parameters**:
  - `reg`: Register (r1-r16)
  - `val`: Register/direct/indirect value
  - `ind`: Index value (PC + offset % IDX_MOD)
- **IDX_MOD**: 512 (defined in op.h)
- **REG_SIZE**: 4 bytes
- **Carry**: Set to 1 if result=0, else 0

# 🏆 Corewar Web Arena

![Corewar Banner](https://via.placeholder.com/1200x400?text=Corewar+Web+Arena) *Replace with actual screenshot of your app*

## 🌟 Introduction
Welcome to the **Corewar Web Arena** - an interactive platform where you can build, convert, and battle Corewar champions in multiplayer virtual arenas! This Streamlit-powered application combines the classic Corewar experience with modern web functionality.

🔗 **Live App**: [http://82.66.93.2:12345](http://82.66.93.2:12345)  
📚 **API Docs**: [http://82.66.93.2:8000/docs](http://82.66.93.2:8000/docs)

## ✨ Key Features

### 👥 User Management
- **Create accounts** to save your champions and battle history
- **Admin functionality** to manage users
- Secure authentication system

### 🔄 File Conversion Tools
- **Assembly → Bytecode**: Convert `.s` files to executable `.cor` format
- **Bytecode → Assembly**: Reverse engineer `.cor` back to `.s` for editing
- Validation to ensure champion compatibility

### 🎮 Multiplayer Battle System
- **Create battle rooms** with custom parameters
- **Join existing arenas** to challenge other players
- **Shared memory space** where champions compete in real-time
- **Automatic winner detection** (last surviving champion wins)

### ⚙️ Backend Infrastructure
- **FastAPI backend** with RESTful endpoints
- **SQLite database** for persistent data storage
- **Documented API** for developers

## 🚀 Getting Started

### Web Access
Simply visit: [http://82.66.93.2:12345](http://82.66.93.2:12345)

### Typical User Flow
1. **Register** your account
2. **Convert** champion files between formats
3. **Create** or **join** a battle room
4. **Upload** your `.cor` champion
5. **Celebrate** your victory!

## 🛠️ Technical Architecture

### Frontend
- Built with **Streamlit** (Python)
- Responsive web interface
- Real-time battle visualization

### Backend
- **FastAPI** RESTful service
- **SQLite** database for:
  - User accounts
  - Champion storage
  - Battle history
- Corewar virtual machine integration

### API Documentation
Our comprehensive API documentation is available at:  
[http://82.66.93.2:8000/docs](http://82.66.93.2:8000/docs)

## 📌 Future Enhancements
- [ ] Leaderboard system
- [ ] Social features (friends, challenges)
- [ ] Tournament mode

**Ready to battle?** [Enter the Arena Now!](http://82.66.93.2:12345)

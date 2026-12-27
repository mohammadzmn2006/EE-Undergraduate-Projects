# 16-PARS — 16-Bit Single-Cycle RISC Processor with Global Predicated Execution

**Course:** Computer Structure and Microprocessors  
**Institution:** Department of Electrical Engineering, Sharif University of Technology  
**Term:** Spring / Summer 2026 (Second Semester 1404–1405)  
**Simulator:** [Digital](https://github.com/hneemann/Digital) (H. Neemann)

Design and gate/component-level implementation of **16-PARS**, a custom **16-bit, single-cycle Harvard RISC processor** modeled and verified in **Digital**. Inspired by the clean, fixed-width philosophy of RISC-V/MIPS and the **global predicated execution** mechanism of ARMv7, every 16-PARS instruction carries a 2-bit condition code (`CC`) that dynamically gates execution, register/memory writes, flag updates, and control-flow transfers within a single clock cycle.

---

## Directory Structure

```text
.
├── <CPU_Top>.dig       # Top-level 16-PARS processor schematic (matching the mandatory pin contract)
├── *.dig               # Hierarchical subcircuits (ALU, Register File, Control Unit, Condition Evaluator, etc.)
├── CS_Project (1).pdf  # Official ISA manual, microarchitecture guide & pin contract (Persian, 32 pages)
└── README.md
```

> **Note:** Replace `<CPU_Top>.dig` above with your exact top-level `.dig` filename. Keep all imported subcircuit `.dig` files in the same directory—Digital resolves subcircuit imports by filename rather than path.

---

## Architectural Specifications

| Feature | Specification |
| :--- | :--- |
| **Word Width** | 16-bit data and 16-bit fixed-length instructions |
| **Datapath** | Single-cycle (every instruction completes in 1 clock pulse) |
| **Memory Model** | **Harvard Architecture**, strictly **word-addressed** (no byte addressing) |
| **Instruction Memory (`IMEM`)** | ROM, `256 × 16-bit` words (**8-bit `PC`**) |
| **Data Memory (`DMEM`)** | RAM, `16-bit` word-addressed × `16-bit` data (driven directly by ALU output) |
| **General-Purpose Registers** | `8 × 16-bit` (`R0`–`R7`): `R0` (`ZERO`, hardwired `0`), `R1`–`R6` (general), `R7` (`RA`, link register) |
| **Opcode Space** | 16 opcodes (`4-bit`, fully populated) |
| **Conditional Execution** | Global 2-bit predication (`CC[15:14]`) across all 16 instructions |
| **Status Flags** | 4-bit register `{V, C, N, Z}` (updated only by R-type instructions with `S = 1`) |

---

## Register File & Flag Architecture

### General-Purpose Registers (`8 × 16-bit`)
- **`R0` (`ZERO`):** Always reads `0x0000`; writes are ignored (enforced externally via write-enable gating `WA != 0` and read-port `0`-MUXes when using Digital's built-in `RegisterFile`).
- **`R1`–`R6`:** General-purpose registers.
- **`R7` (`RA`):** Return-address register written automatically with zero-extended `PC + 1` on `JAL`.
- **Reset Behavior:** Synchronous active-high `RESET` clears **`PC`** and the **Flag Register** only; general-purpose registers are not reset (matching real RISC-V/ARM/x86 hardware).

### Status Flags (`FLAGS_OUT[3:0] = {V, C, N, Z}`)
- **`Z` (bit 0 — Zero):** Set to `1` when the ALU result equals `0x0000`.
- **`N` (bit 1 — Negative):** Equals the sign bit (`Result[15]`).
- **`C` (bit 2 — Carry):** Adder carry-out for `ADD`/`SUB`; forced to `0` for logical/shift instructions.
- **`V` (bit 3 — Signed Overflow):** Forced to `0` for logical/shift instructions; for arithmetic:
  - `ADD (Rd = Rs1 + Rs2)`: $V = (Rs1_{15} = Rs2_{15}) \land (Rd_{15} \neq Rs1_{15})$
  - `SUB (Rd = Rs1 - Rs2)`: $V = (Rs1_{15} \neq Rs2_{15}) \land (Rd_{15} \neq Rs1_{15})$

### Global Predicated Execution (`CC[15:14]`)
Every instruction is predicated by `CC`. If the condition evaluates to false (`cond_met = 0`), the instruction executes as a `NOP` (`PC ← PC + 1` with no register, memory, or flag side effects):

| `CC` | Mnemonic | Execution Condition | Typical Use |
| :---: | :---: | :--- | :--- |
| `00` | `AL` | Always (`1`) | Default unconditional execution |
| `01` | `EQ` | `Z = 1` | Equality / loop termination |
| `10` | `LT` | `N = 1` | Signed less-than comparison |
| `11` | `VS` | `V = 1` | Signed arithmetic overflow detection |

*There is no standalone `CMP` opcode; comparisons use `SUB R0, Rs1, Rs2, S` (discarding the result into `R0` while updating flags). Inverse conditions such as `NE` or `GE` are synthesized using a two-instruction skip/unconditional-branch idiom.*

---

## Instruction Set Architecture (ISA)

### 1. Instruction Formats (`16-bit`)
`CC` (`[15:14]`) and `OPCODE` (`[13:10]`) occupy fixed bit positions in all formats to simplify decoding:

| Format | Bits `15:14` | Bits `13:10` | Bits `9:7` | Bits `6:4` | Bits `3:1` | Bit `0` | Notes |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| **R** | `CC` | `OPCODE` | `Rd` | `Rs1` | `Rs2` | `S` | 7 ALU ops; only format with flag-enable `S` |
| **I** | `CC` | `OPCODE` | `Rd / Rs2` | `Rs1` | `imm4 [3:0]` ← | ← | `SW` reads store data from `bits 9:7` (`Rs2`) |
| **U** | `CC` | `OPCODE` | `Rd` | `imm7 [6:0]` ← | ← | ← | `MOVI` (sign-extended), `LUI` (`imm7 << 9`) |
| **B / J** | `CC` | `OPCODE` | `offset10 [9:0]` ← | ← | ← | ← | PC-relative target (`mod 256`) |
| **JR** | `CC` | `OPCODE` | `Rs1` | `reserved [6:0]` ← | ← | ← | **`Rs1` is in `bits 9:7`**, not `6:4` (requires 3-bit MUX) |
| **SYS** | `CC` | `OPCODE` | `reserved [9:0]` ← | ← | ← | ← | `1111` is strictly `NOP` (`PC ← PC + 1`) |

### 2. Complete Opcode Table

| Opcode | Mnemonic | Format | `S` Bit | Operation / Semantics |
| :---: | :---: | :---: | :---: | :--- |
| `0000` | `ADD` | R | Yes | `Rd = Rs1 + Rs2` |
| `0001` | `SUB` | R | Yes | `Rd = Rs1 - Rs2` *(basis of `CMP`)* |
| `0010` | `AND` | R | Yes | `Rd = Rs1 & Rs2` (`C = 0, V = 0`) |
| `0011` | `OR` | R | Yes | `Rd = Rs1 \| Rs2` (`C = 0, V = 0`) |
| `0100` | `XOR` | R | Yes | `Rd = Rs1 ^ Rs2` (`C = 0, V = 0`) |
| `0101` | `SHL` | R | Yes | Logical left shift of `Rs1` by `Rs2[3:0]` (`C = 0, V = 0`) |
| `0110` | `SHR` | R | Yes | Logical right shift of `Rs1` by `Rs2[3:0]` (`C = 0, V = 0`) |
| `0111` | `ADDI` | I | No | `Rd = Rs1 + sext(imm4)` |
| `1000` | `LW` | I | No | `Rd = DMEM[Rs1 + sext(imm4)]` |
| `1001` | `SW` | I | No | `DMEM[Rs1 + sext(imm4)] = Rs2` (`Rs2` from `bits 9:7`) |
| `1010` | `MOVI` | U | No | `Rd = sext(imm7)` *(signed 7-bit immediate, `−64..+63`)* |
| `1011` | `LUI` | U | No | `Rd[15:9] = imm7`, `Rd[8:0] = 0` *(multiples of 512)* |
| `1100` | `B` | B | No | If `CC`: `PC = (PC + 1 + sext(offset10)) mod 256` |
| `1101` | `JAL` | J | No | If `CC`: `R7 = zext16(PC + 1)`; `PC = (PC + 1 + sext(offset10)) mod 256` |
| `1110` | `JR` | JR | No | If `CC`: `PC = Rs1[7:0]` *(subroutine return via `JR R7`)* |
| `1111` | `NOP` | SYS | No | No operation (`PC = PC + 1`); `HALT` removed in revision |

### 3. Assembler Pseudo-Instructions
| Pseudo-Op | Expansion | Purpose |
| :--- | :--- | :--- |
| `CMP Rs1, Rs2` | `SUB R0, Rs1, Rs2, S` | Update flags without modifying any register |
| `MOV Rd, Rs` | `ADD Rd, Rs, R0` | Register-to-register copy |
| `RET` | `JR R7` | Return from subroutine |
| `HALT` | `Stop: B Stop` (`offset10 = -1`) | Program termination via self-branch |
| `LI Rd, #imm16` | `MOVI` / `LUI` / `LUI + ADDI` | Load immediate (supports boundary constants such as `0x8000` via `LUI Rd, 0x40` and `0x7FFF` via `LUI Rd, 0x40; ADDI Rd, Rd, -1`) |

---

## Single-Cycle Microarchitecture & Control Path

### Datapath Modules
1. **PC & Next-PC Logic:** 8-bit `PC` register, `PC + 1` incrementer, 8-bit branch/jump adder (`PC + 1 + offset10[7:0]`), and `PCSrc` MUX selecting between `PC + 1`, relative `Branch`/`JAL`, and `Rs1[7:0]` (`JR`).
2. **Instruction Memory (`IMEM`):** 8-bit addressed, 16-bit wide ROM.
3. **Register File (`8 × 16-bit`, 2 Read / 1 Write):**
   - **Read Port 1 Address MUX:** Selects `IR[9:7]` for `JR`, otherwise `IR[6:4]` (`Rs1`).
   - **Read Port 2 Address MUX (Debug + `SW`):** Selects `DBG_RSEL` when `DBG_EN = 1`; otherwise `IR[9:7]` for `SW` or `IR[3:1]` (`Rs2`) for R-type instructions. Read Port 2 output directly feeds `DBG_ROUT`.
   - **Write Address (`RegDst`) & Writeback (`WBSel`) MUXes:** `RegDst` selects `IR[9:7]` (`Rd`) or `R7` (`JAL`); `WBSel` selects `ALU`, `DMEM`, `LUI` (`{imm7, 9'b0}`), or `zext16(PC + 1)`.
4. **Sign-Extension Unit:** Independent sign-extenders for `imm4`, `imm7`, and `offset10` to 16 bits.
5. **16-Bit ALU + Flag Register:** Implements all 7 R-type ops (directly indexed by `OPCODE[2:0]`) and computes `{V, C, N, Z}` simultaneously.
6. **Condition Evaluator & Control Unit:**
   - **Control Store:** 16-entry ROM indexed by `OPCODE[3:0]` generating `RegW`, `RegDst`, `MemRd`, `MemWr`, `ALUSrcA`, `ALUSrcB`, `ALUFunc`, `WBSel`, `PCSrc`, and `FlagCapable`.
   - **Predication Gating:** Final control signals are gated with `cond_met`:
     - `RegW_final = RegW_table & cond_met`
     - `MemWr_final = MemWr_table & cond_met`
     - `FlagWrite_final = S_bit & FlagCapable & cond_met`
     - Non-sequential `PCSrc` (`Branch` / `JAL` / `JR`) reverts to `PC + 1` when `cond_met = 0`.
7. **Data Memory (`DMEM`):** 16-bit addressed, 16-bit wide RAM with a dedicated read-only debug inspection port (`DBG_MADDR` → `DBG_MOUT`).

---

## Mandatory Interface Contract (Auto-Grading Compliance)

### Top-Level Pins (Case-Sensitive)

| Pin Name | Direction | Width | Description |
| :--- | :---: | :---: | :--- |
| `CLK` | Input | 1 bit | System clock |
| `RESET` | Input | 1 bit | Synchronous active-high reset (clears `PC` and `Flags` only) |
| `DBG_RSEL` | Input | 3 bits | Register index (`0–7`) to inspect when `DBG_EN = 1` |
| `DBG_EN` | Input | 1 bit | `1` = Debug read mode (routes `DBG_RSEL` to Register File Read Port 2) |
| `DBG_MADDR` | Input | 16 bits | Data memory word address for debug inspection |
| `PC_OUT` | Output | 8 bits | Current Program Counter value |
| `IR_OUT` | Output | 16 bits | Raw 16-bit instruction currently fetched from `IMEM` |
| `FLAGS_OUT` | Output | 4 bits | Status flags ordered `{V, C, N, Z}` (`bit 3 = V` … `bit 0 = Z`) |
| `DBG_ROUT` | Output | 16 bits | Value of register `DBG_RSEL` (Register File Read Port 2 output) |
| `DBG_MOUT` | Output | 16 bits | Word content at `DMEM[DBG_MADDR]` |

### Memory Component Configuration
| Component | Required Label | `Program Memory` Flag | Data / Address Bits |
| :--- | :---: | :---: | :---: |
| Instruction ROM | `IMEM` | **Checked** | `16 / 8` |
| Data RAM | `DMEM` | Unchecked | `16 / 16` |
| Control Store ROM (if used) | Any other label | Unchecked | Custom |

---

## Example 16-PARS Assembly Program (`Sum 1..N`)

```asm
      MOVI R1, 10        ; R1 = N = 10
      MOVI R2, 0         ; R2 = sum = 0
      MOVI R3, 1         ; R3 = i = 1
Loop: CMP  R3, R1        ; SUB R0, R3, R1, S  (updates Z, N, C, V)
      B.LT Body          ; if i < N, execute loop body
      B.EQ Body          ; if i == N, execute final iteration
      B.AL Done          ; otherwise exit loop
Body: ADD  R2, R2, R3    ; sum += i
      ADDI R3, R3, 1     ; i++
      B.AL Loop
Done: SW   R2, 0(R0)     ; DMEM[0] = 55
      HALT               ; assembles to: Stop: B Stop
```

---

## Running & Simulating

1. Install **Java Runtime Environment (JRE 8+)** and download **[Digital](https://github.com/hneemann/Digital/releases)**.
2. Open the top-level `.dig` file in Digital (with all helper `.dig` subcircuits located in the same folder).
3. Load assembled 16-bit machine code into `IMEM` (or run automated Digital `.dig` test benches via Digital's CLI), pulse `RESET = 1` on a rising `CLK` edge, then set `RESET = 0` and step `CLK` to observe `PC_OUT`, `IR_OUT`, `FLAGS_OUT`, `DBG_ROUT`, and `DBG_MOUT`.

---

## References
- D. A. Patterson & J. L. Hennessy, *Computer Organization and Design: The Hardware/Software Interface*, 5th ed., Morgan Kaufmann, 2013.
- ARM Limited, *ARM Architecture Reference Manual (ARMv7-A/R)* — Conditional (Predicated) Instruction Execution.
- H. Neemann, *Digital: A Digital Logic Designer and Circuit Simulator*, GitHub.

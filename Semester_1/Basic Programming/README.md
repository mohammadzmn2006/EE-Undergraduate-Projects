# Mini-CLion — CLion-Inspired Lightweight C++ Desktop IDE

**Course:** Basic Programming (C++)  
**Institution:** Department of Electrical Engineering, Sharif University of Technology  
**Term:** Fall 2024 (Fall 1403)

A lightweight, **CLion-inspired** desktop C++ Integrated Development Environment built from scratch in **C++** using **SDL2**, **SDL2_ttf**, and the **Win32 API**. As outlined in the course project handbook (which uses **CLion** as the reference IDE), this project implements a simplified CLion-like counterpart covering all three project phases: a syntax-highlighted code editor with file management, keyboard shortcuts and auto-completion, and a pre-compile static analyzer with code-optimization hints and `g++` build/run integration.

> *Educational project inspired by JetBrains CLion; built independently for coursework and not affiliated with or endorsed by JetBrains.*

---

## Directory Structure

```text
.
├── main (3).cpp      # Full Mini-CLion IDE implementation (1,975 lines, all 3 phases)
├── project (1).zip   # Archive containing project.pdf (33-page Persian handbook), TextEditor.cpp (240 lines), and compiler.cpp (108 lines)
└── README.md
```

> **Tip:** When compiling `main (3).cpp`, wrap the filename in quotes (or rename it locally to `main.cpp`).

---

## Implemented Features (`main (3).cpp`)

### 1. Graphical Editor & Syntax Highlighting
- **SDL2 GUI Window (`800×600`):** Custom desktop editor window with a blinking cursor (`500 ms`), mouse-wheel scrolling, and automatic scroll-to-cursor tracking (`ensureLastLineVisible`).
- **Dual Theme Modes (Dark / Light):** Toggleable via **View → Mode** (defaults to Dark Mode), using VS Code–inspired RGB palettes specified in the project handbook.
- **Syntax Highlighting (`renderTextWithSyntaxHighlighting`):** Colorizes `#include` directives, single-line comments (`//`), string/character literals (`"..."`, `'...'`), brackets (`()`, `{}`, `[]`), keywords, data types, numeric literals, and operators.
- **GUI Menu Bar & File Sidebar:**
  - **File:** `P New` (reset editor buffer), `P Save`, `Exit`
  - **Edit:** `Undo`, `Redo` (bounded stack with `MAX_UNDO_REDO = 5`)
  - **View:** `Mode` (toggle Light / Dark theme)
  - **Debug&Compile:** Runs the static analyzer and opens a dedicated `Errors` window (`1000×800`, close with `Esc` or window button)
  - **Run:** Saves the file, compiles with `g++`, and launches the executable in a new terminal window
  - **Save:** Saves the current buffer as a `.cpp` file on the Windows Desktop
  - **Right-hand File Panel (`200 px`):** Scans and lists saved `*.cpp` files on the Desktop (`GetSavedFiles` via Win32 `FindFirstFileA`).

### 2. Editing, Auto-Completion & Keyboard Shortcuts

| Shortcut / Key | Action |
| :--- | :--- |
| `Shift` + `Arrow Keys` | Extend text selection across characters or lines |
| `Ctrl + A` | Select all text |
| `Ctrl + C` / `Ctrl + X` | Copy / Cut selected text via SDL clipboard |
| `Ctrl + V` | Paste multi-line text from clipboard at cursor |
| `Ctrl + Z` | Undo last edit (also accessible via **Edit → Undo / Redo**) |
| `Ctrl + G` | Open **Go to Line** popup window and jump to target line |
| `Ctrl + S` | Save file to Desktop (prompts for filename on first save) |
| `Left Alt` | Prefix-based word auto-completion (`keywords`, `functions`, `datatypes`) |
| `(`, `[`, `{`, `"` | Auto-closes matching delimiter pair (`()`, `[]`, `{}`, `""`) |
| `Tab` / `Enter` / `Backspace` | Inserts 4 spaces / splits line / deletes character or merges lines |

### 3. Static Error Checking & Optimization Hints (`calldebug`)
Triggered from **Debug&Compile**, the analyzer inspects the editor buffer and reports issues and suggestions:
- **Bracket Matching (`checkParenthesesGlobal`):** Stack-based check for unmatched/mismatched `()`, `[]`, `{}` with line and column numbers.
- **Multi-Line Comments (`checkUnclosedComments`):** Detects unclosed `/* ... */` blocks.
- **Invalid Operators (`checkInvalidOperators`):** Regex detection for malformed operators (e.g., `+++`, `---`, `**`, `+==`, `<<>`).
- **Missing Semicolons (`checkSemicolon` / `needsSemicolon`):** Flags statements requiring a trailing `;`.
- **String Quote Validation (`checkStringDefinitions`):** Flags unquoted `string` assignments.
- **Typo Detection (`find_misspelled_words`):** Suggests fixes for pairwise character-swap typos in known C/C++ keywords and functions.
- **Function & Type Checks (`checkDataTypeFunctionErrors`, `extractIdentifiers`, `validateFunctionCalls`):** Flags misused data types before built-in names and checks argument counts for user-defined functions declared before `main()`.
- **Missing Header Checks:** Detects usage of `iostream`, `cmath`, `vector`, `map`, `set`, and `string` symbols without matching `#include` (recognizes `<bits/stdc++.h>`).
- **Code Optimization Suggestions:**
  - `suggestSwitchCaseOptimization`: Recommends converting sequential `if / else if (var == k)` chains (≥ 3 branches) into a `switch-case` block.
  - `suggestForLoopOptimization`: Recommends replacing consecutive `cout << k << endl;` statements (≥ 3 lines) with a `for` loop.

### 4. Supporting Files (Inside `project (1).zip`)
- **`project.pdf`:** Official 33-page Persian specification handbook covering Phases 1–3, syntax color palettes, and the GCC/Win32 appendix.
- **`TextEditor.cpp`:** Official starter SDL2 text editor template referenced in Section 2.9 of `project.pdf`.
- **`compiler.cpp`:** Standalone interactive CLI shell (`IDE> `) supporting `compile <filename>`, `run`, `runw`, `debug <filename>` (line-numbered preview), and `exit`.

---

## Build & Run (Windows / MinGW)

### Prerequisites
- **Windows** OS (required for `<windows.h>`, `<shlobj.h>`, `CSIDL_DESKTOP`, and `FindFirstFileA`)
- **MinGW / GCC (`g++`)** on your system `PATH`
- **SDL2** and **SDL2_ttf** development libraries

### Compile Commands
```bash
# Main Mini-CLion IDE
g++ "main (3).cpp" -o mini_clion.exe -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf
./mini_clion.exe

# Optional standalone CLI compiler wrapper (after extracting project (1).zip)
g++ compiler.cpp -o compiler.exe
./compiler.exe
```
*(Pass `-I<include_path>` and `-L<lib_path>` if SDL2 headers/libraries are not in your default MinGW directories.)*

---

## Environment Notes & Known Limitations
- **Font & Icon Paths:** `main (3).cpp` loads `C:\Windows\Fonts\consola.ttf` (required) and `C:/Users/IT/Downloads/logo.bmp` (optional window icon; missing icon logs a warning without crashing). Update these paths for your machine if needed.
- **File Save Location:** Files are saved directly to the Windows Desktop as `<filename>.cpp`.
- **Disabled / Partial Items:** `checkUndefinedVariables` is currently commented out in source; `Debug&Compile` opens the static analyzer `Errors` window (actual compilation runs via the **Run** button); repeated analyzer calls or edits may retain prior `recommendations` and `#include` tracking flags until restarted.

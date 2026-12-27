# SPICE-Inspired Object-Oriented Circuit Simulator (C++20 & Qt 6)

**Course:** Object-Oriented Programming (C++)  
**Institution:** Department of Electrical Engineering, Sharif University of Technology  
**Term:** Spring 2025 (Second Semester 1403–1404)  
**Instructors:** Dr. Arasteh, Dr. Shirali, Dr. Hashemi

A multi-phase **SPICE-inspired electrical circuit simulator** designed and implemented in **C++20** using **Object-Oriented Programming (OOP)** principles. Starting from a UML-based architectural blueprint (Phase 0), the project progresses to a **Modified Nodal Analysis (MNA)** command-line simulation engine (Phase 1), and culminates in a **graphical schematic editor, interactive waveform plotter, and JSON/subcircuit persistence layer** built with **Qt 6 (`Qt6::Widgets` & `Qt6::Charts`)** and **CMake** (Phase 2).

---

## Directory Structure

```text
.
├── Codes/                  # Qt 6 / CMake C++20 GUI source implementation
│   ├── CMakeLists.txt      # CMake 3.29+ configuration (C++20, Qt6::Widgets & Qt6::Charts)
│   ├── main.cpp            # QApplication entry point
│   ├── MainWindow.h        # Scene, Component hierarchy, SubCircuit, NetLabel & MainWindow declarations
│   ├── MainWindow.cpp      # Menus, schematic interactions, Qt Charts plotter, dialogs & file I/O
│   └── resources.qrc       # Qt resource manifest (component & probe PNG icons)
├── Phase_0/                # Phase 0 design documentation, UML class diagrams & specification
├── Phase_1/                # Phase 1 specification & CLI circuit-analysis deliverables
├── Phase_2/                # Phase 2 specification & GUI simulator deliverables
└── README.md
```

---

## Project Architecture & Phases

### Phase 0 — OOP Design & Architecture
- **Core Class Hierarchy:** Abstract `Element` / `Component` base class with polymorphic derived classes (resistor, capacitor, inductor, voltage/current sources), coordinated by `Circuit` and `Node` containers.
- **UML Modeling:** Class relationships capturing inheritance, composition, and dependency.
- **Design Patterns & Architecture:**
  - *Factory Method / Interpreter / Builder* for parsing SPICE-like circuit descriptions
  - *Bridge* pattern concept for decoupling linear-solver algorithms from the simulation core
  - *Command / MVC–MVP* separation for CLI interaction
  - Structured exception hierarchy (`SPICEException`, `ParsingException`, `CircuitException`, `AnalysisException`)
- **Bonus Design Studies:** *Observer* pattern for real-time GUI updates, *Memento* / serialization, plugin architecture (*Abstract Factory* / DI), *Singleton + Decorator* logging, and SQL/JSON persistence.

### Phase 1 — CLI Circuit Solver & Analysis Engine
- **Graph-Based Circuit Model:** Represents circuit nodes as vertices and elements as edges with unique identifiers, node endpoints, and component values (supporting SI prefixes such as `k`, `Meg`, `m`, `u`, `n`, and scientific notation).
- **Modified Nodal Analysis (MNA):** Formulates the system of linear equations incorporating node voltages ($V$) and independent voltage-source currents ($I$):

$$\begin{bmatrix} G & B \\ C & D \end{bmatrix} \begin{bmatrix} V \\ I \end{bmatrix} = \begin{bmatrix} J \\ E \end{bmatrix}$$

- **Numerical Solvers:**
  - **Linear Algebraic Systems:** Gaussian Elimination and LU Decomposition (for repeated DC/parametric/transient solves).
  - **Transient (Time-Domain) Analysis:** Backward Euler and Trapezoidal Rule discretization (validated against analytical/worked RC and RLC examples).
  - **Nonlinear Analysis:** Newton–Raphson iteration (e.g., Shockley diode model $i = I_S\left(e^{v_D / (nV_T)} - 1\right)$).
- **Supported Components & Sources:**
  - **Passive & Reference:** Resistor (`R`), Capacitor (`C`), Inductor (`L`), Ground (`GND`)
  - **Independent Sources:** DC Voltage (`VoltageSource`), DC Current (`CurrentSource`), Sinusoidal (`SIN`)
  - **Dependent Sources:** `VCVS` (`E`), `VCCS` (`G`), `CCVS` (`H`), `CCCS` (`F`)
  - **Optional / Bonus Elements:** Standard (`D`) and Zener (`Z`) Diodes; `VPULSE` waveform generator (step, square, triangular, composite)
- **CLI Commands & File Handling:**
  - Element entry & removal (`add ...`, `delete ...`)
  - Inspection & renaming (`.nodes`, `.list [component_type]`, `.rename node <old_name> <new_name>`)
  - Analysis output (`.print TRAN <Tstep> <Tstop> [<Tstart>] [<Tmaxstep>] ...` for node voltages `V(...)` and branch currents `I(...)`; *optional/bonus:* `.DC <SourceName> <StartValue> <EndValue> <Increment>`)
  - Schematic file menu (`-show existing schematics`, `NewFile <file_path>`, `return`)
- **Validation & Error Handling:** Checks for missing ground reference, disconnected circuits, zero/negative component values, undefined dependent-source controls, missing time-domain parameters, and duplicate node/component names.

### Phase 2 — Qt 6 Graphical Simulator, Plotter & Persistence
- **Object-Oriented Qt 6 GUI (`Qt6::Widgets`):** Built around `MainWindow` (`800×600`), a custom `MyScene` (`QGraphicsScene`, `2000×1000`), `QGraphicsView` with antialiasing and rubber-band selection, and a `25 px` background `GridItem`.
- **Polymorphic Component Hierarchy (`Component : QGraphicsPixmapItem`):**
  - Derived classes: `Resistor` (`1kΩ`), `Capacitor` (`100nF`), `Inductor` (`10mH`), `VoltageSource` (`5V`), `ACVoltageSource` (`1V 100Hz 0°`), `PhaseVoltageSource` (`1V 100Hz 0°`), `Diode` (`1N4148`), `Ground`, `Wire`, and `SubCircuit`.
  - Supports `25×25 px` grid snapping, automatic component numbering (`R1`, `C1`, `L1`, `V1`, `GND`), drag-and-drop movement, `90°` rotation, deletion, `Ctrl + Click` selection highlighting, and double-click value editing (with a dedicated amplitude/frequency/phase dialog for AC and Phase sources).
- **Graphical Schematic Editor & Shortcuts:**
  - Place components via the **Node Library** menu or keyboard shortcuts: `R` (Resistor), `C` (Capacitor), `L` (Inductor), `V` (Voltage Source), `D` (Diode), `G` (Ground), and `W` (toggle orthogonal **Wire Mode** with grid snapping and continuous segment chaining).
  - **Nodes & Net Labels (`NetLabel`):** Place numbered circuit nodes (`Add Node`) and movable net labels that automatically connect matching net names with green dashed lines.
  - **Probes (`ProbeType`):** Draggable `Voltage`, `Current`, and `Power` probe markers via the **Probes** menu.
- **Simulation Dialogs & Interactive Waveform Plotter (`Qt6::Charts`):**
  - Parameter dialogs under **Simulation** and **Run** for **Transient** (`t0`, `Stop Time`, `Maximum Timestep`), **AC Sweep** (`Start Frequency`, `Stop Frequency`, `Number of Steps`), and **Phase Sweep** (`Start Phase`, `Stop Phase`, `Base Frequency`, `Number of Steps`).
  - Dedicated **`Plots`** window (`900×600`, `QChartView` + `QLineSeries` + `QValueAxis`) capable of loading single or multiple two-column `.txt` simulation files (`Analysis → Plot`).
  - **Multi-Signal & Legend Controls:** 9-color default palette, custom color picker (`QColorDialog`), clickable bottom legend markers to toggle visibility, and `Clear All Signals`.
  - **Zoom & Cursor Measurement:** Toolbar with `Auto Zoom` (5% margin padding), `H+`, `H-`, `V+`, `V-`, rectangular rubber-band drag zoom, mouse-wheel zoom (`Shift` = X-axis, `Ctrl` = Y-axis), live hover coordinate readout (`X | Y`), and **Double Cursor** `ΔX` / `ΔY` measurement in the status bar.
- **One-Port Subcircuits (`SubCircuit : Component`):**
  - Groups selected components into a custom-painted two-terminal block with red ports displaying its name and Thévenin equivalent (`Vth`, `Rth`), alongside **Analyze Circuit** / **Create Subcircuit from Analysis** tools.
  - Saved in `subcircuits/<name>.sub` (`SUBCIRCUIT`, `TERMINALS`, `THEVENIN`, `NORTON` records) and auto-loaded into **Node Library → Subcircuits** at startup.
- **Application Menus & JSON Persistence (`QJsonDocument`):**
  - Top-level menus: `Simulation`, `Node Library` (including `Subcircuits`), `Run`, `File` (`New`, `Save`, `Load`, `Save/Load Subcircuit`, `Open Recent` auto-scanning `projects/*.json`), `Analysis → Plot`, `Scope`, `Probes`, plus direct `Rotate 90°` and `Delete Selected` actions.
  - Saves and restores schematic layouts, component properties, wires, nodes, net labels, and grid metadata in `.json` files via `QJsonDocument` / `QJsonArray` / `QJsonObject`.

---

## Dependencies & Build

### Prerequisites
- **CMake** `3.29+`
- **C++20** compiler (e.g., MinGW GCC on Windows, matching `Codes/CMakeLists.txt`)
- **Qt 6** (`6.9.1` tested) with **`Widgets`** and **`Charts`** components installed

### Build Commands (Windows / MinGW)
Update `CMAKE_PREFIX_PATH` in `Codes/CMakeLists.txt` to match your local Qt 6 installation path, then run:

```bash
cd Codes
cmake -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.9.1/mingw_64/lib/cmake"
cmake --build build
./build/untitled42.exe
```

*(On Linux/macOS, omit `-G "MinGW Makefiles"` and pass your local Qt 6 CMake prefix path.)*

---

## Notes
- While the Phase 2 course handbook suggests SDL2 and Cereal for the GUI/serialization stack, this implementation uses **Qt 6 (`Widgets` & `Charts`)** and **JSON (`QJsonDocument`)**.
- In the standalone `MainWindow.cpp` GUI code, `runTransientSimulation()`, `runACSimulation()`, `runPhaseSimulation()`, and Thévenin/Norton helpers use sample/placeholder formulas when run independently of the Phase 1 MNA solver; `Scope → Open Scope` is not wired to a slot, and `loadProjectFromFile()` does not yet reload `diode` or `subcircuit` entries.
- Icon paths in `MainWindow.h` / `MainWindow.cpp` currently reference `C:/Users/ASUS/CLionProjects/untitled42/resources/*.png` (7 PNGs are registered in `resources.qrc`; missing icons automatically fall back to light-gray rectangles).
- Phase specifications inside `Phase_0/`, `Phase_1/`, and `Phase_2/` are written in Persian (Sharif University of Technology EE Department, Spring 2025).

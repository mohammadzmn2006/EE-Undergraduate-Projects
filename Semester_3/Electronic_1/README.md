# AC-to-DC Converter (Voltage Doubler & Zener Regulator)

**Course:** Electronics I  
**Institution:** Department of Electrical Engineering, Sharif University of Technology  
**Term:** Fall 2025 (First Semester 1404–1405)

Design and LTspice simulation of a **3.5 V (peak), 1 kHz AC to 5 V DC converter** (Project 3 of the Electronics I course project). Because the sinusoidal input peak ($3.5\text{ V}$) is **lower** than the required $5\text{ V}$ DC output, the circuit uses a **Greinacher (Villard) half-wave voltage doubler** followed by a **Zener shunt voltage regulator** to step up, filter, and regulate the output across load and temperature variations.

---

## Directory Structure

```text
.
├── Project (3).pdf                                             # Official Electronics I project specification (Persian, 6 pages)
├── Project3_403110109_Mohammad.Zamani.Eskandari (2).zip        # Submission archive containing:
│   ├── project_403110109.asc                                   # LTspice schematic & simulation directives (Version 4.1)
│   ├── Project3_403110109_Mohammad.zamani.eskandari.pdf        # Final written project report (6 pages, Persian)
│   └── Project3_403110109_Mohammad.zamani.eskandari.docx       # Editable Word source of the report
└── README.md
```

---

## Design Specifications (Project 3)

| Parameter | Target Requirement |
| :--- | :--- |
| **AC Input ($V_{\text{in}}$)** | Sinusoidal, $V_p = 3.5\text{ V}$ (amplitude), $f = 1\text{ kHz}$ |
| **Nominal DC Output ($V_{\text{out}}$)** | $5\text{ V}$ (steady-state analysis) |
| **Output Voltage Ripple** | $\le 1\%$ |
| **Load Regulation** | $5.0\text{ V} \le V_{\text{out}} \le 5.2\text{ V}$ for $R_L \in [1\text{ k}\Omega,\, 5\text{ k}\Omega]$ |
| **Thermal Stability** | $4.9\text{ V} \le V_{\text{out}} \le 5.2\text{ V}$ for $T \in [20^\circ\text{C},\, 80^\circ\text{C}]$ at fixed $R_L = 1\text{ k}\Omega$ |
| **Allowed Active Components** | $2\times$ `1N4148` diodes, $1\times$ `UMZ5_1N` Zener diode (unlimited $R$, $C$) |

---

## Circuit Architecture & Components (`project_403110109.asc`)

### 1. Stage-by-Stage Operation
1. **Clamping & Voltage Doubling (`C1`, `D1`, `D2`, `C2`):**
   - During the negative half-cycle, `D1` conducts and clamps the intermediate node to ground, charging `C1` toward $V_p - V_D$.
   - During the positive half-cycle, the source voltage adds in series with the voltage stored across `C1`, forward-biasing `D2` and charging the filter capacitor `C2` toward:
   $$V_{C2,\text{no-load}} \approx 2V_p - 2V_D \approx 2(3.5\text{ V}) - 2(0.7\text{ V}) \approx 5.6\text{ V}$$
2. **Filtering (`C2`):** Large capacitance (`330 µF`) smooths the rectified output and suppresses steady-state ripple well below $1\%$.
3. **Shunt Regulation (`R1`, `D3`):** The `36 Ω` series resistor `R1` drops the excess voltage above breakdown while supplying sufficient reverse bias current to keep the `UMZ5_1N` Zener diode firmly in its breakdown region across the full $1\text{ k}\Omega\text{–}5\text{ k}\Omega$ load range.

### 2. Bill of Materials

| Designator | Part / Value | Role |
| :---: | :--- | :--- |
| `V1` | `SINE(0 3.5 1k)` | $3.5\text{ V}$ peak, $1\text{ kHz}$ AC input source |
| `C1` | `330 µF` (`0.33m`) | Clamping / charge-pump capacitor |
| `D1`, `D2` | `1N4148` ($\times 2$) | Fast switching diodes for clamping & rectification |
| `C2` | `330 µF` (`0.33m`) | Output filter / storage capacitor |
| `R1` | `36 Ω` | Zener current-limiting series resistor |
| `D3` | `UMZ5_1N` | Nominal $5.1\text{ V}$ Zener regulator diode |
| `R2` | `{Rvar}` ($1\text{ k}\Omega\text{–}5\text{ k}\Omega$) | Parameterized load resistor |

---

## Simulation Results (LTspice)

### 1. Load Regulation & Ripple Performance
*(Steady-state output measured across the required $1\text{ k}\Omega\text{–}5\text{ k}\Omega$ range; specification: $5.0\text{–}5.2\text{ V}$ and ripple $\le 1\%$.)*

| Load Resistance ($R_L$) | Average DC Output ($V_{\text{DC}}$) | Peak-to-Peak Ripple | Ripple (%) | Status |
| :---: | :---: | :---: | :---: | :---: |
| **1 kΩ** | `5.058 V` | `9.5 mV` | `0.18%` | Pass |
| **2.5 kΩ** | `5.084 V` | `1.2 mV` | `0.02%` | Pass |
| **5 kΩ** | `5.097 V` | `0.85 mV` | `0.016%` | Pass |

- Total DC variation from $1\text{ k}\Omega$ to $5\text{ k}\Omega$: **39 mV** (~0.77%), keeping the regulated output well inside `[5.0 V, 5.2 V]`.

### 2. Thermal Stability ($R_L = 1\text{ k}\Omega$, $20^\circ\text{C} \to 80^\circ\text{C}$)
*(Specification: $4.9\text{–}5.2\text{ V}$.)*

| Temperature ($T$) | Average DC Output ($V_{\text{DC}}$) | Status |
| :---: | :---: | :---: |
| **20 °C** | `5.073 V` | Pass |
| **50 °C** | `5.126 V` | Pass |
| **80 °C** | `5.164 V` | Pass |

- **Thermal behavior:** Increasing temperature lowers the forward drop of `1N4148` (increasing $I_S$ exponentially and raising the pre-regulator bus voltage) while the `UMZ5_1N` Zener exhibits a small positive temperature coefficient—resulting in a controlled total drift of **+91 mV** ($\approx +1.52\text{ mV}/^\circ\text{C}$), comfortably within `[4.9 V, 5.2 V]`.

---

## How to Run in LTspice

1. Extract `project_403110109.asc` from the submission archive and open it in **LTspice** (ensure the `UMZ5_1N` Zener model is available in your LTspice library).
2. **Load Sweep (active by default):**
   - `.tran 0 20 0 1m`
   - `.step param Rvar list 1k 3k 5k` *(update `3k` to `2.5k` to reproduce the exact intermediate point in the report table)*
3. **Temperature Sweep:**
   - Set `R2` to `1k`, comment out `.step param Rvar ...`, and uncomment `.step temp list 20 50 80` inside the schematic.
4. Run the simulation and probe the output node across `R2` in steady state.

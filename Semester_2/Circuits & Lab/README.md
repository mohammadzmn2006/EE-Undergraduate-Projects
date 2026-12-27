# Smart Ambient-Light LED Control Circuit (LM339 & LDR)

**Course:** Electrical Circuits & Laboratory  
**Institution:** Department of Electrical Engineering, Sharif University of Technology  
**Date:** September 2025 (15 Shahrivar 1404)

An analog hardware project implementing an **ambient-light-adaptive LED circuit** using a Light-Dependent Resistor (**LDR**) and an **LM339** quad voltage comparator on a solderless breadboard. As room illumination decreases, the circuit automatically drives the LED **ON**; under brighter ambient light, the LED turns **OFF**.

---

## Directory Structure

```text
.
├── پرژه درس مدار_261016_122349.pdf   # Official 2-page project specification (Persian)
├── محمد زمانی اسکندری (4).zip        # Full submission archive (~17.2 MB) containing:
│   ├── گزارش کار پروژه.pdf           # Written project report (5 pages, Persian)
│   ├── گزارش کار پروژه.docx          # Editable Word source of the report
│   ├── project-Ltspice.asc           # LTspice schematic capture (Version 4.1)
│   ├── شکل مدار.jpg                  # Close-up breadboard wiring photo
│   ├── شکل مدار از دور.jpg           # Full lab bench setup photo (JPS-303D power supplies)
│   └── فیلم پروژه.mp4                # Live demonstration video (~5.7 MB)
└── README.md
```

---

## Circuit Design & Operating Principle

The circuit uses **Comparator 2** inside an **LM339** DIP-14 quad comparator (chosen over a general-purpose `741` op-amp for simpler single-supply operation and compact wiring).

### Pin Mapping (LM339 — Comparator 2)
| Pin | Label | Connection |
| :---: | :--- | :--- |
| **3** | `VCC` | Main DC supply `V1` (`12 V`) |
| **12** | `GND` | Common circuit ground |
| **7** | `+Input 2` | Voltage-divider midpoint between `R1` (LDR) and `R2` (Potentiometer) |
| **6** | `-Input 2` | Reference threshold voltage `V2` (`10.5 V`) |
| **1** | `Output 2` | Open-collector output sinking current through `D1` (LED) + `R3` from `V1` |

### Voltage-Divider & Switching Logic
- **Divider input ($V_{+}$):** `R1` (LDR) is connected from `V1 (+12 V)` to pin 7, and `R2` (potentiometer) connects pin 7 to `GND`:

$$V_{+} = V_{1} \cdot \frac{R_{\text{pot}}}{R_{\text{LDR}} + R_{\text{pot}}}, \qquad V_{-} = V_{2} = 10.5\text{ V}$$

- **Bright ambient light:** $R_{\text{LDR}}$ decreases, raising $V_{+}$ above $V_{-}$ ($10.5\text{ V}$). Because the LM339 features an **open-collector** output, its internal output transistor stays **OFF** (high-impedance), blocking current through the LED → **LED OFF**.
- **Dark / dim environment:** $R_{\text{LDR}}$ increases, lowering $V_{+}$ below $V_{-}$. The LM339 output transistor turns **ON** and pulls pin 1 to `GND`, sinking current from `V1` through `R3` and `D1` → **LED ON**.
- **Threshold ratio:** For $V_{1} = 12\text{ V}$ and $V_{2} = 10.5\text{ V}$, switching occurs around:

$$\frac{R_{\text{LDR}}}{R_{\text{pot}}} > \frac{V_{1}}{V_{2}} - 1 \approx 0.143$$

---

## Hardware & Bill of Materials

| Component | Description / Role |
| :--- | :--- |
| **IC** | `LM339` quad voltage comparator (DIP-14) |
| **Sensor** | Light-Dependent Resistor (`LDR`) |
| **Control** | Rotary potentiometer (`R2`, divider tuning & threshold calibration) |
| **Resistor** | `10 kΩ` resistor (`R3`, current-limiting resistor listed in report) |
| **Indicator** | Blue `LED` (`D1`, active-low driven by LM339 open-collector output) |
| **Power Supplies** | Lab dual DC supplies (`JPS-303D Tracking Dual DC Power Supply`): `V1 ≈ 12.1 V` supply, `V2 = 10.5 V` reference |
| **Prototyping** | Solderless breadboard and jumper wires |

---

## Contents of Submission Archive
- **Schematic (`project-Ltspice.asc`):** Conceptual LTspice schematic documenting the physical pinout (`VCC`, `GND (12)`, `+input2 (7)`, `-input2 (6)`, `output2 (1)`), voltage divider (`R1`/`R2`), reference source (`V2 = 10.5 V`), and LED branch (`D1`/`R3`).
- **Experimental Photos:** Close-up breadboard implementation (`شکل مدار.jpg`) and full bench test setup with dual DC power supplies (`شکل مدار از دور.jpg`).
- **Demo Video (`فیلم پروژه.mp4`):** Live test showing LED response to changing ambient light levels.
- **Written Report (`گزارش کار پروژه.pdf` / `.docx`):** Five-page Persian lab report covering objectives, component selection, circuit notes, and experimental conclusions.

---

## Notes & Potential Enhancements
- **LTspice Simulation File:** `project-Ltspice.asc` uses LTspice's generic `opamp` symbol with LM339 pin labels and does not yet include numeric component values, a dedicated LM339 SPICE model, or `.tran`/`.dc` analysis directives. Replace the symbol with an LM339 subcircuit model and sweep `R1` (`.step param`) to run direct time/DC simulations.
- **Threshold Calibration:** The `10.5 V` reference (`V2`) is supplied by a second lab channel in this prototype; replacing it with a fixed resistor divider or potentiometer from `V1` allows single-supply standalone operation.
- **LED Current Check:** With `R3 = 10 kΩ` on a `12 V` rail and a typical blue LED ($V_f \approx 3\text{ V}$), the LED current is roughly $I \approx 0.9\text{ mA}$; a smaller resistor (e.g., `470 Ω–1 kΩ`) can be used for higher brightness in well-lit rooms.

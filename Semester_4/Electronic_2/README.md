# Multi-Stage Analog & Class-AB Audio Power Amplifier (LTspice)

**Course:** Electronics II  
**Institution:** Department of Electrical Engineering, Sharif University of Technology  
**Term:** Spring / Summer 2026 (Second Semester 1404–1405)  
**Simulator:** LTspice

End-to-end transistor-level design, biasing, feedback stabilization, and LTspice verification of a **discrete multi-stage analog amplifier** operating from $\pm 10\text{ V}$ rails under a strict **component-cost budget ($\le 200$ units)** and **zero-capacitor** topology:
- **Phase 1:** High-gain BJT/MOSFET differential voltage amplifier driving a $500\,\Omega$ load with active loads and current-mirror biasing.
- **Phase 2:** Complete closed-loop **Class-AB complementary push-pull audio power amplifier** driving a $50\,\Omega$ load with global series–shunt negative feedback ($\vert{}A_{v,\text{closed}}\vert{} \approx 20$), ultra-low THD (nominal and under bias-resistor noise injection), high input impedance, sub-ohm output resistance, PSRR testing, and real `.wav` audio signal amplification—meeting all baseline and **bonus** performance targets.

---

## Directory Structure

```text
.
├── Phase_1/
│   ├── Electronics_II_Project (1).pdf                  # Phase 1 specification, device models & cost script (Persian, 8 pages)
│   └── 403110109_mohaamadzamani_pph1 (2).zip           # Phase 1 submission archive containing:
│       ├── Ph1_#403110109.asc                          # LTspice schematic (open-loop voltage amplifier)
│       ├── Ph1_#403110109.pdf                          # Phase 1 LaTeX report (Persian)
│       └── Ph1_#403110109.tex                          # LaTeX source of Phase 1 report
├── Phase_2/
│   ├── Electronics_II_Project_Phase2.pdf               # Phase 2 specification & evaluation criteria (Persian, 17 pages)
│   └── 403110109_Elec_Project (1).zip                  # Phase 2 submission archive containing:
│       ├── shematic.asc                                # LTspice schematic (complete closed-loop power amplifier)
│       ├── template.pdf                                # Phase 2 final report (Persian, 29 pages)
│       ├── input.wav                                   # Audio test input (16-bit PCM, 48 kHz, 3.32 s)
│       └── output.wav                                  # Amplified LTspice audio output (16-bit PCM mono, 44.1 kHz, 8.00 s)
└── README.md
```

---

## Allowed Device Models & Component Cost Model

Both phases restrict active devices to the official course SPICE models (`L = 0.18 µm`, $\pm 10\text{ V}$ supplies):
- **NPN / PNP BJT:** `.model mynpn AKO: 2N3904 (bf=200)`, `.model mynp AKO: 2N3906 (bf=150)`
- **NMOS / PMOS:** `mynmos` ($K_p = 250\,\mu\text{A/V}^2$, $V_{t0} = 0.6\text{ V}$, $\lambda = 0.05$, $W = 100L$), `mypmos` ($K_p = 80\,\mu\text{A/V}^2$, $V_{t0} = -0.6\text{ V}$, $\lambda = 0.05$, $W = 50L$) *(at most one transistor allowed custom $W/L$ or $I_S$ scaling in Phase 1)*

| Element | MOSFET | BJT | Resistor | Capacitor | Budget Limit |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Unit Cost** | `3` | `5` | `10` | `40` | `≤ 200` units |

---

## Phase 1 — Open-Loop Multi-Stage Differential Amplifier

### Architecture (`Ph1_#403110109.asc`)
- **Input Stage:** BJT Darlington-style differential input stage with active load to minimize input loading and maximize differential gain and $R_{\text{in}}$.
- **Gain & Output Stages:** Actively loaded common-emitter intermediate gain stage followed by an output buffer stage driving $R_{\text{Load}} = 500\,\Omega$.
- **Biasing Network:** NMOS/BJT current-mirror bias branches (`M1`–`M3`, `R1 = 968 kΩ`, `R2 = 155 kΩ`) with **0 capacitors** (saving 40 cost units per capacitor).

### Phase 1 Specification vs. Reported Results

| Parameter | Requirement | Reported Result | Status |
| :--- | :---: | :---: | :---: |
| **Supply Rails ($V_{CC}, V_{EE}$)** | $+10\text{ V},\, -10\text{ V}$ | $+10\text{ V},\, -10\text{ V}$ | Pass |
| **Load Resistance ($R_{\text{Load}}$)** | $500\,\Omega$ | $500\,\Omega$ | Pass |
| **Differential Gain ($A_{vd}$)** | $> 54\text{ dB}$ | $75.3\text{ dB}$ ($5125.5\,\text{V/V}$ linear) | Pass |
| **CMRR** | $> 80\text{ dB}$ | $93\text{ dB}$ ($A_{vc} = 1.12$, $\text{CMRR} \approx 43{,}998$) | Pass |
| **Output Swing (Peak-to-Peak)** | $6\text{ V}_{\text{pp}}$ | $6\text{ V}_{\text{pp}}$ (unclipped) | Pass |
| **Input Resistance ($R_{\text{in}}$)** | $> 50\text{ k}\Omega$ | $1.61\text{ M}\Omega$ | Pass |
| **Output Resistance ($R_{\text{out}}$)** | $< 5\text{ k}\Omega$ | $1.9\text{ k}\Omega$ | Pass |
| **Quiescent Power ($P_Q$, no load)** | $< 60\text{ mW}$ | $5.75\text{ mW}$ reported ($I_{CC}=3.33\text{ mA}$, $I_{EE}=2.13\text{ mA}$)* | Pass |
| **Circuit Cost** | $\le 200$ | `89` (excl. $R_L$; `90` in report / `99` via script incl. $R_L$) | Pass |

*\*Note: With $\pm 10\text{ V}$ rails, $|V_{CC} I_{CC}| + |V_{EE} I_{EE}|$ for $3.33\text{ mA}$ and $2.13\text{ mA}$ evaluates to $54.6\text{ mW}$, which still satisfies the $< 60\text{ mW}$ specification.*

---

## Phase 2 — Complete Closed-Loop Class-AB Audio Power Amplifier

### Architecture (`shematic.asc`)
- **Stage Optimization:** Refined from Phase 1 by removing one redundant gain stage to prevent saturation/clipping under large output swings and re-tuning the current-source bias resistors (`R1 = 100 kΩ`, `R2 = 6 kΩ`, `R3 = 10 kΩ`).
- **Class-AB Complementary Push-Pull Output Stage:** Complementary BJT output pair (`Q16` NPN for positive half-cycle, `Q17` PNP for negative half-cycle) driven via a pre-driver and current-source-biased $V_{BE}$ biasing chain (`Q13`, `Q14`, `Q11`, `Q15`, `Q5`, quiescent bias current $1.89\text{ mA}$) to suppress crossover distortion while driving $R_L = 50\,\Omega$.
- **Global Series–Shunt Negative Feedback:** Samples $V(\text{out})$ in shunt and returns feedback in series to the differential input via a two-resistor divider:
  $$R_f = 200\text{ k}\Omega, \qquad R_g = 10\text{ k}\Omega \quad \Longrightarrow \quad A_{v,\text{ideal}} = 1 + \frac{R_f}{R_g} = 21 \;\; (26.44\text{ dB})$$

### Phase 2 Specification vs. Reported Results ($R_L = 50\,\Omega$)

| Parameter | Target Spec | Reported Result | Status |
| :--- | :---: | :---: | :---: |
| **Closed-Loop Gain ($|A_{v,\text{closed}}|$ @ $1\text{ kHz}$)** | $18 \le |A_v| \le 22$ | `20.1` (`19.53` / `25.81 dB` in AC sweep) | Pass |
| **Feedback Resistors ($R_f,\, R_g$)** | $10\text{ k}\Omega\text{–}200\text{ k}\Omega$ | $R_f = 200\text{ k}\Omega$, $R_g = 10\text{ k}\Omega$ | Pass |
| **Unclipped Output Swing ($V_{\text{out,pp}}$)** | $\ge 16\text{ V}_{\text{pp}}$ | **$17.1\text{ V}_{\text{pp}}$** ($V_{\text{in}} = 400\text{ mV}$ @ $16\text{ V}_{\text{pp}}$; $420\text{ mV}$ @ $17\text{ V}_{\text{pp}}$) | Pass + Bonus |
| **Output-Stage Efficiency ($\eta_{\text{out}}$)** | $> 60\%$ @ $16\text{ V}_{\text{pp}}$ | **$69\%$** ($P_{R_L}=0.715\text{ W}$, $P_{\text{out-stage}}=1.023\text{ W}$, $P_{\text{total}}=1.11\text{ W}$) | Pass |
| **Total Power ($V_{\text{in}} = 50\text{ mV},\, 1\text{ kHz}$)** | $\le 190\text{ mW}$ | **$152\text{ mW}$** | Pass |
| **THD (Nominal, $50\text{ mV},\, 1\text{ kHz}$)** | $< 0.08\%$ | **$0.0315\%$** (`.FOUR 1k 100 V(out)`) | Pass |
| **THD (With Bias-Resistor Noise Sources)** | $< 1\%$ | **$0.0354\%$** | Pass |
| **PSRR ($10\text{ mV}$ Sawtooth Ripple, $V_{\text{in}}=0$)** | Measured | $\Delta V_{\text{out}} = 0.0086\text{ mV}$ (`61.3 dB` via $20\log_{10}$; `149.54` in report) | Verified |
| **Differential Input Resistance ($R_{\text{in,diff}}$)** | $> 1\text{ M}\Omega$ | **$14.6\text{ M}\Omega$** | Pass |
| **Output Resistance ($R_{\text{out}}$, without $R_L$)** | $< 50\,\Omega$ | **$0.83\,\Omega$** | Pass |
| **Circuit Cost** | $\le 200$ | **`141`** in `shematic.asc` (`146` in report table; 0 capacitors) | Pass (0 Penalty) |

### Bonus Criteria Verification (All 3 Met Simultaneously)
| Bonus Criterion | Threshold | Achieved | Status |
| :--- | :---: | :---: | :---: |
| **Symmetric Unclipped Swing** | $\ge 17\text{ V}_{\text{pp}}$ ($8.5\text{ V}_{\text{peak}}$) | `17.1 Vpp` ($V_{\text{in}} = 420\text{ mV}$) | Pass |
| **Output-Stage Efficiency at $17\text{ V}_{\text{pp}}$** | $> 70\%$ | `70%` | Pass |
| **Zero-Input DC Output Offset ($|V_{\text{out,DC}}|$)** | $< 100\text{ mV}$ | `70 mV` | Pass |

### Real Audio Signal Amplification Test
- **Input (`input.wav`):** Real 16-bit PCM audio waveform normalized to avoid saturation.
- **Output (`output.wav`):** Exported directly from LTspice via `.wave "output.wav" 16 44100 V(out)` over an `8 s` transient simulation (`.tran 8`), producing clean, unclipped audio amplification across the $50\,\Omega$ load.

---

## How to Run in LTspice

1. **Phase 1:** Extract `Ph1_#403110109.asc` from `Phase_1/403110109_mohaamadzamani_pph1 (2).zip` and open it in LTspice. Run `.op` for DC operating point inspection, or switch to `.ac dec 10 1 100meg` with differential/common-mode AC sources to verify $A_{vd}$, CMRR, $R_{\text{in}}$, and $R_{\text{out}}$.
2. **Phase 2:** Extract all files from `Phase_2/403110109_Elec_Project (1).zip` into the same folder and open `shematic.asc` in LTspice.
   - **Update the audio path:** Change `V1`'s value from the local Windows path (`wavefile = "C:\Users\ASUS\Desktop\cliiiion\input.wav"`) to `wavefile="input.wav"` (or replace `V1` with `SINE(0 50m 1k)` / `SINE(0 400m 1k)` for THD, power, and swing measurements).
   - **Automated Measurements:** `shematic.asc` already includes `.meas TRAN` directives for load power (`P_R_l`), total supply power (`P`), per-transistor output-stage dissipation (`P_outstage`), `.FOUR 1k 100 V(out)` for THD, and `.wave "output.wav" 16 44100 V(out)` (check results in the LTspice Error Log via `Ctrl + L`).
   - **PSRR Test:** Uncomment the PWL sawtooth supply directives at the bottom of `shematic.asc` and set $V_{\text{in}} = 0$.

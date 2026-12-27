# The Coupling Method: Total Variation Distance, Optimal Coupling, Information-Theoretic Secrecy & Markov Chain Convergence

**Course:** Probability and Statistics (25732)  
**Instructor:** Dr. Mohammad Mahdi Mojahedian  
**Institution:** Department of Electrical Engineering, Sharif University of Technology  
**Term:** Fall 2025 (First Semester 1404–1405)  
**Project Type:** Group Coursework Project (with Sadra Daneshvar, Seyed Javad Farmanara, and Amir Ali Akbari)

A theoretical and computational study of the **Coupling Method** in probability theory, bridging analytical proofs with **Python (NumPy / Matplotlib / Seaborn)** Monte Carlo verification. Starting from **Total Variation Distance (TVD)** and the constructive **Optimal (Maximal) Coupling Algorithm**, the project applies coupling to two foundational domains closely related to communications and information theory: **upgrading strong secrecy to perfect secrecy** in cryptographic systems, and **bounding the convergence rate (mixing time) of Markov chains**.

---

## Directory Structure

```text
.
├── PS_Project#1.pdf                   # Official project problem statement (6 pages, Persian)
├── PS_1404_Mehr_Template (1)-1.pdf    # Complete written report: proofs, Python code & plots (12 pages, Persian)
├── Project.pptx                       # English presentation deck summarizing theory & results (10 slides)
└── README.md
```

---

## Project Overview & Mathematical Framework

### Part 1 — Measuring Distributional Divergence: Total Variation Distance (TVD)
To compare two discrete probability distributions $p$ and $q$ on a common sample space $\Omega$, **Total Variation Distance** is defined as:

$$\|p - q\|_{\mathrm{TV}} = \frac{1}{2} \sum_{x \in \Omega} |p(x) - q(x)|$$

- **Metric Verification:** Proves all four metric axioms—non-negativity, identity of indiscernibles ($d(p,q)=0 \iff p=q$), symmetry, and the triangle inequality.
- **Equivalent Positive-Excess Identity:** Partitioning $\Omega$ into $A = \{x \in \Omega : p(x) > q(x)\}$ and $B = \{x \in \Omega : p(x) \le q(x)\}$ and using $\sum_{x \in \Omega} p(x) = \sum_{x \in \Omega} q(x) = 1$, proves:

$$\|p - q\|_{\mathrm{TV}} = \sum_{x : p(x) > q(x)} \bigl(p(x) - q(x)\bigr)$$

- **Worked Example & Vectorized Python Implementation:** For $\Omega = \{1, 2, 3, 4\}$ with $p = \{0.1, 0.2, 0.3, 0.4\}$ and $q = \{0.4, 0.3, 0.2, 0.1\}$, both analytical evaluation and vectorized NumPy computation (`calculate_tv_distance`) yield $\|p - q\|_{\mathrm{TV}} = 0.400000$ (absolute error $= 0$), visualized via grouped bar plots highlighting the positive excess mass.

---

### Part 2 — The Coupling Method & Optimal (Maximal) Coupling
A **coupling** of $p$ and $q$ is a joint distribution $s(x, y)$ for $(X, Y)$ on $\Omega \times \Omega$ whose marginals satisfy $\sum_y s(x, y) = p(x)$ and $\sum_x s(x, y) = q(y)$.

- **Proof of the Coupling Inequality:** Using $P(X = z, Y = z) \le \min(p(z), q(z))$ and the algebraic identity $a + b - |a - b| = 2\min(a, b)$, establishes:

$$\sum_{z \in \Omega} \min\bigl(p(z), q(z)\bigr) = 1 - \|p - q\|_{\mathrm{TV}} \quad \Longrightarrow \quad P(X \neq Y) \ge \|p - q\|_{\mathrm{TV}}$$

- **Optimal Coupling Sampler (`sample_from_optimal_coupling`):** Achieves the bound with **exact equality** ($P(X \neq Y) = \|p - q\|_{\mathrm{TV}}$):
  1. Compute total overlapping probability mass $C = \sum_{z \in \Omega} \min(p(z), q(z)) = 1 - \|p - q\|_{\mathrm{TV}}$.
  2. Draw $U \sim \mathrm{Unif}[0, 1]$.
  3. **If $U < C$ (Match):** Sample $z \sim p_{\mathrm{matched}}(z) = \frac{\min(p(z), q(z))}{C}$ and set $X = Y = z$.
  4. **If $U \ge C$ (Mismatch):** Independently sample $X \sim p_{\mathrm{rem}}(x) = \frac{p(x) - \min(p(x), q(x))}{1 - C}$ and $Y \sim q_{\mathrm{rem}}(y) = \frac{q(y) - \min(p(y), q(y))}{1 - C}$.
- **Monte Carlo Validation ($N = 10{,}000$ samples):**
  - **Marginal Preservation:** Empirical histograms of $X$ and $Y$ closely match theoretical $p$ and $q$.
  - **Tightness of the Bound:** Empirical mismatch probability $P(X \neq Y) = 0.3974$ closely matches theoretical $\|p - q\|_{\mathrm{TV}} = 0.4000$.
  - **Bonus — Empirical Joint Distribution Heatmap $s(x, y)$:** Visualizes the full $4 \times 4$ joint distribution via `np.histogram2d` and `seaborn.heatmap`, confirming that probability mass concentrates along the main diagonal ($\sum_i s(i,i) = 0.6037 \approx 1 - \mathrm{TVD}$) while off-diagonal cells carry the exact mismatch mass ($0.3963 \approx \mathrm{TVD}$).

---

### Part 3 — Information-Theoretic Security: Strong Secrecy to Perfect Secrecy
Consider a base cryptographic scheme $(\mathrm{Encoder}_1, \mathrm{Decoder}_1)$ with:
- **$\delta$-Strong Secrecy:** $\|P_{MC} - P_M P_C\|_{\mathrm{TV}} \le \delta$
- **Decoding Error:** $P\bigl(\mathrm{Decoder}_1(C) \neq M\bigr) \le \epsilon$

Constructing $(\mathrm{Encoder}_2, \mathrm{Decoder}_2)$ by applying the **Optimal Coupling Sampler** to $p = P_{MC}$ and $q = P_M P_C$ to generate $((m, c), (m', c'))$ and transmitting $c'$ while retaining $\mathrm{Decoder}_2 = \mathrm{Decoder}_1$:

1. **Exact Perfect Secrecy:** By marginal preservation of the coupling, the transmitted pair follows $q = P_M P_C$, yielding strict statistical independence:
   $$P(M', C') = P(M') P(C')$$
2. **Coupling Discrepancy Bound:** By optimality of the sampler,
   $$P\bigl((M, C) \neq (M', C')\bigr) = \|P_{MC} - P_M P_C\|_{\mathrm{TV}} \le \delta$$
3. **Reliability–Secrecy Tradeoff Bound:** Applying the Law of Total Probability over the match/mismatch events bounds the new decoding error probability by:
   $$P(E_{\mathrm{new}}) \le \epsilon + \delta$$

---

### Part 4 — Stochastic Processes: Coupling & Markov Chain Convergence
Demonstrates how coupling provides a constructive proof of convergence to a unique stationary distribution for a two-state weather Markov chain $S = \{\text{Sunny } (0),\; \text{Rainy } (1)\}$ with transition matrix:

$$T = \begin{bmatrix} 0.9 & 0.1 \\ 0.5 & 0.5 \end{bmatrix}$$

- **Stationary Distribution ($\pi T = \pi$, $\pi_s + \pi_r = 1$):**
  $$\pi = \left[\frac{5}{6},\; \frac{1}{6}\right] \approx [0.8333,\; 0.1667]$$
- **Coupled Chain Simulation (`simulate_coupled_weather`, $N = 10{,}000$ runs):** Initializes $X_0 = 0$ (Sunny) and $Y_0 = 1$ (Rainy) and applies maximal single-step transition coupling while $X_t \neq Y_t$:
  - $U < 0.5 \implies (X_{t+1}, Y_{t+1}) = (0, 0)$ *(chains meet)*
  - $0.5 \le U < 0.9 \implies (X_{t+1}, Y_{t+1}) = (0, 1)$ *(remain apart)*
  - $U \ge 0.9 \implies (X_{t+1}, Y_{t+1}) = (1, 1)$ *(chains meet)*
- **Meeting Time & Mixing Rate:** At each step before coalescence, the chains meet with probability $0.5 + 0.1 = 0.6$, so $T_{\mathrm{meet}} \sim \mathrm{Geometric}(0.6)$ with theoretical mean $\mathbb{E}[T_{\mathrm{meet}}] = \frac{1}{0.6} = \frac{5}{3} \approx 1.67$ steps. Monte Carlo simulation yields an empirical mean of **$1.68$ steps** and reproduces the exact stationary marginals $\pi = [5/6, 1/6]$. By the Markov coupling inequality,
  $$\|\lambda T^n - \pi\|_{\mathrm{TV}} \le P(T_{\mathrm{meet}} > n)$$
  quantifying how rapid coalescence implies exponential forgetting of initial conditions ($P(T_{\mathrm{meet}} > n) = 0.4^n$).

---

## Quantitative Summary of Verification Results

| Experiment | Theoretical Value | Empirical Result ($N = 10{,}000$) | Method / Metric |
| :--- | :---: | :---: | :--- |
| **Part 1 — Total Variation Distance** | `0.4000` | `0.400000` (exact) | Vectorized NumPy excess sum |
| **Part 2 — Coupling Mismatch $P(X \neq Y)$** | `0.4000` | `0.3974` | Optimal coupling Monte Carlo |
| **Part 2 (Bonus) — Joint Heatmap Diagonal $\sum_i s(i,i)$** | `0.6000` | `0.6037` | 2D empirical joint histogram |
| **Part 2 (Bonus) — Joint Heatmap Off-Diagonal** | `0.4000` | `0.3963` | 2D empirical joint histogram |
| **Part 4 — Markov Chain Stationary $\pi$** | `[0.8333, 0.1667]` | Matches $\pi$ (`[5/6, 1/6]`) | Coupled state distribution |
| **Part 4 — Expected Meeting Time $\mathbb{E}[T_{\mathrm{meet}}]$** | `1.67` steps ($5/3$) | `1.68` steps | Geometric coalescence histogram |

---

## Tech Stack & Dependencies

All simulations and figures documented in the report (`Listings 1–4`) were implemented in **Python 3** using:
- `numpy` — vectorized TVD computation and Monte Carlo sampling
- `matplotlib` — distribution comparisons, marginal histograms, and meeting-time plots
- `seaborn` — empirical joint distribution heatmap ($s(x,y)$)

```bash
pip install numpy matplotlib seaborn
```

---

## Relevance to Wireless Communications & Information Theory
The analytical tools developed in this coursework project directly underpin key areas in modern communications and signal processing:
- **Physical-Layer Security & Channel Resolvability:** TVD-based strong-secrecy metrics and coupling arguments appear directly in wiretap channel analysis and secrecy-capacity proofs.
- **Statistical Signal Processing & Stochastic Modeling:** Distributional distance bounds, optimal coupling, and Markov chain mixing analysis are core tools in convergence analysis of iterative detection, MCMC/Bayesian inference, and time-varying wireless channel models.

# Acoustic Source Separation via CTFT Approximation & Zero-Phase Frequency-Domain Band-Stop Filtering (MATLAB)

**Course:** Signals and Systems  
**Instructor:** Dr. Amini  
**Institution:** Department of Electrical Engineering, Sharif University of Technology  
**Term:** Spring 2026 (Second Semester 1404–1405)  
**Environment:** MATLAB

Frequency-domain signal analysis and interference suppression project in **MATLAB** addressing **single-channel acoustic source separation**: isolating a traffic police officer's speech from an overpowering, time-varying background police siren ($x(t) = s(t) + n(t)$). The implementation combines a **Riemann-sum Continuous-Time Fourier Transform (CTFT) evaluator** with a **conjugate-symmetric (Hermitian), zero-phase FFT band-stop filter** (`710–1800 Hz`) that suppresses the dominant siren interference by over **100 dB** while preserving passband speech phase and intelligibility.

---

## Directory Structure

```text
.
├── SS_FinalProject_14042.zip                         # Starter MATLAB template package
├── 403110109_MohammadZamaniEskandari (2).zip         # Complete final submission archive containing:
│   ├── گزارش تکیملی.pdf                               # Supplementary technical report (6 pages, Persian)
│   └── S&S_FinalProject_14042/
│       ├── main.m                                    # Main pipeline script (load, CTFT plot, filter, playback, export)
│       ├── ReadMe.pdf                                # Official project instructions (2 pages, Persian)
│       ├── Audio Input/
│       │   └── PoliceTalk_siren.wav                  # Original mixture (44.1 kHz, 16-bit PCM, 14.55 s)
│       ├── Functions/
│       │   ├── Fourier_Samples.m                     # Implemented: CTFT evaluation from discrete samples
│       │   ├── voice_siren_separator.m               # Implemented: Zero-phase FFT band-stop filter (710–1800 Hz)
│       │   ├── play_audio.m                          # Helper: peak-normalized audio playback
│       │   ├── write_audio.m                         # Helper: peak-normalized stereo WAV export
│       │   ├── Ztrans_Samples.m                      # Provided Z-transform evaluation utility
│       │   └── Zplot.m                               # Provided complex-plane domain-coloring visualizer
│       └── Outputs/
│           ├── processed.wav                         # Separated speech output (44.1 kHz, 16-bit PCM, 14.55 s)
│           ├── Source_Fourier.fig                    # Magnitude & phase CTFT plot of the original mixture
│           └── Processed_Fourier.fig                 # Magnitude & phase CTFT plot of the filtered output
└── README.md
```

---

## Problem Formulation & Signal Characteristics

The recorded acoustic waveform is modeled as an additive linear mixture:

$$x(t) = s(t) + n(t)$$

where $s(t)$ is the desired human speech signal and $n(t)$ is a high-amplitude sweeping police siren. Because both sources overlap completely in time, time-domain gating is ineffective. Spectral inspection of `PoliceTalk_siren.wav` ($F_s = 44{,}100\text{ Hz}$, $N = 641{,}626$ samples, $T = 14.55\text{ s}$, FFT bin spacing $\Delta f = F_s / N \approx 0.0687\text{ Hz}$) reveals:

- **Nyquist Limit:** $f_{\max} = F_s / 2 = 22{,}050\text{ Hz}$, comfortably above the $10\text{ kHz}$ analysis span without aliasing.
- **Severe Siren Dominance:** **99.38%** of total signal energy is concentrated within **`710–1800 Hz`** (dominant spectral peak at **`1448.11 Hz`**, with strong sweep energy across `1287–1451 Hz`).
- **Speech Passband:** Fundamental speech energy lies predominantly below **`710 Hz`** (only **0.62%** of total energy in the raw mixture), with upper speech harmonics extending above `1800 Hz`.

---

## Mathematical Formulation & Implemented Algorithms

### 1. Continuous-Time Fourier Transform Approximation (`Functions/Fourier_Samples.m`)
Given only discrete samples $x[n] = x(nT_s)$ with sampling interval $T_s = 1/F_s$, the CTFT integral $X(f) = \int_{-\infty}^{\infty} x(t) e^{-j2\pi f t}\,dt$ is approximated over the finite observation window via a **Riemann sum**:

$$X_{\text{approx}}(f) = T_s \sum_{n=0}^{N-1} x[n]\, e^{-j2\pi f n T_s}$$

- Evaluates $X(f)$ at arbitrary continuous frequencies specified by `Freq_vector` (`linspace(-10e3, 10e3, 1001)` in `main.m`, spanning $[-10\text{ kHz},\, +10\text{ kHz}]$ at $20\text{ Hz}$ resolution).
- Uses vectorized element-wise inner products (`Ts * sum(audio_vector .* exp(-1i * 2 * pi * f * t))`) to preserve physical CTFT amplitude scaling via the $T_s$ factor.
- *Compatibility fix in `main.m`:* Replaced MATLAB toolbox-dependent `phase(...)` calls from the starter template with base-MATLAB `angle(...)` for portable phase plotting.

### 2. Zero-Phase Frequency-Domain Band-Stop Filter (`Functions/voice_siren_separator.m`)
Rather than designing a recursive time-domain IIR difference equation (which introduces nonlinear phase/group-delay distortion and transient ringing), filtering is performed via **direct frequency-domain multiplication** ($Y(f) = X(f) H(f)$) in $\mathcal{O}(N \log N)$ time using the FFT:

1. **Frequency Grid:** Computes $X[k] = \mathrm{FFT}\{x[n]\}$ over $f_k = k \cdot \frac{F_s}{N}$ for $k = 0, 1, \dots, N-1$.
2. **Hermitian-Symmetric Ideal Stopband Mask:** To ensure a strictly real-valued inverse transform ($x_{\text{out}}[n] \in \mathbb{R} \iff X_{\text{filt}}(-f) = X_{\text{filt}}^*(f)$), identical stopband notches are applied to both positive frequencies $[710,\, 1800]\text{ Hz}$ and wrapped negative frequencies $[F_s - 1800,\, F_s - 710]\text{ Hz}$:
   $$H[k] = \begin{cases} 0, & f_k \in [710,\, 1800]\text{ Hz} \;\cup\; [F_s - 1800,\, F_s - 710]\text{ Hz} \\ 1, & \text{otherwise} \end{cases}$$
3. **Zero-Phase Reconstruction:** Computes $y[n] = \mathrm{Re}\bigl(\mathrm{IFFT}\{X[k]\cdot H[k]\}\bigr)$, stripping only $\sim 10^{-16}$ floating-point imaginary residuals while leaving passband phase completely untouched.

---

## Quantitative Performance Evaluation

Direct spectral analysis comparing `Audio Input/PoliceTalk_siren.wav` (Channel 1) against the filtered output `Outputs/processed.wav` (`31,716 / 641,626` FFT bins zeroed, i.e., **4.94%** of total bins):

| Frequency Band | Original Energy Share | Filtered Energy Share (`processed.wav`) | Unnormalized Filter Response | Normalized Output Level (`write_audio.m`) |
| :--- | :---: | :---: | :---: | :---: |
| **`0–710 Hz` (Primary Speech Band)** | `0.62%` | **`99.15%`** | `0.00 dB` (unity passband) | **`+18.33 dB`** (`8.25×` gain) |
| **`710–1800 Hz` (Siren Stopband)** | `99.38%` | **`< 0.001%`** | **`-338.2 dB`** (floating-point zero) | **`-101.9 dB`** (16-bit PCM floor) |
| **`1800–4000 Hz` (Upper Speech Harmonics)** | `< 0.01%` | **`0.69%`** | `0.00 dB` (unity passband) | `+18.33 dB` |
| **`4000–10000 Hz` (High Band)** | `< 0.01%` | **`0.15%`** | `0.00 dB` (unity passband) | `+18.33 dB` |

- **Peak Amplitude & Normalization:** Removing the siren reduces the unnormalized peak from `0.9990` to `0.1210`; `write_audio.m` then peak-normalizes the cleaned speech back to `0.999` (`8.25×` / `+18.33 dB` effective passband boost), shifting the dominant spectral peak from **`1448.11 Hz`** (siren) to **`709.52 Hz`** (speech edge).
- **Perceptual Assessment:** The harsh background siren is effectively eliminated and the officer's spoken sentences become clearly intelligible. As expected from the spectral overlap between human speech overtones (`100–4000 Hz`) and the siren sweep (`710–1800 Hz`), removing that mid-band produces mild vocal muffling—a fundamental selectivity–fidelity tradeoff in stationary linear filtering.

---

## How to Run in MATLAB

1. Extract `403110109_MohammadZamaniEskandari (2).zip` and open `S&S_FinalProject_14042/` as your Current Folder in **MATLAB** (no additional toolboxes required).
2. Run `main.m` (press `F5` or execute `main` in the Command Window).
3. The script automatically:
   - Loads and plays `Audio Input/PoliceTalk_siren.wav` (mono Channel 1),
   - Evaluates and plots its CTFT magnitude/phase (`Outputs/Source_Fourier.fig`),
   - Applies `voice_siren_separator.m`, plays the separated speech, and saves `Outputs/processed.wav`,
   - Evaluates and plots the filtered CTFT magnitude/phase (`Outputs/Processed_Fourier.fig`).

---

## Relevance to Wireless Communications & Potential Extensions
- **Communications & DSP Foundations:** Directly applies sampling theory (Nyquist criterion, CTFT–DTFT scaling), Hermitian symmetry of real-valued signals, zero-phase FFT frequency masking (analogous to frequency-domain equalization and narrowband interference excision in multicarrier/OFDM systems), and linear vs. nonlinear phase filter tradeoffs.
- **Future Improvements:** Because the siren is frequency-modulated (sweeping over time), upgrading from a static global band-stop mask to **STFT time–frequency masking** or an **adaptive notch filter (LMS/RLS)**—or applying smooth **raised-cosine/Tukey edge tapering** to suppress time-domain Gibbs ringing—would further preserve overlapping speech formants inside `710–1800 Hz`.

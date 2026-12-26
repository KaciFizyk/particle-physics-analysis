# Particle physics data analysis

ROOT macros for generator-level studies of photon-pair production in
ultraperipheral Pb+Pb collisions: light-by-light scattering (γγ → γγ),
central exclusive production (gg → γγ) and γγ → e⁺e⁻.

This is an independent study based on privately generated Monte Carlo samples.
It contains no experimental data and no detector simulation, and it is not a
result of any experimental collaboration.

## Contents

| Directory | Description |
|---|---|
| `cep/analysis` | Event selection and histograms for CEP gg → γγ (SuperChic) |
| `cep/plotting` | PDF comparisons, PDF uncertainties, CEP vs. light-by-light |
| `lbyl/analysis` | Light-by-light signal from SuperChic and Upcgen |
| `lbyl/plotting` | Inclusive vs. 0n0n ion breakup |
| `yytoee` | γγ → e⁺e⁻ (SuperChic) |
| `nlo` | Differential light-by-light cross sections (LbLatNLO) |

## Usage

Requires [ROOT](https://root.cern). Samples are not included: put your own in
`samples/`. Each macro sets its input and output file names in the code. Run the
macros from the repository root, for example:

```bash
root -l -b -q lbyl/analysis/gammagamma_macro_superchic.C
```

The analysis macros read a `TTree` named `Tree` with per-event vectors such as
`px`, `py`, `pz`, `E` and `pdg`. Histograms are written to `outputs/`, and plots
to the current directory.

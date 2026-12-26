# Particle physics data analysis

ROOT macros for generator-level studies of photon-pair production in
ultraperipheral Pb+Pb collisions: light-by-light scattering (γγ → γγ),
central exclusive production (gg → γγ), γγ → e⁺e⁻ and the γγ → π⁰π⁰ background.

This is an independent study based on privately generated Monte Carlo samples.
It contains no experimental data and no detector simulation.

## Results

### NLO vs LO

<img src="docs/nlo_vs_lo_mass.png" alt="Diphoton mass at LO and NLO, with the NLO/LO ratio" width="450">

Light-by-light signal at leading and next-to-leading order. NLO raises the total
cross section from 138.7 to 149.3 nb, about 8%. The effect is biggest at low mass
and almost disappears above 20 GeV.

### CEP background

<img src="docs/cep_vs_lbyl_acoplanarity.png" alt="Acoplanarity of CEP and light-by-light photon pairs" width="450">

CEP also gives two photons, so it looks like the signal. The difference is in the
angle between them: light-by-light photons fly almost back to back (low
acoplanarity), while CEP has a long tail. Both samples are normalized to 1 and
shown for acoplanarity above 0.01.

### Pion background

<img src="docs/pions_cross_section.png" alt="Cross section for pion pairs as a function of pT" width="450">

Each π⁰ decays into two photons, so a pion pair can fake the signal when only one
photon from each pion is seen. The cross section drops very fast with
p<sub>T</sub>. At 2 GeV (red line) only about 90 nb is left.

## Contents

| Directory | Description |
|---|---|
| `cep/analysis` | Event selection and histograms for CEP gg → γγ (SuperChic) |
| `cep/plotting` | PDF comparisons, PDF uncertainties, CEP vs. light-by-light |
| `lbyl/analysis` | Light-by-light signal from SuperChic and Upcgen |
| `lbyl/plotting` | Inclusive vs. 0n0n ion breakup; signal comparisons with ratio panels (Python) |
| `yytoee` | γγ → e⁺e⁻ (SuperChic) |
| `nlo` | Differential light-by-light cross sections (LbLatNLO) and NLO/LO ratios (Python) |
| `pions` | γγ → π⁰π⁰ background from UPCgen, compared with the signal and CEP |
| `converters` | LHE → ROOT (C++) and HepMC → ROOT (Python) |

## Usage

Requires [ROOT](https://root.cern). Samples are not included: put your own in
`samples/`. Each macro sets its input and output file names in the code. Run the
macros from the repository root, for example:

```bash
root -l -b -q lbyl/analysis/gammagamma_macro_superchic.C
python3 lbyl/plotting/comparison.py --mode 2
```

Python scripts need PyROOT; `pions/cross_vs_pt.py` needs NumPy and Matplotlib.

Converting generator output:

```bash
make -C converters
./converters/lhe_to_root_new input.lhe output.root
python3 converters/hepmc_to_root.py input.hepmc output.root
```

For the NLO/LO comparison, run `nlo/MC_histograms_NLO.C` once per sample,
changing the input file and `sigma_MC` in the macro.

The analysis macros read a `TTree` named `Tree` with per-event vectors such as
`px`, `py`, `pz`, `E` and `pdg`. Histograms are written to `outputs/`, and plots
to the current directory.

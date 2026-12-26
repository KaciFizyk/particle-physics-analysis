import matplotlib.pyplot as plt
import numpy as np
from matplotlib.ticker import LogLocator, MultipleLocator

# Dane
pT = [0.25, 0.50, 0.75, 0.87, 1.0, 1.12, 1.25, 1.37, 1.50, 1.75, 2.0, 2.25, 2.4]
cs = np.array([6.209350, 4.053260, 0.286921, 0.114892, 0.029367, 0.007868, 0.003525, 0.001824, 0.000949, 0.000294, 0.000090, 0.000020, 0.000004])*1e6

fig, ax = plt.subplots(figsize=(7,6))

# Wykres
ax.plot(pT, cs, color='black', linewidth=2, marker='o', markersize=5)

# Oś logarytmiczna i zakresy
ax.set_yscale("log")
ax.set_xlim(0, 2.5)

# Podpisy osi na końcach
ax.set_xlabel(r"$\mathrm{p_{T}~[GeV]}$", fontsize=18, loc='right')
ax.set_ylabel(r"$\mathrm{\sigma~[nb]}$", fontsize=18, loc='top')

# --- STYL ROOT ---
# direction='in' - ticki do środka
# top=True, right=True - ticki na każdym boku
ax.tick_params(axis='both', direction='in', which='both', 
               top=True, right=True, labelsize=16)

# Ustawienie mniejszych kresek (minor ticks)
ax.yaxis.set_minor_locator(LogLocator(base=10.0, subs=np.arange(2, 10) * 0.1, numticks=12))
ax.xaxis.set_minor_locator(MultipleLocator(0.1))
ax.tick_params(which='minor', direction='in', length=4, top=True, right=True)
ax.tick_params(which='major', direction='in', length=8, top=True, right=True)
# -----------------

ax.axvline(2, color='red', linestyle='--', linewidth=1.5)

# Napisy (zwykły styl)
ax.text(0.53, 0.86, r"Pb+Pb $\sqrt{s_{\mathrm{NN}}} = 5.36~\mathrm{TeV}$", transform=ax.transAxes,
        fontsize=18, fontweight='bold', va='center', ha='center')
ax.text(0.53, 0.79, r"$\gamma\gamma \rightarrow \pi^0\pi^0$ (UPCgen)", transform=ax.transAxes,
        fontsize=18, va='center', ha='center')

plt.tight_layout()
plt.savefig("cross_section_vs_pt.pdf")
plt.show()


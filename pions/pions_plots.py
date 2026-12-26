import ROOT

def correct_hist(hist, color):
    
    hist.SetStats(0)
    hist.SetLineColor(ROOT.kBlack)
    hist.SetLineWidth(3)
    hist.SetMarkerStyle(20)
    hist.SetMarkerColor(color)
    hist.SetFillColorAlpha(color, 0.5)
    hist.SetTitle("")

    integral = hist.Integral()
    print(integral)
    if integral != 0:
        hist.Scale(1.0 / integral)

    hist.GetYaxis().SetRangeUser(0, 1.5 * hist.GetMaximum())

    hist.GetXaxis().SetTitleSize(0.04)
    hist.GetXaxis().SetLabelSize(0.04)
    hist.GetYaxis().SetTitleSize(0.04)
    hist.GetYaxis().SetLabelSize(0.04)


    bin_width = hist.GetXaxis().GetBinWidth(1)
    unit = hist.GetXaxis().GetTitle().split("[")[-1].split("]")[0] if "[" in hist.GetXaxis().GetTitle() else ""
    hist.GetYaxis().SetTitle(f"Events / {bin_width:.3g} {unit}" if unit else f"Events / {bin_width:.3g}")


def draw_text():
    
    label_text = ROOT.TLatex()
    label_text.SetTextSize(0.05)
    label_text.SetTextFont(42)
    label_text.DrawLatexNDC(0.35, 0.81, "Pb+Pb #it{#sqrt{#it{s_{NN}}}} = 5.36 TeV")
    label_text.DrawLatexNDC(0.35, 0.75, "#gamma#gamma#rightarrow#pi^{0}#pi^{0} #font[42]{(UPCgen)}")

def get_all_histograms(file, directory_path):
    """Zwraca listę wszystkich histogramów TH1 w danym katalogu."""
    dir_obj = file.Get(directory_path)
    if not dir_obj:
        print(f"Katalog {directory_path} nie istnieje w pliku.")
        return []

    hist_list = []
    for key in dir_obj.GetListOfKeys():
        obj = key.ReadObj()
        if obj.InheritsFrom("TH1"):
            hist_list.append(obj)
    return hist_list

def pions_controls():
    """Główna funkcja — czyta 3 katalogi i zapisuje histogramy do PDF."""
    file = ROOT.TFile.Open("outputs/pions/output_pions_background_pairpair.root")

    directories = [
        "/Entries_without_showering/Pions",
        "/Entries_without_showering/Photons pairs from Pion",
        "/Entries_without_showering/Second Type Background"
    ]

    colors = [ROOT.TColor.GetColor("#04cf0eff"), ROOT.TColor.GetColor("#04cf0eff"), ROOT.TColor.GetColor("#04cf0eff")]

    c = ROOT.TCanvas("c", "Histograms", 800, 800)
    c.SetTicks(1, 1)
    c.SetRightMargin(0.1)
    c.SetLeftMargin(0.15)
    c.SetTopMargin(0.1)
    c.SetBottomMargin(0.1)

    pdf_name = "pions_analysis_all_histograms.pdf"
    c.SaveAs(pdf_name + "[")  # otwarcie PDF

    for dir_path, color in zip(directories, colors):
        print(f"\n📂 Czytam katalog: {dir_path}")
        histograms = get_all_histograms(file, dir_path)

        if not histograms:
            print("⚠️  Brak histogramów w tym katalogu.")
            continue

        for hist in histograms:
            correct_hist(hist, color)
            if hist.GetName() == "h_pion_invmass1": 
                hist.GetXaxis().SetNdivisions(505)    # mniej głównych ticków
                hist.GetXaxis().SetLabelSize(0.03)   # opcjonalnie zmniejsz rozmiar fontu
                hist.GetXaxis().SetLabelOffset(0.01) # opcjonalnie przesunięcie w dół
                # hist.GetXaxis().SetTickLength(0.1)
            # hist.SetTitle(f"{hist.GetName()}")
            hist.Draw("HIST")
            draw_text()
            c.SaveAs(pdf_name)

    c.SaveAs(pdf_name + "]")  # zamknięcie PDF
    c.Close()
    file.Close()
    print(f"\nWszystkie histogramy zapisane do: {pdf_name}")


if __name__ == "__main__":
    pions_controls()

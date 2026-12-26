import ROOT
ROOT.gStyle.SetOptStat(0)

file_lo  = ROOT.TFile.Open("outputs/nlo/sample_LbLatNLO_LO_merged_output.root")
file_nlo = ROOT.TFile.Open("outputs/nlo/sample_LbLatNLO_NLO_merged_output.root")

outpdf = "ratio_all.pdf"

def style_histogram(hist, color, style):
    hist.SetLineColor(color)
    hist.SetLineWidth(4)
    hist.SetMarkerStyle(20)
    hist.SetMarkerColor(color)
    hist.SetMarkerSize(1.0)
    hist.GetXaxis().SetLabelSize(0)
    hist.GetYaxis().SetLabelSize(0.05)
    hist.GetYaxis().SetTitleSize(0.05)
    hist.SetTitle("")
    hist.SetLineStyle(style)
    
def style_histogram_ratio(ratio, color):
    ratio.SetTitle("")
    ratio.GetYaxis().SetTitle("NLO / LO")
    ratio.GetYaxis().SetNdivisions(505)
    ratio.GetYaxis().SetTitleSize(0.1)
    ratio.GetYaxis().SetLabelSize(0.10)
    ratio.GetYaxis().SetTitleOffset(0.6)
    ratio.GetXaxis().SetTitleSize(0.12)
    ratio.GetXaxis().SetLabelSize(0.10)

    ratio.GetYaxis().SetRangeUser(0.9, 1.2)

    ratio.SetLineColor(color)
    ratio.SetMarkerSize(1.2)
    ratio.SetMarkerColor(color)
    ratio.SetMarkerStyle(20)
    ratio.SetLineWidth(3)


keys = file_lo.GetListOfKeys()

hist_names = []
for k in keys:
    obj = k.ReadObj()
    if obj.InheritsFrom("TH1"):
        hist_names.append(obj.GetName())

print("Histograms:", hist_names)


c = ROOT.TCanvas("c", "comparison", 800, 800)
c.Print(outpdf + "[")   # start PDF


# iterate over all histograms from files
for hname in hist_names:

    h_lo  = file_lo.Get(hname)
    h_nlo = file_nlo.Get(hname)

    if not h_lo or not h_nlo:
        continue
    c.Clear()

    h_lo  = h_lo.Clone()
    h_nlo = h_nlo.Clone()

    style_histogram(h_lo, ROOT.kBlue, 2)
    style_histogram(h_nlo, ROOT.kRed, 1)




    pad1 = ROOT.TPad("pad1", "pad1", 0,0.3, 1, 1.0)
    pad2 = ROOT.TPad("pad2", "pad2", 0, 0.0, 1, 0.3)

    if hname in ["h_pmean", "h_invmass"]:
        pad1.SetLogy(1)
    else:
        pad1.SetLogy(0)




    pad1.SetTicks(1, 1)
    pad2.SetTicks(1, 1)

    pad1.SetBottomMargin(0.02)
    pad1.SetLeftMargin(0.15)

    pad2.SetTopMargin(0.03)
    pad2.SetBottomMargin(0.32)
    pad2.SetLeftMargin(0.15)

    if hname == "h_acoplanarity":
        h_lo.GetYaxis().SetTitleOffset(1.5)
        h_nlo.GetYaxis().SetTitleOffset(1.5)

    pad1.Draw()
    pad2.Draw()

    pad1.cd()

    # draw histograms, first histogram with higher max value
    if h_lo.GetMaximum() > h_nlo.GetMaximum():
        h_lo.Draw("HIST")
        h_nlo.Draw("HIST SAME")
    else:
        h_nlo.Draw("HIST")
        h_lo.Draw("HIST SAME")


    # Label
    latex = ROOT.TLatex()
    latex.SetNDC()
    latex.SetTextFont(62)
    latex.SetTextSize(0.055)
    latex.DrawLatex(0.63, 0.63, "LbLatNLO MC")

    latex.SetTextFont(42)
    latex.SetTextSize(0.045)
    latex.DrawLatex(0.63, 0.55, "#sqrt{s_{NN}} = 5.36 TeV")

    legend = ROOT.TLegend(0.7, 0.7, 0.88, 0.88)
    legend.SetTextSize(0.05)
    legend.SetBorderSize(0)
    legend.AddEntry(h_lo, "LO", "l")
    legend.AddEntry(h_nlo, "NLO", "l")
    legend.Draw()



    # -----------------------------
    # RATIO
    # -----------------------------
    pad2.cd()

    ratio = h_nlo.Clone("ratio")
    ratio.Divide(h_lo)
    style_histogram_ratio(ratio, ROOT.kBlack)
    if hname == "h_acoplanarity":
        ratio.GetYaxis().SetRangeUser(0.9, 1.8)


    ratio_err = ratio.Clone("ratio_err")

    # Ustawienia cieniowania
    ratio_err.SetFillColorAlpha(ROOT.kBlack, 0.6) # Jasnoszary/czarny z przezroczystością
    ratio_err.SetFillStyle(3004)                 # Pełne wypełnienie (można też np. 3004 dla prążków)
    ratio_err.SetMarkerSize(0)                   # Ukrywamy punkty w tej warstwie

    # Rysujemy prostokąty błędów
    ratio_err.Draw("E2 SAME")

    # 3. Rysujemy punkty/linię ratio na wierzchu
    ratio.Draw("E1 SAME")


    # linia = 1
    line = ROOT.TLine(
        ratio.GetXaxis().GetXmin(), 1,
        ratio.GetXaxis().GetXmax(), 1
    )
    line.SetLineStyle(2)
    line.Draw()

    c.Print(outpdf)


c.Print(outpdf + "]")
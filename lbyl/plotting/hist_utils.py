#hist_utils.py
import ROOT
import os
from math import sqrt
ROOT.gErrorIgnoreLevel = ROOT.kWarning
ROOT.gROOT.SetBatch(True)

MAX_PDF_NAME_LEN = 40

def load_input_file(path):
    if not os.path.exists(path):
        raise FileNotFoundError(f"[ERROR] File not found: {path}")
    f = ROOT.TFile(path)
    if f.IsZombie():
        raise IOError(f"[ERROR] Cannot open ROOT file: {path}")
    return f

def get_all_hists(root_file):
    hists = []

    def recurse(dir):
        for key in dir.GetListOfKeys():
            obj = key.ReadObj()

            if obj.InheritsFrom("TDirectory"):
                recurse(obj)
            elif obj.InheritsFrom("TH1"):
                hists.append(obj)

    recurse(root_file)
    return hists

def build_output_pdf_name(mode, input_files, max_pdf_name_len=MAX_PDF_NAME_LEN):
    keys = ["ref", "h1"] + (["h2"] if mode == 3 else [])
    short_names = [input_files[k][2] for k in keys]
    base = "_".join(short_names)
    if len(base) > max_pdf_name_len:
        base = base[:max_pdf_name_len] + "_"
    return f"{base}_comp_mode{mode}.pdf"

def scale_histogram(hist, scale_factor=1.0):
    integral = hist.Integral()
    if integral != 0:
        if scale_factor == 1.0:
            hist.Scale(1.0 / integral)
        else:
            hist.Scale(scale_factor)
            factor_err = sqrt(1.0 / scale_factor)
            for i in range(1, hist.GetNbinsX() + 1):
                original_error = hist.GetBinError(i)
                hist.SetBinError(i, original_error * factor_err)

def style_histogram(hist, color):
    ROOT.gStyle.SetOptStat(0)
    hist.SetTitle("")
    # hist.Sumw2()
    hist.SetLineColor(color)
    hist.SetMarkerColor(color)
    hist.SetLineWidth(3)
    hist.GetXaxis().SetLabelSize(0)

    hist.GetYaxis().SetTitleSize(0.055)
    hist.GetYaxis().SetTitleOffset(1.1)
    hist.GetYaxis().SetLabelSize(0.05)
    hist.GetYaxis().SetLabelOffset(0.01)
    

    bin_width = hist.GetXaxis().GetBinWidth(1)
    unit = hist.GetXaxis().GetTitle().split("[")[-1].split("]")[0] if "[" in hist.GetXaxis().GetTitle() else ""
    hist.GetYaxis().SetTitle(f"Events / {bin_width:.3g} {unit}" if unit else f"Events / {bin_width:.3g}")


def style_ratio(hist, color):
    hist.SetMarkerStyle(20)
    hist.SetMarkerSize(1.4)
    hist.SetMarkerColor(color)
    hist.SetLineWidth(2)
    hist.SetLineColor(color)
    hist.SetLineStyle(1)

    hist.SetTitle("")
    hist.GetYaxis().SetTitle("Ratio")
    hist.GetYaxis().SetTitleSize(0.14)
    hist.GetYaxis().SetTitleOffset(0.43)

    hist.GetYaxis().SetLabelSize(0.12)
    # ndivisions on y axis to be 3 primary + 2 seconday
    hist.GetYaxis().SetNdivisions(6, 5, 0)

    hist.GetXaxis().SetLabelSize(0.12)
    hist.GetXaxis().SetTitleSize(0.14)
    hist.SetMinimum(0.5)
    hist.SetMaximum(1.5)

def draw_hist_errors_as_boxes(hist, color=ROOT.kBlue, fillstyle=3244):
    nbins = hist.GetNbinsX()

    for i in range(1, nbins + 1):
        xlow = hist.GetBinLowEdge(i)
        xup  = hist.GetBinLowEdge(i + 1)

        y    = hist.GetBinContent(i)
        yerr = hist.GetBinError(i)

        box = ROOT.TBox(xlow, y - yerr, xup, y + yerr)
        box.SetFillColor(color)
        box.SetFillStyle(fillstyle)
        box.SetLineWidth(0)
        box.Draw("same")
        ROOT.SetOwnership(box, False)

def draw_text_legend(input_files, href, h1, h2=None):
    text = ROOT.TLatex()
    text.SetNDC(True)
    text.SetTextSize(0.055)
    text.SetTextFont(42)
    text.DrawLatex(0.47, 0.8, "PbPb UPC #sqrt{s_{NN}}=5.36 TeV")
    text.DrawLatex(0.47, 0.75, "#gamma#gamma#rightarrow#gamma#gamma")
    text.DrawLatex(0.47, 0.68, "p_{T} > 2 GeV, |#eta| < 2.4")
    ROOT.SetOwnership(text, False)

    
    legend = ROOT.TLegend(0.2, 0.7, 0.4, 0.8)
    legend.AddEntry(href, input_files["ref"][1], "l")
    legend.AddEntry(h1,   input_files["h1"][1], "l")
    if h2:
        legend.AddEntry(h2, input_files["h2"][1], "l")
    legend.SetBorderSize(0)
    legend.SetTextSize(0.05)
    legend.Draw()
    ROOT.SetOwnership(legend, False)

    return legend

def draw_one_line(ratio):
    one = ROOT.TLine(ratio.GetXaxis().GetXmin(), 1.0,
    ratio.GetXaxis().GetXmax(), 1.0)
    one.SetLineColor(ROOT.kBlack)
    one.SetLineStyle(2)
    one.Draw("SAME")
    ROOT.SetOwnership(one, False)
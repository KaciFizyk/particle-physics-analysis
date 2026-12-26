import ROOT
import argparse
import os
from math import sqrt

from hist_utils import load_input_file, get_all_hists, scale_histogram, style_histogram, style_ratio, build_output_pdf_name, draw_text_legend, draw_one_line
ROOT.gErrorIgnoreLevel = ROOT.kWarning
ROOT.gROOT.SetBatch(True)

# ============================================================================================
# ============================== CONFIGURATION (EDIT HERE ONLY) ==============================
# ============================================================================================

INPUT_FILES = {
    #hists: (path to input hist .root file)         ,    legend             output label
    # "ref":  ("outputs/lbyl/output_yytoyy_536tev.root",               "SuperChic",             "SuperChic"),
    # "h1":   ("outputs/lbyl/output_yytoyy_536tevupcgen.root",               "UPCgen",             "UPCgen"),
    "ref":  ("outputs/lbyl/output_evrec_yytoyy_502tev.root",               "5.02 TeV",             "5.02TeV"),
    "h1":   ("outputs/lbyl/output_evrec_yytoyy_536tev.root",               "5.36 TeV",             "5.36TeV"),
    "h2":   ("outputs/lbyl/output_yytoyy_502tev.root",  "UPCgen",           ""),
}

MAX_PDF_NAME_LEN = 40


def comparison_hists(mode=2):

    if mode not in [2, 3]:
        raise ValueError("Invalid mode\n --mode 2 to compare 2 hists, --mode 3 to compare 3 hists")
    print(f"Comparing {mode} histograms...")

    # --- Input files ---
    file_ref = load_input_file(INPUT_FILES["ref"][0])
    file_1   = load_input_file(INPUT_FILES["h1"][0])
    file_2   = load_input_file(INPUT_FILES["h2"][0]) if mode == 3 else None

    # Load histograms
    h_ref = get_all_hists(file_ref)
    h_1   = get_all_hists(file_1)
    h_2   = get_all_hists(file_2) if mode == 3 else []

    # --- scale histograms ---
    exp_lumi = 1.63
    scale_photons_SuperChic = 132.46 * exp_lumi / 50000
    scale_photons_UPCgen = 127 * exp_lumi / 50000
    # for h in h_ref:
    #     scale_histogram(h, scale_photons_SuperChic)
    # for h in h_1:
    #     scale_histogram(h, scale_photons_UPCgen)

    for h in h_ref + h_1 + (h_2 if mode == 3 else []):
        scale_histogram(h)


    # --- style ---
    [style_histogram(h, ROOT.kSpring-1) for h in h_ref]
    [style_histogram(h, ROOT.kPink+7) for h in h_1]
    if mode == 3:
        [style_histogram(h, ROOT.kBlue) for h in h_2]
        # for h in h_2:
        #     h.SetLineStyle(2)
    for h in h_1:
        h.SetLineStyle(1)

    # --- Canvas and PDF ---
    output_pdf = build_output_pdf_name(mode, INPUT_FILES)
    canvas = ROOT.TCanvas("canvas", "Comparison", 800, 800)
    canvas.Print(f"{output_pdf}[", "pdf")

    # --- loop over histograms ---
    for i, href in enumerate(h_ref):
        canvas.Clear()
        h1 = h_1[i]
        h2 = h_2[i] if mode == 3 else None

        # pads: upper = histograms, lower = ratio
        upper_pad = ROOT.TPad("upper", "upper", 0.0, 0.30, 1.0, 1.0)
        ratio_pad = ROOT.TPad("ratio", "ratio", 0.0, 0.0, 1.0, 0.30)
        upper_pad.SetTickx(1)
        upper_pad.SetTicky(1)
        ratio_pad.SetTickx(1)
        ratio_pad.SetTicky(1)
        
        upper_pad.SetBottomMargin(0.02)
        upper_pad.SetLeftMargin(0.14)
        upper_pad.SetRightMargin(0.05)

        ratio_pad.SetRightMargin(0.05)
        ratio_pad.SetLeftMargin(0.14)
        ratio_pad.SetTopMargin(0.02)
        ratio_pad.SetBottomMargin(0.33)

        upper_pad.Draw()
        ratio_pad.Draw()

        # ======================================================
        #   UPPER PAD — HISTOGRAMS
        # ======================================================
        upper_pad.cd()

        # set max y range in such way, legend will not cover hist
        maxy = max(href.GetMaximum(), h1.GetMaximum(), (h2.GetMaximum() if h2 else 0))
        href.SetMaximum(maxy * 1.6)

        # href.GetYaxis().SetTitleOffset(1.2)

        href.Draw("HIST")
        h1.Draw("HIST SAME")
        if h2: 
            h2.Draw("HIST SAME")

        draw_text_legend(INPUT_FILES, href, h1)

        # ======================================================
        #   LOWER PAD — RATIO
        # ======================================================
        ratio_pad.cd()

        # --- ratio1 = h1 / href
        ratio1 = h1.Clone("ratio1")
        ratio1.Divide(href)
        style_ratio(ratio1, ROOT.kBlack)

        # --- ratio2 = h2 / href
        if h2:
            ratio2 = h2.Clone("ratio2")
            ratio2.Divide(href)
            style_ratio(ratio2, ROOT.kBlue)

        ratio1.Draw("E0")
        if h2: ratio2.Draw("E0")

        draw_one_line(ratio1)
        # draw_hist_errors_as_boxes(ratio1, ROOT.kBlack)
        
        canvas.Print(output_pdf, "pdf")


    canvas.Print(f"{output_pdf}]", "pdf")
    print(f"Comparison saved to: {output_pdf}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Comparison of hists (2 or 3).")
    parser.add_argument("--mode", type=int, choices=[2, 3], default=3,
                        help="  --mode 2 to compare 2 hists (one to the reference)," \
                        "       --mode 3 to compare 3 hists (two to the reference).")
    args = parser.parse_args()
    comparison_hists(mode=args.mode)

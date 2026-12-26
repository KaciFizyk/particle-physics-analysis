
/////////==================================================/////////
/////////=========Enhancing and scaling histograms=========/////////
void correct_hist(TH1F *hist, Color_t color, double cross_section_pb, double lumi_pb_inv) {
    hist->SetStats(0);
    hist->SetLineColor(color);
    hist->SetLineWidth(3);
    hist->SetMarkerStyle(20);
    hist->SetMarkerColor(color);
    hist->GetXaxis()->SetLabelSize(0);
    hist->GetYaxis()->SetLabelSize(0.05);

    hist->SetTitle("");
    hist->GetYaxis()->SetTitle("Events");
    hist->GetYaxis()->SetTitleOffset(3.2);
    hist->GetYaxis()->SetTitleSize(0.06);

    double expected_events = cross_section_pb * lumi_pb_inv;
    hist->Scale(expected_events / hist->Integral());
}

void draw_hist_errors_as_boxes(TH1F* hist, Color_t color = kBlue, int fillstyle = 3244) {
    int nbins = hist->GetNbinsX();

    for (int i = 1; i <= nbins; ++i) {
        double xlow  = hist->GetBinLowEdge(i);
        double xup   = hist->GetBinLowEdge(i+1);

        double y     = hist->GetBinContent(i);
        double yerr  = hist->GetBinError(i);

        TBox *box = new TBox(xlow, y - yerr, xup, y + yerr);
        box->SetFillColor(color);
        box->SetFillStyle(fillstyle);
        box->SetLineWidth(0);
        box->Draw("same");
    }
}


/////////==================================================/////////
/////////================Text Legend=================/////////
void draw_text(TH1F *hist1, TH1F *hist2, std::string labelhist1, std::string labelhist2, TString context="small"){
    TLatex Label_Text;

    if (context == "large") {
        // 2-pad small pad settings
        Label_Text.SetTextSize(0.04);
        Label_Text.SetTextFont(42);
        Label_Text.DrawLatexNDC(0.35, 0.4, "Pb+Pb #it{#sqrt{s_{NN}}}= 5.36 TeV");
        Label_Text.DrawLatexNDC(0.35, 0.34, "#gamma#gamma#rightarrow#gamma#gamma (SuperChic 4.2)");
        Label_Text.DrawLatexNDC(0.35, 0.27, "L=1.63 nb^{-1}");

    } else if (context == "small") {
        // full canvas settings
        Label_Text.SetTextSize(0.05);
        Label_Text.SetTextFont(42);
        Label_Text.DrawLatexNDC(0.5, 0.7, "Pb+Pb #it{#sqrt{s_{NN}}}= 5.36 TeV");
        Label_Text.DrawLatexNDC(0.5, 0.64, "#gamma#gamma#rightarrow#gamma#gamma (SuperChic 4.2)");
        Label_Text.DrawLatexNDC(0.5, 0.57, "L=1.63 nb^{-1}");
        // Label_Text.DrawLatexNDC(0.35, 0.4, "Pb+Pb #it{#sqrt{s_{NN}}}= 5.36 TeV");
        // Label_Text.DrawLatexNDC(0.35, 0.34, "#gamma#gamma#rightarrow#gamma#gamma (SuperChic 4.2)");
        // Label_Text.DrawLatexNDC(0.35, 0.27, "L=1.63 nb^{-1}");

        TLegend *leg = new TLegend(0.5, 0.43, 0.75, 0.55);
        // TLegend *leg = new TLegend(0.35, 0.13, 0.75, 0.25);

        leg->AddEntry(hist1, labelhist1.c_str(), "l");
        leg->AddEntry(hist2, labelhist2.c_str(), "l");
        leg->SetBorderSize(0);
        leg->SetTextSize(0.045);
        leg->SetTextFont(62);
        leg->Draw();
    }
}

void draw_comparison(TH1F *hist1, TH1F *hist2) {

    hist1->GetYaxis()->SetTitleOffset(1.0);
    hist1->GetXaxis()->SetTitle("");
    
    double max1 = hist1->GetMaximum();
    double max2 = hist2->GetMaximum();

    if (max1 > max2) {
        hist1->Draw("HIST");
        hist2->Draw("HIST same");
    } else {
        hist2->Draw("HIST");
        hist1->Draw("HIST same");
}

}

void draw_ratioplot(TH1F *hist1, TH1F *hist2, TString context="small") {
    TH1F* ratio = (TH1F*)hist1->Clone("ratio");
    ratio->Divide(hist1, hist2, 1.0, 1.0, "B");

    ratio->SetLineColor(kBlue);
    ratio->SetLineWidth(2);
    // ratio->GetXaxis()->SetTitle("");
    ratio->GetYaxis()->SetTitle("f_{0n0n}");
    ratio->GetYaxis()->CenterTitle(true);

    ratio->GetYaxis()->SetRangeUser(0, 1.0);
    ratio->GetYaxis()->SetNdivisions(6,5,0);

    if (context == "small") {
        // 2-pad small pad settings
        ratio->GetYaxis()->SetTitleSize(0.18);
        ratio->GetYaxis()->SetTitleOffset(0.36);
        ratio->GetYaxis()->SetLabelSize(0.12);

        ratio->GetXaxis()->SetTitleSize(0.14);
        ratio->GetXaxis()->SetTitleOffset(1);
        ratio->GetXaxis()->SetLabelSize(0.12);
    } else if (context == "large") {
        ratio->GetXaxis()->SetLabelSize(0.04);
        ratio->GetXaxis()->SetTitleOffset(1.2);
        ratio->GetXaxis()->SetTitleSize(0.04);

        ratio->GetYaxis()->SetLabelSize(0.04);
        ratio->GetYaxis()->SetTitleOffset(1.0);
        ratio->GetYaxis()->SetTitleSize(0.06);

        // full canvas settings
    }

    ratio->Draw("HIST");
    draw_hist_errors_as_boxes(ratio);
}




void plot_ratio_XnXnOnOn() {

    double lumi_pb_inv = 1.63;
    double xs_inclusive_pb = 137.7716;
    double xs_exclusive_pb = 108.3288;

	/////////==================================================/////////
	/////////================OPENING HISTOGRAMS================/////////
	TFile *file1 = TFile::Open("outputs/lbyl/output_inclusive_ion_breakup.root");
    TFile *file2 = TFile::Open("outputs/lbyl/output_exclusive_ion_breakup_00.root");


    TH1F *h_invmass_inclusive = (TH1F*)file1->Get("/Entries_without_showering/Fiducial_Cut/h_invmass");
    TH1F *h_invmass_exclusive = (TH1F*)file2->Get("/Entries_without_showering/Fiducial_Cut/h_invmass");



	correct_hist(h_invmass_inclusive, kBlue, xs_inclusive_pb, lumi_pb_inv);
    correct_hist(h_invmass_exclusive, kRed, xs_exclusive_pb, lumi_pb_inv);


	/////////==================================================/////////
	/////////================PLOTTING AND SAVING================/////////
	
    TCanvas *c = new TCanvas("c", "Comparison Plot", 800, 800);
    // c->SetBottomMargin(0.05);
    TString file_name = Form("inclusive_vs_exclusive_yytoyy_invmass.pdf");

    TPad *pad1 = new TPad("pad1", "Hists Pad", 0, 0.3, 1.0, 1.0);
    TPad *pad2 = new TPad("pad2", "Ratio Pad", 0, 0, 1, 0.3);
    pad2->SetBottomMargin(0.34);
    pad1->SetBottomMargin(0.03);
    pad2->SetTopMargin(0.03);

    pad1->SetLeftMargin(0.15);
    pad2->SetLeftMargin(0.15);
    pad1->SetTicks(1, 1);
    pad2->SetTicks(1, 1);
    pad1->Draw();
    pad2->Draw();

    pad1->cd();    
    // pad1->SetLogy();
    draw_comparison(h_invmass_inclusive, h_invmass_exclusive);
	draw_text(h_invmass_inclusive, h_invmass_exclusive, "AnAn", "0n0n", "small");

    pad2->cd();
    draw_ratioplot(h_invmass_exclusive, h_invmass_inclusive, "small");

	c->SaveAs(file_name);
	c->Clear();

    delete c;

    TCanvas *c1 = new TCanvas("c1", "Ratio Plot", 800, 800);
    c1->SetTicks(1, 1);

    TString file_name2 = Form("inclusive_vs_exclusive_yytoyy_invmass_ratio.pdf");
    c1->SetLeftMargin(0.15);
    c1->SetBottomMargin(0.11);
    draw_ratioplot(h_invmass_exclusive, h_invmass_inclusive, "large");
    draw_text(h_invmass_inclusive, h_invmass_exclusive, "AnAn", "0n0n", "large");
    c1->SaveAs(file_name2);
    c1->Clear();

    delete c1;

}



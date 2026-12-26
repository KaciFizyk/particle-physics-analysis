/////////==================================================/////////
/////////=================global variables=================/////////
/////////==================================================/////////
const TString hist_path = "/Entries_without_showering/Without_Cut/h_acoplanarity";
const TString hist_path_cut = "/Entries_without_showering/First_Cut/h_acoplanarity1";
/////////==================================================/////////

/////////==================================================/////////
/////////=========Enhancing and scaling histograms=========/////////
void correct_hist(TH1F *hist, Color_t color) {
	hist->SetStats(0);
    hist->SetLineColor(color);
    hist->SetLineWidth(2);
    hist->SetMarkerStyle(20);
    hist->SetMarkerColor(color);
    hist->GetXaxis()->SetLabelSize(0);
    hist->GetYaxis()->SetLabelSize(0.04);
    
    hist->SetTitle("");
    hist->GetYaxis()->SetTitle("Events");
    hist->GetYaxis()->SetTitleOffset(2.9);
    hist->GetYaxis()->SetTitleSize(0.05);
    
    
    hist->Scale(1.0 / hist->Integral());

}
/////////==================================================/////////
/////////================Text Legend=================/////////
void draw_text(){
    TLatex Label_Text;
    Label_Text.SetTextSize(0.04);
    Label_Text.SetTextFont(42);
    Label_Text.DrawLatexNDC(0.53, 0.75, "Pb+Pb #it{#sqrt{s_{NN}}}= 5.36 TeV");
    Label_Text.DrawLatexNDC(0.53, 0.68, "CEP gg#rightarrow#gamma#gamma (SuperChic 4.2)");
}

void draw_comparison(TH1F *hist1, TH1F *hist2, std::string labelhist1, std::string labelhist2) {


    hist1->GetYaxis()->SetTitleOffset(0.9);
    
    double max1 = hist1->GetMaximum();
    double max2 = hist2->GetMaximum();

    if (max1 > max2) {
        hist1->Draw("HIST");
        hist2->Draw("HIST same");
    } else {
        hist2->Draw("HIST");
        hist1->Draw("HIST same");
}

    TLegend *leg = new TLegend(0.53, 0.5, 0.8, 0.65);
    leg->AddEntry(hist1, labelhist1.c_str());
    leg->AddEntry(hist2, labelhist2.c_str());
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->SetTextFont(62);
    leg->Draw();

}

void draw_ratioplot(TH1F *hist1, TH1F *hist2){

    TH1F* ratio = (TH1F*)hist1->Clone("ratio");
    ratio->Divide(hist2);
    ratio->SetLineColor(kMagenta);
    ratio->SetLineWidth(2);
    ratio->GetYaxis()->SetTitleSize(0.08);
    ratio->GetYaxis()->SetTitleOffset(0.45);
    ratio->GetYaxis()->SetLabelSize(0.08);
    ratio->GetXaxis()->SetTitleSize(0.06);
    ratio->GetXaxis()->SetTitleOffset(1.2);
    ratio->GetXaxis()->SetLabelSize(0.08);
    ratio->GetXaxis()->SetTitle("Diphoton Acoplanarity");
    ratio->GetYaxis()->SetTitle("#frac{Nominal}{PDF}");
    ratio->GetYaxis()->CenterTitle(true);
    ratio->GetYaxis()->SetRangeUser(0.2, 1.8);

    ratio->Draw("HISTe");

    double xmin = ratio->GetXaxis()->GetBinLowEdge(ratio->GetXaxis()->GetFirst());
    double xmax = ratio->GetXaxis()->GetBinUpEdge(ratio->GetXaxis()->GetLast());

    TLine *line = new TLine(xmin, 1.0, xmax, 1.0);
    line->SetLineColor(kBlack);
    line->SetLineWidth(2);
    line->SetLineStyle(2);
    line->Draw("same");


}

void plot_ratio_of_2(){
	/////////==================================================/////////
	/////////================OPENING HISTOGRAMS================/////////
	TFile *file1 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_50k.root");
    TFile *file2 = TFile::Open("outputs/cep/output_evrec_cep-incoh_EPPS21nlo_CT18Anlo_Pb208_50k.root");
    TFile *file3 = TFile::Open("outputs/cep/output_evrec_cep-incoh_nCTEQ15HQ_FullNuc_208_82_50k.root");
    TFile *file4 = TFile::Open("outputs/cep/output_evrec_cep-incoh_nNNPDF30_nlo_as_0118_A208_Z82_50k.root");
    TFile *file5 = TFile::Open("outputs/cep/output_evrec_cep-incoh_TUJU21_nnlo_208_82_50k.root");
    TFile *file6 = TFile::Open("outputs/cep/output_evrec_cep-incoh_CT18ANLO_50k.root");

    //MMHT2015qed_nnlo
    //EPPS21nlo_CT18Anlo_Pb208
    //nCTEQ15HQ_FullNuc_208_82
    //nNNPDF30_nlo_as_0118_A208_Z82
    //TUJU21_nnlo_208_82
    //CT18ANLO

    TH1F *h_aco_MMHT2015qed_nnlo = (TH1F*)file1->Get(hist_path_cut);
    TH1F *h_aco_EPPS21nlo_CT18Anlo_Pb208 = (TH1F*)file2->Get(hist_path_cut);
    TH1F *h_aco_nCTEQ15HQ_FullNuc_208_82 = (TH1F*)file3->Get(hist_path_cut);
    TH1F *h_aco_nNNPDF30_nlo_as_0118_A208_Z82 = (TH1F*)file4->Get(hist_path_cut);
    TH1F *h_aco_TUJU21_nnlo_208_82 = (TH1F*)file5->Get(hist_path_cut);
    TH1F *h_aco_CT18ANLO = (TH1F*)file6->Get(hist_path_cut);

	correct_hist(h_aco_MMHT2015qed_nnlo, kBlue);
    correct_hist(h_aco_EPPS21nlo_CT18Anlo_Pb208, kRed);
    correct_hist(h_aco_nCTEQ15HQ_FullNuc_208_82, kRed);
    correct_hist(h_aco_nNNPDF30_nlo_as_0118_A208_Z82, kRed);
    correct_hist(h_aco_TUJU21_nnlo_208_82, kRed);
    correct_hist(h_aco_CT18ANLO, kRed);


	/////////==================================================/////////
	/////////================PLOTTING AND SAVING================/////////
	
    TCanvas *c = new TCanvas("c", "Ratio Plot", 800, 800);

    TString file_name = Form("ratio_MMHT2015qed_nnlo_nNNPDF30_nlo_as_0118_A208_Z82.png");

    TPad *pad1 = new TPad("pad1", "Hists Pad", 0, 0.34, 1, 1.0);
    TPad *pad2 = new TPad("pad2", "Ratio Pad", 0, 0.08, 1, 0.39);
    pad2->SetBottomMargin(0.15);
    pad1->SetLeftMargin(0.15);
    pad2->SetLeftMargin(0.15);
    pad1->SetTicks(1, 1);
    pad1->Draw();
    pad2->Draw();

    pad1->cd();    
    // pad1->SetLogy();
    draw_comparison(h_aco_MMHT2015qed_nnlo, h_aco_nNNPDF30_nlo_as_0118_A208_Z82, "MMHT2015qed_nnlo", "nNNPDF30_nlo_as_0118_A208_Z82");
	draw_text();

    pad2->cd();
    draw_ratioplot(h_aco_MMHT2015qed_nnlo, h_aco_nNNPDF30_nlo_as_0118_A208_Z82);

	c->SaveAs(file_name);
	c->Clear();

    delete c;

}


/////////==================================================/////////
/////////=================global variables=================/////////
/////////==================================================/////////
const TString hist_path = "/Entries_without_showering/Without_Cut/h_acoplanarity1";
const TString hist_path_cut = "/Entries_without_showering/Fiducial_Cut/h_acoplanarity";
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
    hist->GetYaxis()->SetLabelSize(0.05);
    hist->GetXaxis()->SetTitleOffset(1.2);
    hist->GetYaxis()->SetTitleOffset(1.2);
    hist->GetYaxis()->SetTitleSize(0.04);
    hist->SetTitle("");
    hist->GetYaxis()->SetTitle("Events / 0.005");
    hist->GetYaxis()->SetTitleOffset(1.1);
    hist->GetYaxis()->SetTitleSize(0.055);
    hist->GetXaxis()->SetLabelSize(0);
    
    
    hist->Scale(1.0 / hist->Integral());
    hist->GetYaxis()->SetRangeUser(0,0.1);
    // hist->GetXaxis()->SetRangeUser(0,0.2);
}
/////////==================================================/////////
/////////================Text Legend=================/////////
void draw_text(){
    TLatex Label_Text;
    Label_Text.SetTextSize(0.05);
    Label_Text.SetTextFont(42);
    Label_Text.DrawLatexNDC(0.45, 0.83, "Pb+Pb #it{#sqrt{s_{NN}}}= 5.36 TeV");
    Label_Text.DrawLatexNDC(0.45, 0.77, "CEP gg#rightarrow#gamma#gamma (SuperChic 4.2)");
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
    ratio->GetYaxis()->SetNdivisions(6,5,0);
    ratio->SetLineColor(hist2->GetLineColor());
    ratio->SetLineWidth(2);
    ratio->GetYaxis()->SetTitleSize(0.11);
    ratio->GetYaxis()->SetTitleOffset(0.6);
    ratio->GetYaxis()->SetLabelSize(0.11);
    ratio->GetXaxis()->SetTitleSize(0.13);
    ratio->GetXaxis()->SetTitleOffset(1.2);
    ratio->GetXaxis()->SetLabelSize(0.12);
    ratio->GetXaxis()->SetTitle("Diphoton Acoplanarity");
    ratio->GetYaxis()->SetTitle("#frac{Nominal}{PDF}");
    ratio->GetYaxis()->CenterTitle(true);
    ratio->GetYaxis()->SetRangeUser(0.5, 1.5);
    ratio->SetMarkerStyle(1);
    ratio->Draw("HISTe same");
    

    double xmin = ratio->GetXaxis()->GetBinLowEdge(ratio->GetXaxis()->GetFirst());
    double xmax = ratio->GetXaxis()->GetBinUpEdge(ratio->GetXaxis()->GetLast());

    TLine *line = new TLine(xmin, 1.0, xmax, 1.0);
    line->SetLineColor(kBlack);
    line->SetLineWidth(2);
    line->SetLineStyle(2);
    line->Draw("same");


}

TGraphAsymmErrors* hessian(TH1F *NominalHist, std::vector<TH1F*> PDF_Hists) {
    int nBins = NominalHist->GetNbinsX();
    
    std::vector<double> x, y, ex_low(nBins, 0.0), ex_high(nBins, 0.0), ey_low, ey_high;
    
    for (int i = 1; i <= nBins; i++) {
        double sum_pos = 0.0;
        double sum_neg = 0.0;
        
        double X0 = NominalHist->GetBinContent(i);
        double X_center = NominalHist->GetBinCenter(i);
        
        for (TH1F* hist : PDF_Hists) {
            double Xk = hist->GetBinContent(i);
            double diff = Xk - X0;
            
            if (diff > 0) {
                sum_neg += diff * diff;
            } else {
                sum_pos += diff * diff;
            }
        }
        double error_up = TMath::Sqrt(sum_pos);
        double error_down = TMath::Sqrt(sum_neg);

        x.push_back(X_center);
        y.push_back(X0);
        ey_low.push_back(error_down);
        ey_high.push_back(error_up);
    }
    TGraphAsymmErrors* graph = new TGraphAsymmErrors(nBins, x.data(), y.data(), 
                                                     ex_low.data(), ex_high.data(), 
                                                     ey_low.data(), ey_high.data());
    graph->SetMarkerStyle(33);
    graph->SetMarkerSize(2);
    graph->SetMarkerColor(kBlack);
    graph->SetLineColor(kBlack);
    
    
    return graph;
}

TGraphAsymmErrors* hessian_ratio(TH1F *NominalHist, std::vector<TH1F*> PDF_Hists) {
    int nBins = NominalHist->GetNbinsX();
    
    std::vector<double> x, y, ex_low(nBins, 0.0), ex_high(nBins, 0.0), ey_low, ey_high;
    
    for (int i = 1; i <= nBins; i++) {
        double sum_pos = 0.0;
        double sum_neg = 0.0;
        
        double X0 = NominalHist->GetBinContent(i);
        double X_center = NominalHist->GetBinCenter(i);
        
        for (TH1F* hist : PDF_Hists) {
            double Xk = hist->GetBinContent(i);
            double diff = Xk - X0;
            
            if (diff > 0) {
                sum_neg += diff * diff;
            } else {
                sum_pos += diff * diff;
            }
        }
        double error_up = TMath::Sqrt(sum_pos);
        double error_down = TMath::Sqrt(sum_neg);
        
        // Ratio errors (dzielimy przez nominalny X0, jeśli różny od 0)
        double ratio_value = (X0 != 0) ? 1.0 : 0.0;
        double ratio_error_up = (X0 != 0) ? error_up / X0 : 0.0;
        double ratio_error_down = (X0 != 0) ? error_down / X0 : 0.0;
        
        x.push_back(X_center);
        y.push_back(ratio_value);
        ey_low.push_back(ratio_error_down);
        ey_high.push_back(ratio_error_up);
    }
    
    TGraphAsymmErrors* graph = new TGraphAsymmErrors(nBins, x.data(), y.data(), 
                                                     ex_low.data(), ex_high.data(), 
                                                     ey_low.data(), ey_high.data());
    graph->SetMarkerStyle(20);
    graph->SetMarkerColor(kBlack);
    graph->SetLineColor(kBlack);
    
    return graph;
}


void plot_all_results(){
	/////////==================================================/////////
	/////////================OPENING HISTOGRAMS================/////////
    // PDF Members of Nominal MMHT2015qed_nnlo
	TFile *file0 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_0_50k.root");
    TFile *file1 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_1_50k.root");
    TFile *file2 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_2_50k.root");
    TFile *file3 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_3_50k.root");
    TFile *file4 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_4_50k.root");
    TFile *file5 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_5_50k.root");
    TFile *file6 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_6_50k.root");
    TFile *file7 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_7_50k.root");
    TFile *file8 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_8_50k.root");
    TFile *file9 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_9_50k.root");
    TFile *file10 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_10_50k.root");
    
    // Different PDFs
    TFile *filePDF1 = TFile::Open("outputs/cep/output_evrec_cep-incoh_TUJU21_nnlo_208_82_50k.root");
    TFile *filePDF2 = TFile::Open("outputs/cep/output_evrec_cep-incoh_CT18ANLO_50k.root");
    TFile *filePDF3 = TFile::Open("outputs/cep/output_evrec_cep-incoh_nCTEQ15HQ_FullNuc_208_82_50k.root");
    TFile *filePDF4 = TFile::Open("outputs/cep/output_evrec_cep-incoh_EPPS21nlo_CT18Anlo_Pb208_50k.root");
    TFile *filePDF5 = TFile::Open("outputs/cep/output_evrec_cep-incoh_nNNPDF30_nlo_as_0118_A208_Z82_50k.root");

    TH1F *h_aco_MMHT2015qed_nnlo_0 = (TH1F*)file0->Get(hist_path_cut);
    TH1F *h_aco_MMHT2015qed_nnlo_1 = (TH1F*)file1->Get(hist_path_cut);
    TH1F *h_aco_MMHT2015qed_nnlo_2 = (TH1F*)file2->Get(hist_path_cut);
    TH1F *h_aco_MMHT2015qed_nnlo_3 = (TH1F*)file3->Get(hist_path_cut);
    TH1F *h_aco_MMHT2015qed_nnlo_4 = (TH1F*)file4->Get(hist_path_cut);
    TH1F *h_aco_MMHT2015qed_nnlo_5 = (TH1F*)file5->Get(hist_path_cut);
    TH1F *h_aco_MMHT2015qed_nnlo_6 = (TH1F*)file6->Get(hist_path_cut);
    TH1F *h_aco_MMHT2015qed_nnlo_7 = (TH1F*)file7->Get(hist_path_cut);
    TH1F *h_aco_MMHT2015qed_nnlo_8 = (TH1F*)file8->Get(hist_path_cut);
    TH1F *h_aco_MMHT2015qed_nnlo_9 = (TH1F*)file9->Get(hist_path_cut);
    TH1F *h_aco_MMHT2015qed_nnlo_10 = (TH1F*)file10->Get(hist_path_cut);

    TH1F *h_aco_TUJU21_nnlo_208_82 = (TH1F*)filePDF1->Get(hist_path_cut);
    TH1F *h_aco_CT18ANLO = (TH1F*)filePDF2->Get(hist_path_cut);
    TH1F *h_aco_nCTEQ15HQ_FullNuc_208_82 = (TH1F*)filePDF3->Get(hist_path_cut);
    TH1F *h_aco_EPPS21nlo_CT18Anlo_Pb208 = (TH1F*)filePDF4->Get(hist_path_cut);
    TH1F *h_aco_nNNPDF30_nlo_as_0118_A208_Z82 = (TH1F*)filePDF5->Get(hist_path_cut);

	correct_hist(h_aco_MMHT2015qed_nnlo_0, kBlue);
    correct_hist(h_aco_MMHT2015qed_nnlo_1, kGreen+1);
    correct_hist(h_aco_MMHT2015qed_nnlo_2, kRed);
    correct_hist(h_aco_MMHT2015qed_nnlo_3, kMagenta+1);
    correct_hist(h_aco_MMHT2015qed_nnlo_4, kOrange-3);
    correct_hist(h_aco_MMHT2015qed_nnlo_5, kCyan);
    correct_hist(h_aco_MMHT2015qed_nnlo_6, kYellow);
    correct_hist(h_aco_MMHT2015qed_nnlo_7, kPink+6);
    correct_hist(h_aco_MMHT2015qed_nnlo_8, kOrange+4);
    correct_hist(h_aco_MMHT2015qed_nnlo_9, kViolet-5);
    correct_hist(h_aco_MMHT2015qed_nnlo_10, kSpring+5);

    correct_hist(h_aco_TUJU21_nnlo_208_82, kRed);
    correct_hist(h_aco_CT18ANLO, kGreen+1);
    correct_hist(h_aco_nCTEQ15HQ_FullNuc_208_82, kOrange-3);
    correct_hist(h_aco_EPPS21nlo_CT18Anlo_Pb208, kMagenta+1);
    correct_hist(h_aco_nNNPDF30_nlo_as_0118_A208_Z82, kYellow);
    h_aco_TUJU21_nnlo_208_82->SetName("TUJU21_nnlo_208_82_Acoplanarity");
    h_aco_CT18ANLO->SetName("CT18ANLO_Acoplanarity");
    h_aco_nCTEQ15HQ_FullNuc_208_82->SetName("nCTEQ15HQ_FullNuc_208_82_Acoplanarity");
    h_aco_EPPS21nlo_CT18Anlo_Pb208->SetName("EPPS21nlo_CT18Anlo_Pb208_Acoplanarity");
    h_aco_nNNPDF30_nlo_as_0118_A208_Z82->SetName("nNNPDF30_nlo_as_0118_A208_Z82_Acoplanarity");

    std::vector<TH1F*> pdfHists = {
        h_aco_MMHT2015qed_nnlo_1, h_aco_MMHT2015qed_nnlo_2, h_aco_MMHT2015qed_nnlo_3,
        h_aco_MMHT2015qed_nnlo_4, h_aco_MMHT2015qed_nnlo_5, h_aco_MMHT2015qed_nnlo_6,
        h_aco_MMHT2015qed_nnlo_7, h_aco_MMHT2015qed_nnlo_8, h_aco_MMHT2015qed_nnlo_9,
        h_aco_MMHT2015qed_nnlo_10
    };
    
    std::vector<TH1F*> pdfHists_Different = {
        h_aco_TUJU21_nnlo_208_82, h_aco_CT18ANLO, h_aco_nCTEQ15HQ_FullNuc_208_82,
        h_aco_EPPS21nlo_CT18Anlo_Pb208, h_aco_nNNPDF30_nlo_as_0118_A208_Z82
    };


    // PDF MEMBERS HESSIAN ERRORS
    TCanvas* c1 = new TCanvas("c1", "Hessian Error Estimation", 800, 600);
    TString file_name1 = Form("Hessian_Error_Members_50k.png");
    c1->SetTicks(1, 1);
    c1->SetLeftMargin(0.15);
    c1->SetBottomMargin(0.15);

    TGraphAsymmErrors* hessianGraph = hessian(h_aco_MMHT2015qed_nnlo_0, pdfHists);
    hessianGraph->SetTitle("");

    h_aco_MMHT2015qed_nnlo_0->Draw("hist");  // Rysujemy nominalny histogram
    // hessianGraph->Draw("PE3 same");  // Nakładamy wykres punktów z błędami
    hessianGraph->Draw("PE same");  // Nakładamy wykres punktów z błędami

    h_aco_MMHT2015qed_nnlo_0->GetXaxis()->SetTitle("Diphoton Acoplanarity");
    h_aco_MMHT2015qed_nnlo_0->GetXaxis()->SetTitleOffset(1.2);
    h_aco_MMHT2015qed_nnlo_0->GetXaxis()->SetLabelSize(0.05);
    h_aco_MMHT2015qed_nnlo_0->GetXaxis()->SetTitleSize(0.05);

    h_aco_MMHT2015qed_nnlo_0->GetYaxis()->SetTitleOffset(1.4);
    h_aco_MMHT2015qed_nnlo_0->GetYaxis()->SetTitleSize(0.05);
    hessianGraph->SetFillColorAlpha(kRed, 0.7);
    hessianGraph->SetFillStyle(3001);
    draw_text();
    
    c1->SaveAs(file_name1);
    c1->SaveAs("AllPlots.pdf(");
	c1->Clear();
    delete c1;
    
    // PDF TO OTHER VARIANTS PDFs ERRORS 
    TCanvas* c2 = new TCanvas("c2", "Variants Error Estimation", 800, 600);
    TString file_name2 = Form("Variants_PDFs_Error_50k.png");
    c2->SetTicks(1, 1);
    c2->SetLeftMargin(0.15);
    c2->SetBottomMargin(0.15);

    TGraphAsymmErrors* variantGraph = hessian(h_aco_MMHT2015qed_nnlo_0, pdfHists_Different);
    variantGraph->SetTitle("");

    h_aco_MMHT2015qed_nnlo_0->Draw("hist");  // Rysujemy nominalny histogram
    // hessianGraph->Draw("PE3 same");  // Nakładamy wykres punktów z błędami
    variantGraph->Draw("PE same");  // Nakładamy wykres punktów z błędami

    h_aco_MMHT2015qed_nnlo_0->GetXaxis()->SetTitle("Diphoton Acoplanarity");
    h_aco_MMHT2015qed_nnlo_0->GetXaxis()->SetTitleOffset(1.2);
    h_aco_MMHT2015qed_nnlo_0->GetXaxis()->SetLabelSize(0.05);
    h_aco_MMHT2015qed_nnlo_0->GetXaxis()->SetTitleSize(0.05);

    h_aco_MMHT2015qed_nnlo_0->GetYaxis()->SetTitleOffset(1.4);
    h_aco_MMHT2015qed_nnlo_0->GetYaxis()->SetTitleSize(0.05);
    hessianGraph->SetFillColorAlpha(kRed, 0.7);
    hessianGraph->SetFillStyle(3001);
    draw_text();
    
    c2->SaveAs(file_name2);
    c2->SaveAs("AllPlots.pdf");
	c2->Clear();
    delete c2;

	/////////==================================================/////////
	/////////================PLOTTING PDF NOMINAL AND MEMBERS================/////////
	
    TCanvas *c = new TCanvas("c", "Ratio Plot", 800, 800);

    TString file_name_members = Form("ratio_MMHT2015qed_nnlo_MEMBERS_50k.png");

    TPad *pad1 = new TPad("pad1", "Hists Pad", 0, 0.3, 1, 1.0);
    TPad *pad2 = new TPad("pad2", "Ratio Pad", 0, 0, 1, 0.3);
    pad2->SetTicks(1,1);
    pad2->SetBottomMargin(0.32);
    pad2->SetTopMargin(0.03);
    pad1->SetBottomMargin(0.03);
    pad1->SetLeftMargin(0.15);
    pad2->SetLeftMargin(0.15);
    pad1->SetTicks(1, 1);
    pad1->Draw();
    pad2->Draw();

    pad1->cd();    

    h_aco_MMHT2015qed_nnlo_9->Draw("HIST same");
    h_aco_MMHT2015qed_nnlo_4->Draw("HIST same");
    h_aco_MMHT2015qed_nnlo_1->Draw("HIST same");
    h_aco_MMHT2015qed_nnlo_0->Draw("HIST same");
    
    h_aco_MMHT2015qed_nnlo_2->Draw("HIST same");
    h_aco_MMHT2015qed_nnlo_3->Draw("HIST same");
    
    h_aco_MMHT2015qed_nnlo_5->Draw("HIST same");
    h_aco_MMHT2015qed_nnlo_6->Draw("HIST same");
    h_aco_MMHT2015qed_nnlo_7->Draw("HIST same");
    h_aco_MMHT2015qed_nnlo_8->Draw("HIST same");
    
    h_aco_MMHT2015qed_nnlo_10->Draw("HIST same");
    h_aco_MMHT2015qed_nnlo_0->Draw("HIST same");

    TLegend *leg = new TLegend(0.53, 0.4, 0.76, 0.74);
    leg->AddEntry(h_aco_MMHT2015qed_nnlo_0, "MMHT2015qed_nnlo (nominal)");
    leg->AddEntry(h_aco_MMHT2015qed_nnlo_1, "MMHT2015qed_nnlo_1");
    leg->AddEntry(h_aco_MMHT2015qed_nnlo_2, "MMHT2015qed_nnlo_2");
    leg->AddEntry(h_aco_MMHT2015qed_nnlo_3, "MMHT2015qed_nnlo_3");
    leg->AddEntry(h_aco_MMHT2015qed_nnlo_4, "MMHT2015qed_nnlo_4");
    leg->AddEntry(h_aco_MMHT2015qed_nnlo_5, "MMHT2015qed_nnlo_5");
    leg->AddEntry(h_aco_MMHT2015qed_nnlo_6, "MMHT2015qed_nnlo_6");
    leg->AddEntry(h_aco_MMHT2015qed_nnlo_7, "MMHT2015qed_nnlo_7");
    leg->AddEntry(h_aco_MMHT2015qed_nnlo_8, "MMHT2015qed_nnlo_8");
    leg->AddEntry(h_aco_MMHT2015qed_nnlo_9, "MMHT2015qed_nnlo_9");
    leg->AddEntry(h_aco_MMHT2015qed_nnlo_10, "MMHT2015qed_nnlo_10");
    leg->SetBorderSize(0);
    leg->SetTextSize(0.033);
    leg->SetTextFont(62);
    leg->Draw();

	draw_text();

    pad2->cd();
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_MMHT2015qed_nnlo_1);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_MMHT2015qed_nnlo_2);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_MMHT2015qed_nnlo_3);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_MMHT2015qed_nnlo_4);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_MMHT2015qed_nnlo_5);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_MMHT2015qed_nnlo_6);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_MMHT2015qed_nnlo_7);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_MMHT2015qed_nnlo_8);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_MMHT2015qed_nnlo_9);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_MMHT2015qed_nnlo_10);

    c->SaveAs(file_name_members);
	c->SaveAs("AllPlots.pdf");
	c->Clear();

    delete c;


    TCanvas *cc = new TCanvas("cc", "Ratio Plot", 800, 800);

    TString file_name_variants = Form("ratio_MMHT2015qed_nnlo_PDFsVariants_50k.png");

    TPad *pad1c = new TPad("pad1c", "Hists Pad", 0, 0.3, 1, 1.0);
    TPad *pad2c = new TPad("pad2c", "Ratio Pad", 0, 0, 1, 0.3);
    pad2c->SetTicks(1,1);
    pad2c->SetBottomMargin(0.32);
    pad2c->SetTopMargin(0.03);
    pad1c->SetBottomMargin(0.03);
    pad1c->SetLeftMargin(0.15);
    pad2c->SetLeftMargin(0.15);
    pad1c->SetTicks(1, 1);
    pad1c->Draw();
    pad2c->Draw();

    pad1c->cd();    

    h_aco_TUJU21_nnlo_208_82->Draw("HIST same");
    h_aco_TUJU21_nnlo_208_82->Draw("HIST same");
    h_aco_CT18ANLO->Draw("HIST same");
    h_aco_nCTEQ15HQ_FullNuc_208_82->Draw("HIST same");
    h_aco_EPPS21nlo_CT18Anlo_Pb208->Draw("HIST same");
    h_aco_nNNPDF30_nlo_as_0118_A208_Z82->Draw("HIST same");
    h_aco_MMHT2015qed_nnlo_0->Draw("HIST same");

    TLegend *legc = new TLegend(0.43, 0.5, 0.73, 0.74);
    legc->AddEntry(h_aco_MMHT2015qed_nnlo_0, "MMHT2015qed_nnlo (nominal)");
    legc->AddEntry(h_aco_TUJU21_nnlo_208_82, "TUJU21_nnlo_208_82");
    legc->AddEntry(h_aco_CT18ANLO, "CT18ANLO");
    legc->AddEntry(h_aco_nCTEQ15HQ_FullNuc_208_82, "nCTEQ15HQ_FullNuc_208_82");
    legc->AddEntry(h_aco_EPPS21nlo_CT18Anlo_Pb208, "EPPS21nlo_CT18Anlo_Pb208");
    legc->AddEntry(h_aco_nNNPDF30_nlo_as_0118_A208_Z82, "nNNPDF30_nlo_as_0118_A208_Z82");
    legc->SetBorderSize(0);
    legc->SetTextSize(0.035);
    legc->SetTextFont(62);
    legc->Draw();

	draw_text();

    pad2c->cd();
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_TUJU21_nnlo_208_82);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_CT18ANLO);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_nCTEQ15HQ_FullNuc_208_82);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_EPPS21nlo_CT18Anlo_Pb208);
    draw_ratioplot(h_aco_MMHT2015qed_nnlo_0, h_aco_nNNPDF30_nlo_as_0118_A208_Z82);

	cc->SaveAs(file_name_variants);
    cc->SaveAs("AllPlots.pdf)");
	cc->Clear();

    delete cc;

    
}


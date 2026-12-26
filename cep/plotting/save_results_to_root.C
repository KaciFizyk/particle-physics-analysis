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
    hist->GetYaxis()->SetLabelSize(0.04);
    hist->GetXaxis()->SetTitle("Diphoton Acoplanarity");
    hist->GetXaxis()->SetTitleOffset(1.2);
    hist->GetXaxis()->SetLabelSize(0.04);
    hist->GetYaxis()->SetTitleOffset(1.2);
    hist->GetYaxis()->SetTitleSize(0.04);
    hist->SetTitle("");
    hist->GetYaxis()->SetTitle("Events");
    hist->GetYaxis()->SetTitleOffset(0.8);
    hist->GetYaxis()->SetTitleSize(0.05);
    
    
    hist->Scale(1.0 / hist->Integral());

}


TGraphAsymmErrors* hessian(TH1F *NominalHist, std::vector<TH1F*> PDF_Hists) {
    int nBins = NominalHist->GetNbinsX();
    
    std::vector<double> x, y, ex_low(nBins, 0.0), ex_high(nBins, 0.0), ey_low, ey_high;
    
    for (int i = 1; i <= nBins; i++) { // ROOT indeksuje od 1 do nBins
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
    graph->SetMarkerStyle(20);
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


void save_results_to_root(){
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
    h_aco_MMHT2015qed_nnlo_0->SetName("MMHT2015qed_nnlo_0_Acoplanarity");
    h_aco_MMHT2015qed_nnlo_1->SetName("MMHT2015qed_nnlo_1_Acoplanarity");
    h_aco_MMHT2015qed_nnlo_2->SetName("MMHT2015qed_nnlo_2_Acoplanarity");
    h_aco_MMHT2015qed_nnlo_3->SetName("MMHT2015qed_nnlo_3_Acoplanarity");
    h_aco_MMHT2015qed_nnlo_4->SetName("MMHT2015qed_nnlo_4_Acoplanarity");
    h_aco_MMHT2015qed_nnlo_5->SetName("MMHT2015qed_nnlo_5_Acoplanarity");
    h_aco_MMHT2015qed_nnlo_6->SetName("MMHT2015qed_nnlo_6_Acoplanarity");
    h_aco_MMHT2015qed_nnlo_7->SetName("MMHT2015qed_nnlo_7_Acoplanarity");
    h_aco_MMHT2015qed_nnlo_8->SetName("MMHT2015qed_nnlo_8_Acoplanarity");
    h_aco_MMHT2015qed_nnlo_9->SetName("MMHT2015qed_nnlo_9_Acoplanarity");
    h_aco_MMHT2015qed_nnlo_10->SetName("MMHT2015qed_nnlo_10_Acoplanarity");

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

    TFile *outputFile = new TFile("outputs/cep/output_PDFs_Errors_Estimation_P.root", "RECREATE");

    TDirectory *pdfMembers = outputFile->mkdir("Nominal_to_members");
    pdfMembers->cd();

    h_aco_MMHT2015qed_nnlo_0->Write();
    h_aco_MMHT2015qed_nnlo_1->Write();
    h_aco_MMHT2015qed_nnlo_2->Write();
    h_aco_MMHT2015qed_nnlo_3->Write();
    h_aco_MMHT2015qed_nnlo_4->Write();
    h_aco_MMHT2015qed_nnlo_5->Write();
    h_aco_MMHT2015qed_nnlo_6->Write();
    h_aco_MMHT2015qed_nnlo_7->Write();
    h_aco_MMHT2015qed_nnlo_8->Write();
    h_aco_MMHT2015qed_nnlo_9->Write();
    h_aco_MMHT2015qed_nnlo_10->Write();

    TGraphAsymmErrors* hessianGraph = hessian(h_aco_MMHT2015qed_nnlo_0, pdfHists);

    hessianGraph->SetName("MMHT2015qed_nnlo_0_HessianErrors");
    hessianGraph->GetXaxis()->SetTitle("Diphoton Acoplanarity");
    hessianGraph->GetYaxis()->SetTitle("Events");
    hessianGraph->GetXaxis()->SetRangeUser(0, 0.15);
    hessianGraph->SetTitle("");

    hessianGraph->Write();

    TGraphAsymmErrors* hessianGraphRatio = hessian_ratio(h_aco_MMHT2015qed_nnlo_0, pdfHists);

    hessianGraphRatio->SetName("Ratio_MMHT2015qed_nnlo_0_HessianErrors");
    hessianGraphRatio->GetYaxis()->SetTitle("#frac{Error}{Nominal}");
    hessianGraphRatio->GetXaxis()->SetTitle("Diphoton Acoplanarity");
    hessianGraphRatio->GetXaxis()->SetRangeUser(0, 0.15);
    hessianGraphRatio->SetTitle("");

    hessianGraphRatio->Write();

    outputFile->cd();
    TDirectory *pdfVariants = outputFile->mkdir("Nominal_to_different_PDFs");
    pdfVariants->cd();

    h_aco_MMHT2015qed_nnlo_0->Write();
    h_aco_TUJU21_nnlo_208_82->Write();
    h_aco_CT18ANLO->Write();
    h_aco_nCTEQ15HQ_FullNuc_208_82->Write();
    h_aco_EPPS21nlo_CT18Anlo_Pb208->Write();
    h_aco_nNNPDF30_nlo_as_0118_A208_Z82->Write();

    TGraphAsymmErrors* variantGraph = hessian(h_aco_MMHT2015qed_nnlo_0, pdfHists_Different);

    variantGraph->SetName("MMHT2015qed_nnlo_0_PDFsVariants");
    variantGraph->GetXaxis()->SetTitle("Diphoton Acoplanarity");
    variantGraph->GetYaxis()->SetTitle("Events");
    variantGraph->GetXaxis()->SetRangeUser(0, 0.15);
    variantGraph->SetTitle("");

    variantGraph->Write();

    TGraphAsymmErrors* variantGraphRatio = hessian_ratio(h_aco_MMHT2015qed_nnlo_0, pdfHists_Different);

    variantGraphRatio->SetName("Ratio_MMHT2015qed_nnlo_0_PDFsVariants");
    variantGraphRatio->GetYaxis()->SetTitle("#frac{Error}{Nominal}");
    variantGraphRatio->GetXaxis()->SetTitle("Diphoton Acoplanarity");
    variantGraphRatio->GetXaxis()->SetRangeUser(0, 0.15);
    variantGraphRatio->SetTitle("");

    variantGraphRatio->Write();

    outputFile->Close();
}


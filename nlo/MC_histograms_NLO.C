void draw_label() {
    TLatex latex;
    latex.SetNDC();
    latex.SetTextSize(0.04);
    latex.DrawLatex(0.15, 0.85, "LbLatNLO");
}

void differential_cross_section(TH1F* hist, double_t sigma_MC, double_t N_tot_MC){

	// cout << "Liczba binow: " << hist->GetNbinsX() << endl;
	for (int i=1; i <= hist->GetNbinsX(); i++){
	
		double_t N_i = hist->GetBinContent(i);
		double_t delta_x_i = hist->GetBinWidth(i);
		double_t L_MC = N_tot_MC / sigma_MC;

        if (delta_x_i == 0) continue;

		double_t diff_cross_i = N_i / (L_MC * delta_x_i);
        double_t diff_cross_error_i = hist->GetBinError(i) / (L_MC * delta_x_i);

		hist->SetBinContent(i, diff_cross_i);
		hist->SetBinError(i, diff_cross_error_i);
        // cout << "error after (error before / (L_MC * width)) for bin " << i << ": " << hist->GetBinError(i) << endl;

	}

}

double_t total_cross_section(TH1F* hist){
	double_t cross_section = 0.0;
	for(int i=1; i <= hist->GetNbinsX(); i++){
		cross_section += hist->GetBinContent(i) * hist->GetBinWidth(i);
	}
	return cross_section;
}

void MC_histograms_NLO(){

    TFile *file = TFile::Open("samples/nlo/sample_LbLatNLO_LO_merged.root");
    TString inputName = file->GetName();
    TString baseName = gSystem->BaseName(inputName);
    baseName.ReplaceAll(".root", "_output.root");

    TTree *tree = (TTree*)file->Get("Tree");


    std::vector <double_t> *px = nullptr;
    std::vector <double_t> *py = nullptr;
    std::vector <double_t> *pz = nullptr;
    std::vector <double_t> *E = nullptr;
    tree->SetBranchAddress("px", &px);
    tree->SetBranchAddress("py", &py);
    tree->SetBranchAddress("pz", &pz);
    tree->SetBranchAddress("E", &E);
    
    std::vector <int> *pdg = nullptr;
    std::vector <int> *mother1 = nullptr;
    std::vector <int> *mother2 = nullptr;
    std::vector <int> *isfinal = nullptr;
    int eventsize;
    tree->SetBranchAddress("pdg", &pdg);
    tree->SetBranchAddress("mother1", &mother1);
    tree->SetBranchAddress("mother2", &mother2);
    tree->SetBranchAddress("isfinal", &isfinal);
    tree->SetBranchAddress("eventsize", &eventsize);

    
	Double_t bin_invmass[6] = {4, 5, 10, 15, 20, 30};
	Double_t bin_rapidity[5] = {0, 0.6, 1.2, 1.8, 2.4};
	Double_t bin_pmean[7] = {2, 2.5,3.5,4.5,6,8,30};
    Double_t bin_costheta[5] = {0, 0.25, 0.5, 0.75, 1};
	
    TH1F *h_invmass = new TH1F("h_invmass", "Invariant Mass; m_{#gamma#gamma} [GeV]; d#sigma_{fid}/dm_{#gamma#gamma} [nb/GeV]", 5, bin_invmass);
    TH1F *h_rapidity = new TH1F("h_rapidity", "Rapidity; |y_{#gamma#gamma}|; d#sigma_{fid}/d|y_{#gamma#gamma}| [nb]", 4, bin_rapidity);
    TH1F *h_pmean = new TH1F("h_pmean", "Average p_{T}; (p_{T}^{#gamma1}+p_{T}^{#gamma2}) / 2 [GeV]; d#sigma_{fid}/d((p_{T}^{#gamma1}+p_{T}^{#gamma2}) / 2) [nb/GeV]", 6, bin_pmean);
    TH1F *h_costheta = new TH1F("h_costheta", "cos(#theta*); |cos(#theta*)|; d#sigma_{fid}/d|cos(#theta*)| [nb]", 4, bin_costheta);
    TH1F *h_acoplanarity = new TH1F("h_acoplanarity", "Acoplanarity; A_{#phi}; d#sigma_{fid}/dA_{#phi} [nb]", 10, 0, 0.025);

    
    
    //////// ======== MAIN LOOP ======== /////////
    
    TLorentzVector p1, p2;

    Long64_t nEntries = tree->GetEntries();

    cout << "Processing file: " << file->GetName() << endl;
    cout << "Events in file: " << nEntries << endl;
    
    for (Long64_t i = 0; i < nEntries; i++) {
    
        tree->GetEntry(i); 
        std::vector<int> photons_indexes;

        for (int j = 0; j < px->size(); j++){
            if (((*pdg)[j] == 22) && (*isfinal)[j] == 1){
                photons_indexes.push_back(j);
                }
            }
        
        if (photons_indexes.size() == 2) {
        
        	photons_indexes.push_back(0);
        	photons_indexes.push_back(1);
        	int index_1 = photons_indexes.at(0);
            int index_2 = photons_indexes.at(1);
            
            p1.SetPxPyPzE(px->at(index_1), py->at(index_1), pz->at(index_1), E->at(index_1));
            p2.SetPxPyPzE(px->at(index_2), py->at(index_2), pz->at(index_2), E->at(index_2));
            
            
            double pt1 = p1.Pt();
            double pt2 = p2.Pt();
            double phi1 = p1.Phi();
            double phi2 = p2.Phi();
            double rapidity1 = p1.Rapidity();
            double rapidity2 = p2.Rapidity();
            
            double pt_mean = (pt1+pt2)/2;
            double invmass = (p1 + p2).M();
            double costheta = TMath::Abs(TMath::TanH((rapidity1-rapidity2)/2));
            
            double delta_phi = TMath::Abs(phi1 - phi2);
            if (delta_phi > TMath::Pi()) {
                delta_phi = 2 * TMath::Pi() - delta_phi;
            }
            double acoplanarity = 1 - delta_phi / TMath::Pi();
            
            
            h_pmean->Fill(pt_mean);
            h_invmass->Fill(invmass);
            h_rapidity->Fill(TMath::Abs((p1+p2).Rapidity()));
            h_costheta->Fill(costheta);
            h_acoplanarity->Fill(acoplanarity);
        }
            
        photons_indexes.clear();
    }
        
    double sigma_MC = 138.691; // LO
    // double sigma_MC = 149.285; // NLO
    
    cout << "Generated events: " << nEntries << endl;
    cout << "Selected events: " << h_pmean->Integral() << endl;

    differential_cross_section(h_pmean, sigma_MC, h_pmean->Integral());
    differential_cross_section(h_invmass, sigma_MC, h_invmass->Integral());
    differential_cross_section(h_rapidity, sigma_MC, h_rapidity->Integral());
    differential_cross_section(h_costheta, sigma_MC, h_costheta->Integral());
    differential_cross_section(h_acoplanarity, sigma_MC, h_acoplanarity->Integral());

    cout << "Total cross section for " << h_pmean->GetName() << ": " << total_cross_section(h_pmean) << " nb" << endl;
    cout << "Total events: " << h_pmean->Integral() << endl;
    cout << "Total cross section for " << h_invmass->GetName() << ": " << total_cross_section(h_invmass) << " nb" << endl;
    cout << "Total events: " << h_invmass->Integral() << endl;
    cout << "Total cross section for " << h_rapidity->GetName() << ": " << total_cross_section(h_rapidity) << " nb" << endl;
    cout << "Total events: " << h_rapidity->Integral() << endl;
    cout << "Total cross section for " << h_costheta->GetName() << ": " << total_cross_section(h_costheta) << " nb" << endl;
    cout << "Total events: " << h_costheta->Integral() << endl;
    cout << "Total cross section for " << h_acoplanarity->GetName() << ": " << total_cross_section(h_acoplanarity) << " nb" << endl;


    h_pmean->SetMinimum(0.02);
    h_invmass->SetMinimum(0.009);
    h_rapidity->GetYaxis()->SetRangeUser(0, 160);
    h_costheta->GetYaxis()->SetRangeUser(0, 300);
    



    // ======== ZAPIS DO PLIKU ROOT ========
    TString outputName = "outputs/nlo/" + baseName;
    TFile *outputFile = TFile::Open(outputName, "RECREATE");
    
    h_pmean->Write();
    h_invmass->Write();
    h_rapidity->Write();
    h_costheta->Write();
    h_acoplanarity->Write();
    
    outputFile->Close();
    
    
    
    
}


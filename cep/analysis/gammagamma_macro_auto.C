



void gammagamma_macro_superchic_single(TString inputFile, TString outputFile) {

    TFile *file = TFile::Open("samples/cep/evrec_cep-incoh_MMHT2015qed_nnlo.root"); // opens root file
    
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


    TLorentzVector p1, p2;
    
    int total_events = tree->GetEntries();

    // Control Histograms - before fiducial requirements
    TH1F *h_pt1 = new TH1F("h_pt1", "Transverse Momentum; p_{T} [GeV]; Events", 100, 0, 14);
    TH1F *h_eta1 = new TH1F("h_eta1", "Pseudorapidity; #eta; Events", 100, -3, 3);
    TH1F *h_phi1 = new TH1F("h_phi1", "Azimuthal Angle; #it{#phi}; Events", 100, -4, 4);
    TH1F *h_rapidity1 = new TH1F("h_rapidity1", "Rapidity; y; Events", 100, -3, 3);
    TH1F *h_deltaphi1 = new TH1F("h_deltaphi1", "#Delta #phi between photons; #Delta #phi; Events", 100, 3, 3.2);
    TH1F *h_acoplanarity1 = new TH1F("h_acoplanarity1", "Diphoton Acoplanarity; 1-|#Delta #phi / #pi|; Events", 100, 0, 0.2);
    TH1F *h_invmass1 = new TH1F("h_invmass1", "Diphoton Invariant Mass; m_{#gamma#gamma} [GeV]; Events", 100, 0, 30);
    TH1F *h_total_pt1 = new TH1F("h_total_pt1", "Total Diphoton Transverse Momentum; p_{T}^{#gamma#gamma} [GeV]; Events", 100, 0, 2.2);
    TH1F *h_cos_theta1 = new TH1F("h_cos_theta1", "|cos(#theta *)|; |cos(#theta *)|; Events", 100, 0, 1 );

    TH1F *h_leading_photon_et1 = new TH1F("h_leading_photon_et1", "Leading photon Et; Leading photon E_{T} [GeV]; Events", 100, 0, 14);
    TH1F *h_subleading_photon_et1 = new TH1F("h_subleading_photon_et1", "Subleading photon Et; Subleading photon E_{T} [GeV]; Events", 100, 0, 14);
    TH1F *h_leading_photon_eta1 = new TH1F("h_leading_photon_eta1", "Leading photon pseudorapidity; Leading photon #eta; Events", 100, -3, 3);
    TH1F *h_subleading_photon_eta1 = new TH1F("h_subleading_photon_eta1", "Subleading photon pseudorapidity; Subleading photon #eta; Events", 100, -3, 3);

    TH1F *h_sc_asymmetry1 = new TH1F("h_sc_asymmetry1", "Scalar Asymmetry; A_{s}; Events", 100, 0, 0.1);
    TH1F *h_vec_asymmetry1 = new TH1F("h_vec_asymmetry1", "Vector Asymmetry; A_{v}; Events", 100, 0, 1000);
    
    // Cuts - fiducial requirements
    TH1F *h_pt = new TH1F("h_pt", "Transverse Momentum; p_{T} [GeV]; Events", 14, 0, 14);
    TH1F *h_eta = new TH1F("h_eta", "Pseudorapidity; #eta; Events", 10, -3, 3);
    TH1F *h_phi = new TH1F("h_phi", "Azimuthal Angle; #it{#phi}; Events", 10, -4, 4);
    TH1F *h_rapidity = new TH1F("h_rapidity", "Rapidity; y; Events", 10, -3, 3);
    TH1F *h_deltaphi = new TH1F("h_deltaphi", "#Delta #phi between photons; #Delta #phi; Events", 10, 3, 3.2);
    TH1F *h_acoplanarity = new TH1F("h_acoplanarity", "Diphoton Acoplanarity; 1-|#Delta #phi / #pi|; Events", 24, 0, 0.12);
    TH1F *h_invmass = new TH1F("h_invmass", "Diphoton Invariant Mass; m_{#gamma#gamma} [GeV]; Events", 30, 0, 30);
    TH1F *h_total_pt = new TH1F("h_total_pt", "Total Diphoton Transverse Momentum; p_{T}^{#gamma#gamma} [GeV]; Events", 11, 0, 2.2);
    TH1F *h_cos_theta = new TH1F("h_cos_theta", "|cos(#theta *)|; |cos(#theta *)|; Events", 10, 0, 1 );

    TH1F *h_leading_photon_et = new TH1F("h_leading_photon_et", "Leading photon Et; Leading photon E_{T} [GeV]; Events", 14, 0, 14);
    TH1F *h_subleading_photon_et = new TH1F("h_subleading_photon_et", "Subleading photon Et; Subleading photon E_{T} [GeV]; Events", 14, 0, 14);
    TH1F *h_leading_photon_eta = new TH1F("h_leading_photon_eta", "Leading photon pseudorapidity; Leading photon #eta; Events", 10, -3, 3);
    TH1F *h_subleading_photon_eta = new TH1F("h_subleading_photon_eta", "Subleading photon pseudorapidity; Subleading photon #eta; Events", 10, -3, 3);

    TH1F *h_sc_asymmetry = new TH1F("h_sc_asymmetry", "Scalar Asymmetry; A_{s}; Events", 24, 0, 0.12);
    TH1F *h_vec_asymmetry = new TH1F("h_vec_asymmetry", "Vector Asymmetry; A_{v}; Events", 25, 0, 500);

    // Cutflow
    TH1F *h_cutflow = new TH1F("h_cutflow", "Cutflow; Cuts; Events", 6, 0, 6);
    h_cutflow->GetXaxis()->SetBinLabel(1,"All - MC settings");
    h_cutflow->GetXaxis()->SetBinLabel(2,"p_{T} > 2.0 GeV + |#eta| < 2.4");
    // h_cutflow->GetXaxis()->SetBinLabel(3,"p_{T}^{#gamma#gamma} < 1 GeV + Aco < 0.01");            //signal region
    h_cutflow->GetXaxis()->SetBinLabel(3, "p_{T}^{#gamma#gamma} < 1 GeV + Aco > 0.01");              //control region
    
    
    //////// ======== MAIN LOOP ======== /////////

    std::cout << "Generation over loop ..." << std::endl;

    for (int i = 0; i < total_events; i++){

        tree->GetEntry(i);
        
        std::vector<int> photons_indexes;

        h_cutflow->Fill(0); // All
        
		cout << "Event: " << i+1 << endl;
        
        for (int j = 0; j < px->size(); j++){

            // Two photons in final state
            if ((*pdg)[j] == 22 && (*isfinal)[j] == 1){
                photons_indexes.push_back(j);
                }
            }

        
        if (photons_indexes.size() == 2){
            
            int index_1 = photons_indexes.at(0);
            int index_2 = photons_indexes.at(1);
            p1.SetPxPyPzE(px->at(index_1), py->at(index_1), pz->at(index_1), E->at(index_1));
            p2.SetPxPyPzE(px->at(index_2), py->at(index_2), pz->at(index_2), E->at(index_2));
            double_t eta1 = p1.Eta();
            double_t eta2 = p2.Eta();
            double_t pt1 = p1.Pt();
            double_t pt2 = p2.Pt();
            double_t rapidity1 = p1.Rapidity();
			double_t rapidity2 = p2.Rapidity();
			double_t phi1 = p1.Phi();
            double_t phi2 = p2.Phi();

        // Fiducial requirements - first
        if (eta1 > -2.4 && eta2 > -2.4 && eta1 < 2.4 && eta2 < 2.4 && pt1 > 2 && pt2 > 2){ 
            
            // Basic variables
            h_pt1->Fill(pt1);
            h_pt1->Fill(pt2);
            h_eta1->Fill(eta1);
            h_eta1->Fill(eta2);
            h_rapidity1->Fill(rapidity1);
            h_rapidity1->Fill(rapidity2);
            h_phi1->Fill(phi1);
            h_phi1->Fill(phi2);
			
            double_t delta_phi = TMath::Abs(phi1 - phi2);
            if (delta_phi > TMath::Pi()){delta_phi = 2 * TMath::Pi() - delta_phi;}
            h_deltaphi1->Fill(delta_phi);
            
            double_t acoplanarity = 1 - delta_phi / TMath::Pi();
            h_acoplanarity1->Fill(acoplanarity);

			TVector2 pt_sum(px->at(index_1) + px->at(index_2), py->at(index_1) + py->at(index_2));
			TVector2 pt_sub(px->at(index_1) - px->at(index_2), py->at(index_1) - py->at(index_2));
			double_t P_transverse = (pt_sub.Mod())/2;

			// Value of pT sum vector
			double_t total_pt = pt_sum.Mod();
			h_total_pt1->Fill(total_pt);

			// Invariant mass of diphoton
            double_t invmass = (p1 + p2).M();
            h_invmass1->Fill(invmass);
            
            // Cosinus Theta of diphoton
            double_t costheta = TMath::Abs(TMath::TanH((rapidity1-rapidity2)/2));
            h_cos_theta1->Fill(costheta);

            // Leading and subleading photons
            if (p1.E() > p2.E()){
           
                h_leading_photon_et1->Fill(pt1);
                h_leading_photon_eta1->Fill(eta1);
                h_subleading_photon_et1->Fill(pt2);
                h_subleading_photon_eta1->Fill(eta2);
            }
            else if(p2.E() > p1.E()){
            
                h_leading_photon_et1->Fill(pt2);
                h_leading_photon_eta1->Fill(eta2);
                h_subleading_photon_et1->Fill(pt1);
                h_subleading_photon_eta1->Fill(eta1);
            }
            
            // Scalar and Vector asymmetry of diphoton
            double_t scalar_asymmetry = TMath::Abs((TMath::Abs(pt1) - TMath::Abs(pt2)) / (TMath::Abs(pt1) + TMath::Abs(pt2)));
            h_sc_asymmetry1->Fill(scalar_asymmetry);
            double_t vector_asymmetry = TMath::Abs(TMath::Abs(pt1 + pt2)) / (TMath::Abs(pt1 - pt2));
            h_vec_asymmetry1->Fill(vector_asymmetry);
            
            
            h_cutflow->Fill(1); // 2.4 < |eta| + pt_yy > 2.0

        // Fiducial requirements - second
		if (total_pt < 1 && acoplanarity > 0.01){
			
            h_cutflow->Fill(2); // total_pt < 1 GeV

            h_pt->Fill(pt1);
            h_pt->Fill(pt2);
            h_eta->Fill(eta1);
            h_eta->Fill(eta2);
            h_rapidity->Fill(rapidity1);
            h_rapidity->Fill(rapidity2);
            h_phi->Fill(phi1);
            h_phi->Fill(phi2);
            h_deltaphi->Fill(delta_phi);
            h_acoplanarity->Fill(acoplanarity);
			h_total_pt->Fill(total_pt);
            h_invmass->Fill(invmass);
            h_cos_theta->Fill(costheta);

            if (p1.E() > p2.E()){
                h_leading_photon_et->Fill(pt1);
                h_leading_photon_eta->Fill(eta1);
                h_subleading_photon_et->Fill(pt2);
                h_subleading_photon_eta->Fill(eta2);
            }
            else if(p2.E() > p1.E()){
                h_leading_photon_et->Fill(pt2);
                h_leading_photon_eta->Fill(eta2);
                h_subleading_photon_et->Fill(pt1);
                h_subleading_photon_eta->Fill(eta1);
            }
            h_sc_asymmetry->Fill(scalar_asymmetry);
            h_vec_asymmetry->Fill(vector_asymmetry);
		}
        }
        photons_indexes.clear();
    }
}
    
    std::cout << "Saving histograms ..." << std::endl;


    //////// ======== HISTOGRAMS SAVING TO NEW .ROOT FILE ======== /////////

    TString full_path = directory + output_filename;
    
    TFile *newfile = new TFile(full_path, "RECREATE");

    newfile->cd();

    h_cutflow->Write();

    TDirectory *maindir = newfile->mkdir("Entries_without_showering");
    maindir->cd();
    
    TDirectory *dir1 = maindir->mkdir("Without_Cut"); // all entries
    dir1->cd();

    h_pt1->Write();
    h_eta1->Write();
    h_phi1->Write();
    h_rapidity1->Write();
	h_deltaphi1->Write();
    h_acoplanarity1->Write();
    h_invmass1->Write();
    h_total_pt1->Write();
    h_cos_theta1->Write();
    h_leading_photon_et1->Write();
    h_subleading_photon_et1->Write();
    h_leading_photon_eta1->Write();
    h_subleading_photon_eta1->Write();
    h_sc_asymmetry1->Write();
    h_vec_asymmetry1->Write();
    
    newfile->cd();
    maindir->cd();
    
    TDirectory *dir2 = maindir->mkdir("Fiducial_Cut"); // p_T > 1 GeV
    dir2->cd();
    
    h_pt->Write();
    h_eta->Write();
    h_phi->Write();
    h_rapidity->Write();
	h_deltaphi->Write();
    h_acoplanarity->Write();
    h_invmass->Write();
    h_total_pt->Write();
    h_cos_theta->Write();
    h_leading_photon_et->Write();
    h_subleading_photon_et->Write();
    h_leading_photon_eta->Write();
    h_subleading_photon_eta->Write();
    h_sc_asymmetry->Write();
    h_vec_asymmetry->Write();

    newfile->cd();
    maindir->cd();      
	
    newfile->Close(); 

    cout << "Done." << endl;
	
}

void gammagamma_macro_superchic_auto() {

    std::vector<TString> inputFiles = {
        "samples/cep/evrec_cep-incoh_MMHT2015qed_nnlo.root",
        "samples/cep/evrec_cep-incoh_MMHT2015qed_nnlo_1.root",
        "samples/cep/evrec_cep-incoh_MMHT2015qed_nnlo_2.root",
    };

    TString outputDirectory = "outputs/cep/";

    for (const auto& inputFile : inputFiles) {

        TString baseName = inputFile;
        baseName.ReplaceAll("samples/cep/", "");
        baseName.ReplaceAll(".root", "");

        TString outputFile = outputDirectory + "TESToutput_" + baseName + ".root";

        gammagamma_macro_superchic_single(inputFile, outputFile);
    }
}

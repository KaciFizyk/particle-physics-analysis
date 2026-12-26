/////////==================================================/////////
/////////=========== Output File Path and Name ============/////////
/////////==================================================/////////
TString directory = "outputs/lbyl/";
TString output_filename = "output_evrec_yytoyy_502tev.root";
/////////==================================================/////////

double calculate_delta_phi(const TLorentzVector& p1, const TLorentzVector& p2) {
    double dphi = std::abs(p1.Phi() - p2.Phi());
    if (dphi > TMath::Pi()) dphi = 2 * TMath::Pi() - dphi;
    return dphi;
}

double calculate_acoplanarity(const TLorentzVector& p1, const TLorentzVector& p2) {
    double dphi = std::abs(p1.Phi() - p2.Phi());
    if (dphi > TMath::Pi()) dphi = 2 * TMath::Pi() - dphi;
    double acoplanarity = 1 - dphi / TMath::Pi();
    return acoplanarity;
}

double calculate_costhetastar(const TLorentzVector& p1, const TLorentzVector& p2) {
    return TMath::Abs(TMath::TanH((p1.Rapidity() - p2.Rapidity())/2));
}

double calculate_scalar_asymmetry(const TLorentzVector& p1, const TLorentzVector& p2)  {
    double scalar_asymmetry = TMath::Abs((TMath::Abs(p1.Pt()) - TMath::Abs(p2.Pt())) / (TMath::Abs(p1.Pt()) + TMath::Abs(p2.Pt())));
    return scalar_asymmetry;
}

double calculate_vector_asymmetry(const TLorentzVector& p1, const TLorentzVector& p2)  {
    double vector_asymmetry = TMath::Abs(TMath::Abs(p1.Pt() + p2.Pt())) / (TMath::Abs(p1.Pt() - p2.Pt()));
    return vector_asymmetry;
}

double calculate_modulation(const TLorentzVector& p1, const TLorentzVector& p2){
    TVector2 p1T(p1.Px(), p1.Py());
    TVector2 p2T(p2.Px(), p2.Py());

    TVector2 P_vec = 0.5 * (p1T - p2T);
    TVector2 q_vec = p1T + p2T;

    double P_mod = P_vec.Mod();
    double q_mod = q_vec.Mod();

    double cos_phi = (P_vec.X() * q_vec.X() + P_vec.Y() * q_vec.Y()) / (P_mod * q_mod);
    // double dot = P_vec * q_vec;
    // double cross = P_vec.X() * q_vec.Y() - P_vec.Y() * q_vec.X();
    // double phi = TMath::ATan2(cross, dot);
    // if (phi < 0) phi = phi + 2 * TMath::Pi();
    return TMath::ACos(cos_phi);
    // return phi;

}

void yytoyy(){ //main macro

    // TFile *file = TFile::Open("samples/cep/evrec_cep-incoh_MMHT2015qed_nnlo_0_50k.root"); // opens root file
    TFile *file = TFile::Open("samples/lbyl_superchic/evrec_yytoyy_502tev.root"); // opens root file

    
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

    // std::vector <int> *pdg = nullptr;
    // std::vector <int> *mother = nullptr;
    // std::vector <int> *status = nullptr;
    // int eventsize;
    // tree->SetBranchAddress("pdg", &pdg);
    // tree->SetBranchAddress("mother", &mother);
    // tree->SetBranchAddress("status", &status);
    // tree->SetBranchAddress("eventsize", &eventsize);


    TLorentzVector p1, p2;
    
    int total_events = tree->GetEntries();
    
    // Cuts - fiducial requirements
    TH1F *h_pt = new TH1F("h_pt", "Transverse Momentum; p_{T} [GeV]; Events", 14, 0, 14);
    TH1F *h_eta = new TH1F("h_eta", "Pseudorapidity; #eta; Events", 10, -3, 3);
    TH1F *h_phi = new TH1F("h_phi", "Azimuthal Angle; #it{#phi}; Events", 10, -4, 4);
    TH1F *h_rapidity = new TH1F("h_rapidity", "Rapidity; y; Events", 10, -3, 3);
    TH1F *h_deltaphi = new TH1F("h_deltaphi", "#Delta #phi between photons; #Delta #phi; Events", 20, 3, 3.2);
    TH1F *h_deltaR = new TH1F("h_deltaR", "#Delta R; #Delta R; Events", 20, 0, 10);

    TH1F *h_acoplanarity = new TH1F("h_acoplanarity", "Diphoton Acoplanarity; 1-|#Delta #phi / #pi|; Events", 24, 0, 0.12);
    TH1F *h_invmass = new TH1F("h_invmass", "Diphoton Invariant Mass; m_{#gamma#gamma} [GeV]; Events", 30, 0, 30);
    TH1F *h_total_pt = new TH1F("h_total_pt", "Total Diphoton Transverse Momentum; p_{T}^{#gamma#gamma} [GeV]; Events", 11, 0, 2.2);
    TH1F *h_cos_theta = new TH1F("h_cos_theta", "|cos(#theta *)|; |cos(#theta *)|; Events", 10, 0, 1 );

    TH1F *h_leading_photon_et = new TH1F("h_leading_photon_et", "Leading photon Et; Leading photon E_{T} [GeV]; Events", 14, 0, 14);
    TH1F *h_subleading_photon_et = new TH1F("h_subleading_photon_et", "Subleading photon Et; Subleading photon E_{T} [GeV]; Events", 14, 0, 14);
    TH1F *h_leading_photon_eta = new TH1F("h_leading_photon_eta", "Leading photon pseudorapidity; Leading photon #eta; Events", 10, -3, 3);
    TH1F *h_subleading_photon_eta = new TH1F("h_subleading_photon_eta", "Subleading photon pseudorapidity; Subleading photon #eta; Events", 10, -3, 3);

    TH1F *h_sc_asymmetry = new TH1F("h_sc_asymmetry", "Scalar Asymmetry; A_{s}; Events", 20, 0, 0.05);
    TH1F *h_vec_asymmetry = new TH1F("h_vec_asymmetry", "Vector Asymmetry; A_{v}; Events", 25, 0, 500);

    TH1F *h_azimuthal_anglePQ = new TH1F("h_azimuthal_anglePQ", "Azimuthal Angle Modulation; #it{#phi}; Events", 100, 0, 3.15);

    // Cutflow
    TH1F *h_cutflow = new TH1F("h_cutflow", "Cutflow; Cuts; Events", 6, 0, 6);
    h_cutflow->GetXaxis()->SetBinLabel(1,"All - MC settings");
    h_cutflow->GetXaxis()->SetBinLabel(2,"p_{T} > 2.0 GeV + |#eta| < 2.4");
    h_cutflow->GetXaxis()->SetBinLabel(3,"control reg");

    
    //////// ======== MAIN LOOP ======== /////////
    std::cout << "Running over loop..." << std::endl;

    for (int i = 1; i < total_events+1; ++i) {
        tree->GetEntry(i);
        std::vector<int> photons_indexes;

        h_cutflow->Fill(0); // All
        if (i % 10000 == 0) {std::cout << "Events done: " << i << std::endl;}

        for (size_t j = 0; j < px->size(); ++j) {
            if ((*pdg)[j] == 22 && (*isfinal)[j] == 1) {
            // if ((*pdg)[j] == 22 && (*status)[j] == 23) {
                photons_indexes.push_back(j);
            }
        }

        if (photons_indexes.size() == 2){
            int index_1 = photons_indexes.at(0);
            int index_2 = photons_indexes.at(1);
            p1.SetPxPyPzE(px->at(index_1), py->at(index_1), pz->at(index_1), E->at(index_1));
            p2.SetPxPyPzE(px->at(index_2), py->at(index_2), pz->at(index_2), E->at(index_2));

            if (p1.Pt() <= 2 || p2.Pt() <= 2) continue;
            if (std::abs(p1.Eta()) >= 2.4 || std::abs(p2.Eta()) >= 2.4) continue;

            h_cutflow->Fill(1);

            // if (calculate_acoplanarity(p1, p2) < 0.01 || (p1+p2).Pt() > 1 ) continue;
            h_cutflow->Fill(2);
            
            // Basic variables
            h_pt->Fill(p1.Pt());
            h_pt->Fill(p2.Pt());
            h_eta->Fill(p1.Eta());
            h_eta->Fill(p2.Eta());
            h_rapidity->Fill(p1.Rapidity());
            h_rapidity->Fill(p2.Rapidity());
            h_phi->Fill(p1.Phi());
            h_phi->Fill(p2.Phi());
            
            h_deltaphi->Fill(calculate_delta_phi(p1, p2));
            h_deltaR->Fill(p1.DeltaR(p2));
            h_acoplanarity->Fill(calculate_acoplanarity(p1, p2));
            h_cos_theta->Fill(calculate_costhetastar(p1, p2));

            h_total_pt->Fill((p1+p2).Pt());
            h_invmass->Fill((p1+p2).M());

            h_sc_asymmetry->Fill(calculate_scalar_asymmetry(p1, p2));
            h_vec_asymmetry->Fill(calculate_vector_asymmetry(p1, p2));
            h_azimuthal_anglePQ->Fill(calculate_modulation(p1, p2));

            // h_azimuthal_anglePQ->Fill((p1+p2).Phi()-p1.Phi());

            // Leading and subleading photons
            if (p1.Pt() > p2.Pt()){
                h_leading_photon_et->Fill(p1.Pt());
                h_leading_photon_eta->Fill(p1.Eta());
                h_subleading_photon_et->Fill(p2.Pt());
                h_subleading_photon_eta->Fill(p2.Eta());
            }
            else if(p2.Pt() > p1.Pt()){
                h_leading_photon_et->Fill(p2.Pt());
                h_leading_photon_eta->Fill(p2.Eta());
                h_subleading_photon_et->Fill(p1.Pt());
                h_subleading_photon_eta->Fill(p1.Eta());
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
    
    TDirectory *dir2 = maindir->mkdir("Hists");
    dir2->cd();
    
    h_pt->Write();
    h_eta->Write();
    h_phi->Write();
    h_rapidity->Write();
	h_deltaphi->Write();
    h_acoplanarity->Write();
    h_deltaR->Write();
    h_invmass->Write();
    h_total_pt->Write();
    h_cos_theta->Write();
    h_leading_photon_et->Write();
    h_subleading_photon_et->Write();
    h_leading_photon_eta->Write();
    h_subleading_photon_eta->Write();
    h_sc_asymmetry->Write();
    h_vec_asymmetry->Write();
    h_azimuthal_anglePQ->Write();

    newfile->cd();
    maindir->cd();      
	
    newfile->Close(); 

    cout << "Done." << endl;
	
}

/////////==================================================/////////
/////////=========== Output File Path and Name ============/////////
/////////==================================================/////////
TString directory = "outputs/yytoee/";
TString output_filename = "ntuple_sc5.6_output_yytoee.root";
/////////==================================================/////////

//EPPS21nlo_CT18Anlo_Pb208
//MMHT2015qed_nnlo
//nCTEQ15HQ_FullNuc_208_82
//nNNPDF30_nlo_as_0118_A208_Z82
//TUJU21_nnlo_208_82
//CT18ANLO

void yytoee_superchic_macro(){ //main macro

    TFile *file = TFile::Open("samples/yytoee/evrec_yytoee.root"); // opens root file
    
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
    TH1F *h_deltaphi1 = new TH1F("h_deltaphi1", "#Delta #phi between electrons; #Delta #phi; Events", 100, 3, 3.2);
    TH1F *h_acoplanarity1 = new TH1F("h_acoplanarity1", "Dielectron Acoplanarity; 1-|#Delta #phi / #pi|; Events", 100, 0, 0.2);
    TH1F *h_invmass1 = new TH1F("h_invmass1", "Dielectron Invariant Mass; m_{ee} [GeV]; Events", 100, 0, 30);
    TH1F *h_total_pt1 = new TH1F("h_total_pt1", "Total Dielectron Transverse Momentum; p_{T}^{ee} [GeV]; Events", 100, 0, 2.2);
    TH1F *h_cos_theta1 = new TH1F("h_cos_theta1", "|cos(#theta *)|; |cos(#theta *)|; Events", 100, 0, 1 );

    TH1F *h_leading_electron_et1 = new TH1F("h_leading_electron_et1", "Leading electron Et; Leading electron E_{T} [GeV]; Events", 100, 0, 14);
    TH1F *h_subleading_electron_et1 = new TH1F("h_subleading_electron_et1", "Subleading electron Et; Subleading electron E_{T} [GeV]; Events", 100, 0, 14);
    TH1F *h_leading_electron_eta1 = new TH1F("h_leading_electron_eta1", "Leading electron pseudorapidity; Leading electron #eta; Events", 100, -3, 3);
    TH1F *h_subleading_electron_eta1 = new TH1F("h_subleading_electron_eta1", "Subleading electron pseudorapidity; Subleading electron #eta; Events", 100, -3, 3);

    TH1F *h_sc_asymmetry1 = new TH1F("h_sc_asymmetry1", "Scalar Asymmetry; A_{s}; Events", 100, 0, 0.1);
    TH1F *h_vec_asymmetry1 = new TH1F("h_vec_asymmetry1", "Vector Asymmetry; A_{v}; Events", 100, 0, 1000);
    
    // Cuts - fiducial requirements
    TH1F *h_pt = new TH1F("h_pt", "Transverse Momentum; p_{T} [GeV]; Events", 14, 0, 14);
    TH1F *h_eta = new TH1F("h_eta", "Pseudorapidity; #eta; Events", 10, -3, 3);
    TH1F *h_phi = new TH1F("h_phi", "Azimuthal Angle; #it{#phi}; Events", 10, -4, 4);
    TH1F *h_rapidity = new TH1F("h_rapidity", "Rapidity; y; Events", 10, -3, 3);
    TH1F *h_deltaphi = new TH1F("h_deltaphi", "#Delta #phi between electrons; #Delta #phi; Events", 10, 3, 3.2);
    TH1F *h_acoplanarity = new TH1F("h_acoplanarity", "Dielectron Acoplanarity; 1-|#Delta #phi / #pi|; Events", 24, 0, 0.12);
    TH1F *h_invmass = new TH1F("h_invmass", "Dielectron Invariant Mass; m_{ee} [GeV]; Events", 30, 0, 30);
    TH1F *h_total_pt = new TH1F("h_total_pt", "Total Dielectron Transverse Momentum; p_{T}^{ee} [GeV]; Events", 11, 0, 2.2);
    TH1F *h_cos_theta = new TH1F("h_cos_theta", "|cos(#theta *)|; |cos(#theta *)|; Events", 10, 0, 1 );

    TH1F *h_leading_electron_et = new TH1F("h_leading_electron_et", "Leading electron Et; Leading electron E_{T} [GeV]; Events", 14, 0, 14);
    TH1F *h_subleading_electron_et = new TH1F("h_subleading_electron_et", "Subleading electron Et; Subleading electron E_{T} [GeV]; Events", 14, 0, 14);
    TH1F *h_leading_electron_eta = new TH1F("h_leading_electron_eta", "Leading electron pseudorapidity; Leading electron #eta; Events", 10, -3, 3);
    TH1F *h_subleading_electron_eta = new TH1F("h_subleading_electron_eta", "Subleading electron pseudorapidity; Subleading electron #eta; Events", 10, -3, 3);

    TH1F *h_sc_asymmetry = new TH1F("h_sc_asymmetry", "Scalar Asymmetry; A_{s}; Events", 24, 0, 0.12);
    TH1F *h_vec_asymmetry = new TH1F("h_vec_asymmetry", "Vector Asymmetry; A_{v}; Events", 25, 0, 500);

    // Cutflow
    TH1F *h_cutflow = new TH1F("h_cutflow", "Cutflow; Cuts; Events", 6, 0, 6);
    h_cutflow->GetXaxis()->SetBinLabel(1,"All - MC settings");
    h_cutflow->GetXaxis()->SetBinLabel(2,"p_{T} > 2.0 GeV + |#eta| < 2.4");
    // h_cutflow->GetXaxis()->SetBinLabel(3,"p_{T}^{ee} < 1 GeV + Aco < 0.01");            //signal region
    h_cutflow->GetXaxis()->SetBinLabel(3, "p_{T}^{ee} < 1 GeV + Aco > 0.01");              //control region
    
    TH1F *h_truth_e_pt = new TH1F("h_truth_e_pt", ";electron p_{T}^{truth} [GeV]; Events", 11, bins_pt);
    Double_t bins_pt[12] = {0., 1., 2., 3., 4., 5., 7., 10., 15., 20., 25., 50. };


    //////// ======== MAIN LOOP ======== /////////

    std::cout << "Generation over loop ..." << std::endl;

    for (int i = 0; i < total_events; i++){

        tree->GetEntry(i);
        
        std::vector<int> electrons_indexes;

        h_cutflow->Fill(0); // All
        
		cout << "Event: " << i+1 << endl;
        
        for (int j = 0; j < px->size(); j++){

            // Two electrons in final state
            if (((*pdg)[j] == 11  || (*pdg)[j] == -11) && (*isfinal)[j] == 1){
                electrons_indexes.push_back(j);
                }
            }

        
        if (electrons_indexes.size() == 2){
            
            int index_1 = electrons_indexes.at(0);
            int index_2 = electrons_indexes.at(1);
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
        if (eta1 > -2.5 && eta2 > -2.5 && eta1 < 2.5 && eta2 < 2.5 && pt1 > 3 && pt2 > 3){ 
            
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

			// Invariant mass of dielectron
            double_t invmass = (p1 + p2).M();
            h_invmass1->Fill(invmass);
            
            // Cosinus Theta of dielectron
            double_t costheta = TMath::Abs(TMath::TanH((rapidity1-rapidity2)/2));
            h_cos_theta1->Fill(costheta);

            // Leading and subleading electrons
            if (pt1 > pt2){
           
                h_leading_electron_et1->Fill(pt1);
                h_leading_electron_eta1->Fill(eta1);
                h_subleading_electron_et1->Fill(pt2);
                h_subleading_electron_eta1->Fill(eta2);
            }
            else if(pt2 > pt1){
            
                h_leading_electron_et1->Fill(pt2);
                h_leading_electron_eta1->Fill(eta2);
                h_subleading_electron_et1->Fill(pt1);
                h_subleading_electron_eta1->Fill(eta1);
            }
            
            // Scalar and Vector asymmetry of dielectron
            double_t scalar_asymmetry = TMath::Abs((TMath::Abs(pt1) - TMath::Abs(pt2)) / (TMath::Abs(pt1) + TMath::Abs(pt2)));
            h_sc_asymmetry1->Fill(scalar_asymmetry);
            double_t vector_asymmetry = TMath::Abs(TMath::Abs(pt1 + pt2)) / (TMath::Abs(pt1 - pt2));
            h_vec_asymmetry1->Fill(vector_asymmetry);
            
            h_truth_e_pt->Fill(pt1);
            h_truth_e_pt->Fill(pt2);

            h_cutflow->Fill(1); // 2.4 < |eta| + pt_yy > 2.0

        // Fiducial requirements - second
		if (total_pt < 1){
			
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

            if (pt1 > pt2){
                h_leading_electron_et->Fill(pt1);
                h_leading_electron_eta->Fill(eta1);
                h_subleading_electron_et->Fill(pt2);
                h_subleading_electron_eta->Fill(eta2);
            }
            else if(pt2 > pt1){
                h_leading_electron_et->Fill(pt2);
                h_leading_electron_eta->Fill(eta2);
                h_subleading_electron_et->Fill(pt1);
                h_subleading_electron_eta->Fill(eta1);
            }
            h_sc_asymmetry->Fill(scalar_asymmetry);
            h_vec_asymmetry->Fill(vector_asymmetry);
		}
        }
        electrons_indexes.clear();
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
    h_leading_electron_et1->Write();
    h_subleading_electron_et1->Write();
    h_leading_electron_eta1->Write();
    h_subleading_electron_eta1->Write();
    h_sc_asymmetry1->Write();
    h_vec_asymmetry1->Write();

    h_truth_e_pt->Write();
    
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
    h_leading_electron_et->Write();
    h_subleading_electron_et->Write();
    h_leading_electron_eta->Write();
    h_subleading_electron_eta->Write();
    h_sc_asymmetry->Write();
    h_vec_asymmetry->Write();

    newfile->cd();
    maindir->cd();      
	
    newfile->Close(); 

    cout << "Done." << endl;
	
}

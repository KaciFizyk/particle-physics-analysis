/////////==================================================/////////
/////////=========== Output File Path and Name ============/////////
/////////==================================================/////////
TString directory = "outputs/pions/";
TString output_filename = "output_pions_background_pairpair.root";
/////////==================================================/////////

void calculate_angles(const TLorentzVector& a, const TLorentzVector& b,
                      double &dphi, double &deta, double &dR, double &aco, double &costheta,
                      double &scr, double &vec) {
    dphi = TMath::Abs(a.Phi() - b.Phi());
    if (dphi > TMath::Pi()) dphi = 2.0 * TMath::Pi() - dphi;
    deta = a.Eta() - b.Eta();
    dR = TMath::Sqrt(deta*deta + dphi*dphi);
    aco = 1.0 - dphi / TMath::Pi();
    costheta = TMath::Abs(TMath::TanH((a.Rapidity()-b.Rapidity())/2));

    scr = TMath::Abs((TMath::Abs(a.Pt()) - TMath::Abs(b.Pt())) / (TMath::Abs(a.Pt()) + TMath::Abs(b.Pt())));
    vec = TMath::Abs(TMath::Abs(a.Pt() + b.Pt())) / (TMath::Abs(a.Pt() - b.Pt()));
}

bool isInAcceptance(const TLorentzVector& ph, double eta_cut = 2.4, double pt_cut = 2.0) {
    return (TMath::Abs(ph.Eta()) < eta_cut && ph.Pt() > pt_cut);
}

bool isMergedPair(const TLorentzVector& a, const TLorentzVector& b, 
                  double mergeDeltaR = 1, double mergedPtCut = 2.0) {
    double dphi = TMath::Abs(a.Phi() - b.Phi());
    if (dphi > TMath::Pi()) dphi = 2.0 * TMath::Pi() - dphi;
    double deta = a.Eta() - b.Eta();
    double dR = TMath::Sqrt(deta*deta + dphi*dphi);
    TLorentzVector merged = a + b;
    // cout << dR << " " << merged.Pt() << endl;
    return (dR < mergeDeltaR && merged.Pt() > mergedPtCut);
}

void pions_upcgen(){ //main macro


    TFile *file = TFile::Open("samples/pions/pions_background_50k.root"); // opens root file
    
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
    std::vector <int> *mother = nullptr;
    std::vector <int> *status = nullptr;
    int eventsize;
    tree->SetBranchAddress("pdg", &pdg);
    tree->SetBranchAddress("mother", &mother);
    tree->SetBranchAddress("status", &status);
    tree->SetBranchAddress("eventsize", &eventsize);



    TLorentzVector p1, p2, p3, p4, pi1, pi2;
    
    int total_events = tree->GetEntries();

    // Pion reconstruction
    TH1F *h_pion_pt1 = new TH1F("h_pion_pt1", "Transverse Momentum; p_{T}^{#gamma#gamma} [GeV]; Events / 0.02", 40, 2, 2.8);
    TH1F *h_pion_eta1 = new TH1F("h_pion_eta1", "Pseudorapidity; #eta_{#gamma#gamma}; Events / 0.2", 30, -3, 3);
    TH1F *h_pion_phi1 = new TH1F("h_pion_phi1", "Azimuthal Angle; #it{#phi_{#gamma#gamma}}; Events / 0.2", 40, -4, 4);
    TH1F *h_pion_invmass1 = new TH1F("h_pion_invmass1", "Diphoton Invariant Mass; m_{#gamma#gamma} [GeV]; Events / 0.004", 5, 0.125, 0.145);
    TH1F *h_pion_total_pt1 = new TH1F("h_pion_total_pt1", "Transverse Momentum p_{T}; p_{T}^{#pi^{0}#pi^{0}}; Events / 0.05", 20, 0, 1 );
    TH1F *h_pion_deltaphi1 = new TH1F("h_pion_deltaphi1", "#Delta #phi; #Delta #phi; Events / 0.01", 15, 3.05, 3.2);
    TH1F *h_pion_acoplanarity1 = new TH1F("h_pion_acoplanarity1", "Acoplanarity; 1-|#Delta #phi / #pi|; Events / 0.002", 15, 0, 0.03);
    TH1F *h_system_total_pt1 = new TH1F("h_system_total_pt1", "Transverse Momentum p_{T}; p_{T}^{#gamma#gamma}; Events / 0.05", 10, 0, 0.5 );
    TH1F *h_system_invmass1 = new TH1F("h_system_invmass1", "Dipion Invariant Mass; m_{#pi^{0}#pi^{0}} [GeV]; Events / 0.1", 30, 3, 6);

    // 4 photons
    TH1F *h_pt1 = new TH1F("h_pt1", "Transverse Momentum; p_{T} [GeV]; Events / 0.1", 30, 0, 3);
    TH1F *h_eta1 = new TH1F("h_eta1", "Pseudorapidity; #eta; Events / 0.2", 30, -3, 3);
    TH1F *h_phi1 = new TH1F("h_phi1", "Azimuthal Angle; #it{#phi}; Events / 0.2", 40, -4, 4);
    TH1F *h_rapidity1 = new TH1F("h_rapidity1", "Rapidity; y; Events / 0.2", 30, -3, 3);


    // 2 photons each from same pion
    TH1F *h_delta_phi1 = new TH1F("h_delta_phi1", "#Delta #phi; #Delta #phi; Events / 0.2", 16, 0, 3.2);
    TH1F *h_acoplanarity1 = new TH1F("h_acoplanarity1", "Acoplanarity; 1-|#Delta #phi / #pi|; Events / 0.05", 20, 0, 1);
    TH1F *h_cos_theta1 = new TH1F("h_cos_theta1", "|cos(#theta *)|; |cos(#theta *)|; Events / 0.05", 20, 0, 1 );
    TH1F *h_delta_R1 = new TH1F("h_delta_R1", "#Delta R; #Delta R; Events / 0.05", 20, 0, 1);
    TH1F *h_sc_asymmetry1 = new TH1F("h_sc_asymmetry1", "Scalar Asymmetry; A_{s}; Events / 0.02", 50, 0, 1);
    TH1F *h_vec_asymmetry1 = new TH1F("h_vec_asymmetry1", "Vector Asymmetry; A_{v}; Events / 2", 50, 0, 100);
    // pion 1
    TH1F *h_leading_photon_et_pi11 = new TH1F("h_leading_photon_et_pi11", "Leading photon Et - #pi^{0}_{1}; Leading photon E_{T} [GeV]; Events / 0.1", 30, 0, 3);
    TH1F *h_subleading_photon_et_pi11 = new TH1F("h_subleading_photon_et_pi11", "Subleading photon Et - #pi^{0}_{1}; Subleading photon E_{T} [GeV]; Events / 0.1", 30, 0, 3);
    TH1F *h_leading_photon_eta_pi11 = new TH1F("h_leading_photon_eta_pi11", "Leading photon pseudorapidity - #pi^{0}_{1}; Leading photon #eta; Events / 0.2", 30, -3, 3);
    TH1F *h_subleading_photon_eta_pi11 = new TH1F("h_subleading_photon_eta_pi11", "Subleading photon pseudorapidity - #pi^{0}_{1}; Subleading photon #eta; Events / 0.2", 30, -3, 3);
    // pion 2
    TH1F *h_leading_photon_et_pi21 = new TH1F("h_leading_photon_et_pi21", "Leading photon Et - #pi^{0}_{2}; Leading photon E_{T} [GeV]; Events / 0.1", 30, 0, 3);
    TH1F *h_subleading_photon_et_pi21 = new TH1F("h_subleading_photon_et_pi21", "Subleading photon Et - #pi^{0}_{2}; Subleading photon E_{T} [GeV]; Events / 0.1", 30, 0, 3);
    TH1F *h_leading_photon_eta_pi21 = new TH1F("h_leading_photon_eta_pi21", "Leading photon pseudorapidity - #pi^{0}_{2}; Leading photon #eta; Events / 0.2", 30, -3, 3);
    TH1F *h_subleading_photon_eta_pi21 = new TH1F("h_subleading_photon_eta_pi21", "Subleading photon pseudorapidity - #pi^{0}_{2}; Subleading photon #eta; Events / 0.2", 30, -3, 3);

    // CUT

    TH1F *h_eta = new TH1F("h_eta", "Pseudorapidity; #eta; Events / 0.6", 10, -3, 3);
    TH1F *h_rapidity = new TH1F("h_rapidity", "Rapidity; y; Events / 0.6", 10, -3, 3);
    TH1F *h_delta_phi = new TH1F("h_delta_phi", "#Delta #phi; #Delta #phi; Events / 0.01", 20, 3, 3.2);
    TH1F *h_acoplanarity = new TH1F("h_acoplanarity", "Acoplanarity; 1-|#Delta #phi / #pi|; Events / 0.005", 24, 0, 0.12);
    TH1F *h_cos_theta = new TH1F("h_cos_theta", "|cos(#theta *)|; |cos(#theta *)|; Events / 0.1", 10, 0, 1 );
    TH1F *h_total_pt = new TH1F("h_total_pt", "Total Transverse Momentum p_{T}; p_{T}^{#gamma#gamma}; Events / 0.2", 11, 0, 2.2 );
    TH1F *h_delta_R = new TH1F("h_delta_R", "#Delta R; #Delta R; Events / 0.04", 10, 3, 3.4);
    TH1F *h_invmass = new TH1F("h_invmass", "Invariant Mass; m_{#gamma#gamma} [GeV]; Events / 1", 30, 0, 30);
    TH1F *h_sc_asymmetry = new TH1F("h_sc_asymmetry", "Scalar Asymmetry; A_{s}; Events / 0.005", 24, 0, 0.12);
    TH1F *h_vec_asymmetry = new TH1F("h_vec_asymmetry", "Vector Asymmetry; A_{v}; Events / 2", 50, 0, 100);
    TH1F *h_leading_photon_et = new TH1F("h_leading_photon_et", "Leading photon Et - #pi^{0}_{1}; Leading photon E_{T} [GeV]; Events / 1", 14, 0, 14);
    TH1F *h_subleading_photon_et = new TH1F("h_subleading_photon_et", "Subleading photon Et - #pi^{0}_{1}; Subleading photon E_{T} [GeV]; Events / 1", 14, 0, 14);
    TH1F *h_leading_photon_eta = new TH1F("h_leading_photon_eta", "Leading photon pseudorapidity - #pi^{0}_{1}; Leading photon #eta; Events / 0.6", 10, -3, 3);
    TH1F *h_subleading_photon_eta = new TH1F("h_subleading_photon_eta", "Subleading photon pseudorapidity - #pi^{0}_{1}; Subleading photon #eta; Events / 0.6", 10, -3, 3);
  

    // Cutflow
    TH1F *h_cutflow = new TH1F("h_cutflow", "Cutflow; Cuts; Events", 6, 0, 6);
    h_cutflow->GetXaxis()->SetBinLabel(1,"All - MC settings");
    h_cutflow->GetXaxis()->SetBinLabel(2,"|#eta| < 2.5");
    // h_cutflow->GetXaxis()->SetBinLabel(3,"p_{T}^{#gamma#gamma} < 1 GeV + Aco < 0.01");            //signal region
    h_cutflow->GetXaxis()->SetBinLabel(3, "p_{T}^{#gamma#gamma} < 1 GeV + Aco > 0.01");              //control region
    
    
    //////// ======== MAIN LOOP ======== /////////
    int events_within_acceptance = 0;
    int events_with_merged = 0;

    std::cout << "Generation over loop ..." << std::endl;

    for (int i = 0; i < total_events; i++){

        tree->GetEntry(i);
        
        std::vector<int> photons_indexes;

        h_cutflow->Fill(0); // All
        
		// cout << "Event: " << i+1 << endl;
        
        for (int j = 0; j < px->size(); j++){


            if ((*pdg)[j] == 22 && (*status)[j] == 33){
                photons_indexes.push_back(j);
                }
            }

        
        if (photons_indexes.size() == 4){
            
            
            int index_1 = photons_indexes.at(0);
            int index_2 = photons_indexes.at(1);
            int index_3 = photons_indexes.at(2);
            int index_4 = photons_indexes.at(3);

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

            p3.SetPxPyPzE(px->at(index_3), py->at(index_3), pz->at(index_3), E->at(index_3));
            p4.SetPxPyPzE(px->at(index_4), py->at(index_4), pz->at(index_4), E->at(index_4));
            
            double_t eta3 = p3.Eta();
            double_t eta4 = p4.Eta();
            double_t pt3 = p3.Pt();
            double_t pt4 = p4.Pt();
            double_t rapidity3 = p3.Rapidity();
			double_t rapidity4 = p4.Rapidity();
			double_t phi3 = p3.Phi();
            double_t phi4 = p4.Phi();

            bool merged_from_pion1 = isMergedPair(p1, p2);
            bool merged_from_pion2 = isMergedPair(p3, p4);
            // if (!merged_from_pion1 || !merged_from_pion2) continue;
            events_with_merged++;
            

            // Basic variables
            h_pt1->Fill(pt1);
            h_pt1->Fill(pt2);
            h_pt1->Fill(pt3);
            h_pt1->Fill(pt4);

            h_eta1->Fill(eta1);
            h_eta1->Fill(eta2);
            h_eta1->Fill(eta3);
            h_eta1->Fill(eta4);

            h_rapidity1->Fill(rapidity1);
            h_rapidity1->Fill(rapidity2);
            h_rapidity1->Fill(rapidity3);
            h_rapidity1->Fill(rapidity4);

            h_phi1->Fill(phi1);
            h_phi1->Fill(phi2);
            h_phi1->Fill(phi3);
            h_phi1->Fill(phi4);
			
            pi1 = p1+p2;
            pi2 = p3+p4;
            double_t pt_pion1 = (pi1).Pt();
            double_t pt_pion2 = (pi2).Pt();

            double_t eta_pion1 = (pi1).Eta();
            double_t eta_pion2 = (pi2).Eta();

            double_t phi_pion1 = (pi1).Phi();
            double_t phi_pion2 = (pi2).Phi();

            h_pion_pt1->Fill(pt_pion1);
			h_pion_pt1->Fill(pt_pion2);

            double_t pt_pions = (p1 + p2 + p3 + p4).Pt();
            h_system_total_pt1->Fill(pt_pions);

            h_pion_eta1->Fill(eta_pion1);
			h_pion_eta1->Fill(eta_pion2);
            h_pion_phi1->Fill(phi_pion1);
			h_pion_phi1->Fill(phi_pion2);

            double delta_phi_pion, delta_eta_pion, delta_R_pion, aco_pion, costheta_pion, scr_pion, vec_pion;
            calculate_angles(pi1,pi2,delta_phi_pion,delta_eta_pion,delta_R_pion,aco_pion,costheta_pion, scr_pion, vec_pion);

            h_pion_deltaphi1->Fill(delta_phi_pion);
            h_pion_acoplanarity1->Fill(aco_pion);

            double_t invmass_pion1 = (pi1).M();
            double_t invmass_pion2 = (pi2).M();
            double_t invmass_pions = (p1 + p2 + p3 + p4).M();
            h_pion_invmass1->Fill(invmass_pion1);
            h_pion_invmass1->Fill(invmass_pion2);
            h_system_invmass1->Fill(invmass_pions);
            h_pion_total_pt1->Fill((pi1+pi2).Pt());

            double delta_phi1, delta_eta1, delta_R1, aco1, costheta1, scr1, vec1;
            double delta_phi2, delta_eta2, delta_R2, aco2, costheta2, scr2, vec2;
            calculate_angles(p1,p2,delta_phi1,delta_eta1,delta_R1,aco1,costheta1, scr1, vec1);
            calculate_angles(p3,p4,delta_phi2,delta_eta2,delta_R2,aco2,costheta2, scr2, vec2);

            h_delta_phi1->Fill(delta_phi1);
            h_delta_phi1->Fill(delta_phi2);

            h_cos_theta1->Fill(costheta1);
            h_cos_theta1->Fill(costheta2);

            h_acoplanarity1->Fill(aco1);
            h_acoplanarity1->Fill(aco2);

            h_delta_R1->Fill(delta_R1);
            h_delta_R1->Fill(delta_R2);
            
            h_sc_asymmetry1->Fill(scr1);
            h_sc_asymmetry1->Fill(scr2);

            h_vec_asymmetry1->Fill(vec1);
            h_vec_asymmetry1->Fill(vec2);

            // Leading and subleading photons
            if (pt1 > pt2){
                h_leading_photon_et_pi11->Fill(pt1);
                h_leading_photon_eta_pi11->Fill(eta1);
                h_subleading_photon_et_pi11->Fill(pt2);
                h_subleading_photon_eta_pi11->Fill(eta2);
            }
            else if(pt2 > pt1){
            
                h_leading_photon_et_pi11->Fill(pt2);
                h_leading_photon_eta_pi11->Fill(eta2);
                h_subleading_photon_et_pi11->Fill(pt1);
                h_subleading_photon_eta_pi11->Fill(eta1);
            }
            if (pt3 > pt4){
                h_leading_photon_et_pi21->Fill(pt3);
                h_leading_photon_eta_pi21->Fill(eta3); 
                h_subleading_photon_et_pi21->Fill(pt4);
                h_subleading_photon_eta_pi21->Fill(eta4);
            }
            else if(pt4 > pt3){
                h_leading_photon_et_pi21->Fill(pt4);
                h_leading_photon_eta_pi21->Fill(eta4);
                h_subleading_photon_et_pi21->Fill(pt3);
                h_subleading_photon_eta_pi21->Fill(eta3);
            }
            

            TLorentzVector photon_from_pion1;
            if (p1.Pt() > p2.Pt()) photon_from_pion1 = p1;
            else photon_from_pion1 = p2;

            TLorentzVector photon_from_pion2;
            if (p3.Pt() > p4.Pt()) photon_from_pion2 = p3;
            else photon_from_pion2 = p4;

            // Sprawdź czy obydwa spełniają kryterium akceptacji
            bool acc1 = isInAcceptance(photon_from_pion1);
            bool acc2 = isInAcceptance(photon_from_pion2);

            if (acc1 && acc2) {
                if (photon_from_pion1.Pt() > 2.0 && photon_from_pion2.Pt() > 2.0) {

                    double delta_phi, delta_eta, delta_R, acoplanarity, costheta, scr, vec;
                    calculate_angles(photon_from_pion1, photon_from_pion2, delta_phi, delta_eta, delta_R,
                                        acoplanarity, costheta, scr, vec);

                    // if (acoplanarity > 0.01) continue;
                    
                    cout << "Photon1 pT: " << photon_from_pion1.Pt() << " | Photon2 pT: " << photon_from_pion2.Pt() << endl;

                    events_within_acceptance++;

                    h_eta->Fill(photon_from_pion1.Eta());
                    h_eta->Fill(photon_from_pion2.Eta());
                    h_rapidity->Fill(photon_from_pion1.Rapidity());
                    h_rapidity->Fill(photon_from_pion2.Rapidity());
                    h_invmass->Fill((photon_from_pion1+photon_from_pion2).M());
                    h_total_pt->Fill((photon_from_pion1+photon_from_pion2).Pt());
                    h_delta_phi->Fill(delta_phi);
                    h_cos_theta->Fill(costheta);
                    h_acoplanarity->Fill(acoplanarity);
                    cout << delta_R << endl;
                    h_delta_R->Fill(delta_R);
                    h_sc_asymmetry->Fill(scr);
                    h_vec_asymmetry->Fill(vec);
                    if (photon_from_pion1.Pt() > photon_from_pion2.Pt()){
                        h_leading_photon_et->Fill(photon_from_pion1.Pt());
                        h_leading_photon_eta->Fill(photon_from_pion1.Eta());
                        h_subleading_photon_et->Fill(photon_from_pion2.Pt());
                        h_subleading_photon_eta->Fill(photon_from_pion2.Eta());
                    }
                    else if(photon_from_pion2.Pt() > photon_from_pion1.Pt()){
                    
                        h_leading_photon_et->Fill(photon_from_pion2.Pt());
                        h_leading_photon_eta->Fill(photon_from_pion2.Eta());
                        h_subleading_photon_et->Fill(photon_from_pion1.Pt());
                        h_subleading_photon_eta->Fill(photon_from_pion1.Eta());
                    }

                }
            }


            
            


            h_cutflow->Fill(1);
            
        }
        photons_indexes.clear();
    }

    
    std::cout << "Saving histograms ..." << std::endl;

    cout << "Events within acceptance: " << events_within_acceptance << endl;
    cout << "Events with merged photons: " << events_with_merged << endl;
    // cout << "Events with photons within detector's acceptance: " << events_with_GoodPhotons << endl;

    //////// ======== HISTOGRAMS SAVING TO NEW .ROOT FILE ======== /////////

    TString full_path = directory + output_filename;
    
    TFile *newfile = new TFile(full_path, "RECREATE");

    newfile->cd();

    h_cutflow->Write();

    TDirectory *maindir = newfile->mkdir("Entries_without_showering");
    maindir->cd();
    
    TDirectory *dir1 = maindir->mkdir("Pions"); // all entries
    dir1->cd();

    h_pion_pt1->Write();
    h_pion_eta1->Write();
    h_pion_phi1->Write();
    h_pion_invmass1->Write();
    h_pion_deltaphi1->Write();
    h_pion_acoplanarity1->Write();
    h_system_invmass1->Write();
    h_system_total_pt1->Write();

    newfile->cd();
    maindir->cd();
    
    TDirectory *dir2 = maindir->mkdir("Photons pairs from Pion");
    dir2->cd(); 

    h_pt1->Write();
    h_eta1->Write();
    h_phi1->Write();
    h_rapidity1->Write();
	h_delta_phi1->Write();
    h_acoplanarity1->Write();
    h_cos_theta1->Write();
    h_delta_R1->Write();
    h_leading_photon_et_pi11->Write();
    h_subleading_photon_et_pi11->Write();
    h_leading_photon_eta_pi11->Write();
    h_subleading_photon_eta_pi11->Write();
    h_leading_photon_et_pi21->Write();
    h_subleading_photon_et_pi21->Write();
    h_leading_photon_eta_pi21->Write();
    h_subleading_photon_eta_pi21->Write();
    h_sc_asymmetry1->Write();
    h_vec_asymmetry1->Write();
    
    TDirectory *dir3 = maindir->mkdir("Second Type Background");
    dir3->cd();
    h_eta->Write();
    h_rapidity->Write();
	h_delta_phi->Write();
    h_acoplanarity->Write();
    h_invmass->Write();
    h_total_pt->Write();
    h_cos_theta->Write();
    h_delta_R->Write();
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

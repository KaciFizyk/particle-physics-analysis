
void correct_hist(TH1F *hist, Color_t color) {
	hist->SetStats(0);
    hist->SetLineColor(kBlack);
    hist->SetLineWidth(3);
    hist->SetMarkerStyle(20);
    hist->SetMarkerColor(color);
    hist->SetFillColorAlpha(color, 1);
    // hist->SetFillStyle(3003);

    double scale = 1/hist->Integral();
    cout << hist->Integral() << endl;
    hist->Scale(scale);
    hist->GetYaxis()->SetRangeUser(0,2 * hist->GetMaximum());

}

void draw_text(){
    TLatex Label_Text;
    Label_Text.SetTextSize(0.03);
    Label_Text.SetTextFont(42);
    Label_Text.DrawLatexNDC(0.53, 0.78, "Pb+Pb #it{#sqrt{s_{NN}}}= 5.36 TeV");
    // Label_Text.DrawLatexNDC(0.53, 0.73, "CEP gg#rightarrow#gamma#gamma (SuperChic 4.2)");
}

void draw_comparison_stack(std::vector<TH1F *> hists, std::vector<std::string> labels) {
    if (hists.size() != labels.size() || hists.empty()) {
        std::cerr << "Error: Mismatch between histogram and label count or empty input." << std::endl;
        return;
    }

    THStack *hs = new THStack("hs", "");
    TLegend *leg = new TLegend(0.55, 0.6, 0.8, 0.7);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->SetTextFont(62);

    for (size_t i = 0; i < hists.size(); ++i) {
        hs->Add(hists[i]);
        leg->AddEntry(hists[i], labels[i].c_str(), "f");
    }

    hs->Draw("HIST");

    hs->SetTitle(hists[0]->GetTitle());
    hs->GetXaxis()->SetTitle(hists[0]->GetXaxis()->GetTitle());
    hs->GetYaxis()->SetTitle(hists[0]->GetYaxis()->GetTitle());
    hs->SetMinimum(0);
    hs->SetMaximum(4 * hists[0]->GetMaximum());

    leg->Draw();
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

void background_with_pions(){

	TFile *file1 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_0_fiducial.root");
	TFile *file2 = TFile::Open("outputs/lbyl/output_evrec_LbL_fiducial.root");
    TFile *file3 = TFile::Open("outputs/pions/output_pions_background_pairpair.root");

    // CEP Background
    TH1F *h_acoplanarity_cep = (TH1F*)file1->Get("/Entries_without_showering/Fiducial_Cut/h_acoplanarity");
    TH1F *h_invmass_cep = (TH1F*)file1->Get("/Entries_without_showering/Fiducial_Cut/h_invmass");
    TH1F *h_rapidity_cep = (TH1F*)file1->Get("/Entries_without_showering/Fiducial_Cut/h_rapidity");
    TH1F *h_total_pt_cep = (TH1F*)file1->Get("/Entries_without_showering/Fiducial_Cut/h_total_pt");
    TH1F *h_cos_theta_cep = (TH1F*)file1->Get("/Entries_without_showering/Fiducial_Cut/h_cos_theta");
    TH1F *h_leading_photon_et_cep = (TH1F*)file1->Get("/Entries_without_showering/Fiducial_Cut/h_leading_photon_et");
    TH1F *h_leading_photon_eta_cep = (TH1F*)file1->Get("/Entries_without_showering/Fiducial_Cut/h_leading_photon_eta");
    TH1F *h_subleading_photon_et_cep = (TH1F*)file1->Get("/Entries_without_showering/Fiducial_Cut/h_subleading_photon_et");
    TH1F *h_subleading_photon_eta_cep = (TH1F*)file1->Get("/Entries_without_showering/Fiducial_Cut/h_subleading_photon_eta");

	correct_hist(h_acoplanarity_cep, kRed+2);
    correct_hist(h_invmass_cep, kRed+2);
    correct_hist(h_rapidity_cep, kRed+2);
    correct_hist(h_cos_theta_cep, kRed+2);
    correct_hist(h_total_pt_cep, kRed+2);
    correct_hist(h_leading_photon_et_cep, kRed+2);
    correct_hist(h_leading_photon_eta_cep, kRed+2);
    correct_hist(h_subleading_photon_et_cep, kRed+2);
    correct_hist(h_subleading_photon_eta_cep, kRed+2);

    // Light by light
    TH1F *h_acoplanarity_lbl = (TH1F*)file2->Get("/Entries_without_showering/Fiducial_Cut/h_acoplanarity");
    TH1F *h_invmass_lbl = (TH1F*)file2->Get("/Entries_without_showering/Fiducial_Cut/h_invmass");
    TH1F *h_rapidity_lbl = (TH1F*)file2->Get("/Entries_without_showering/Fiducial_Cut/h_rapidity");
    TH1F *h_total_pt_lbl = (TH1F*)file2->Get("/Entries_without_showering/Fiducial_Cut/h_total_pt");
    TH1F *h_cos_theta_lbl = (TH1F*)file2->Get("/Entries_without_showering/Fiducial_Cut/h_cos_theta");
    TH1F *h_leading_photon_et_lbl = (TH1F*)file2->Get("/Entries_without_showering/Fiducial_Cut/h_leading_photon_et");
    TH1F *h_leading_photon_eta_lbl = (TH1F*)file2->Get("/Entries_without_showering/Fiducial_Cut/h_leading_photon_eta");
    TH1F *h_subleading_photon_et_lbl = (TH1F*)file2->Get("/Entries_without_showering/Fiducial_Cut/h_subleading_photon_et");
    TH1F *h_subleading_photon_eta_lbl = (TH1F*)file2->Get("/Entries_without_showering/Fiducial_Cut/h_subleading_photon_eta");

    correct_hist(h_acoplanarity_lbl, kAzure-8);
    correct_hist(h_invmass_lbl, kAzure-8);
    correct_hist(h_rapidity_lbl, kAzure-8);
    correct_hist(h_cos_theta_lbl, kAzure-8);
    correct_hist(h_total_pt_lbl, kAzure-8);
    correct_hist(h_leading_photon_et_lbl, kAzure-8);
    correct_hist(h_leading_photon_eta_lbl, kAzure-8);
    correct_hist(h_subleading_photon_et_lbl, kAzure-8);
    correct_hist(h_subleading_photon_eta_lbl, kAzure-8);

    // Pions Background
    TH1F *h_acoplanarity_pions = (TH1F*)file3->Get("/Entries_without_showering/Second Type Background/h_acoplanarity");
    TH1F *h_invmass_pions = (TH1F*)file3->Get("/Entries_without_showering/Second Type Background/h_invmass");
    TH1F *h_rapidity_pions = (TH1F*)file3->Get("/Entries_without_showering/Second Type Background/h_rapidity");
    TH1F *h_total_pt_pions = (TH1F*)file3->Get("/Entries_without_showering/Second Type Background/h_total_pt");
    TH1F *h_cos_theta_pions = (TH1F*)file3->Get("/Entries_without_showering/Second Type Background/h_cos_theta");
    TH1F *h_leading_photon_et_pions = (TH1F*)file3->Get("/Entries_without_showering/Second Type Background/h_leading_photon_et");
    TH1F *h_leading_photon_eta_pions = (TH1F*)file3->Get("/Entries_without_showering/Second Type Background/h_leading_photon_eta");
    TH1F *h_subleading_photon_et_pions = (TH1F*)file3->Get("/Entries_without_showering/Second Type Background/h_subleading_photon_et");
    TH1F *h_subleading_photon_eta_pions = (TH1F*)file3->Get("/Entries_without_showering/Second Type Background/h_subleading_photon_eta");

    correct_hist(h_acoplanarity_pions, kGreen+2);
    correct_hist(h_invmass_pions, kGreen+2);
    correct_hist(h_rapidity_pions, kGreen+2);
    correct_hist(h_cos_theta_pions, kGreen+2);
    correct_hist(h_total_pt_pions, kGreen+2);
    correct_hist(h_leading_photon_et_pions, kGreen+2);
    correct_hist(h_leading_photon_eta_pions, kGreen+2);
    correct_hist(h_subleading_photon_et_pions, kGreen+2);
    correct_hist(h_subleading_photon_eta_pions, kGreen+2);




    std::vector<TH1F*> hists_acoplanarity = {h_acoplanarity_cep, h_acoplanarity_lbl, h_acoplanarity_pions};
    std::vector<TH1F*> hists_invmass = {h_invmass_cep, h_invmass_lbl, h_invmass_pions};
    std::vector<TH1F*> hists_rapidity = {h_rapidity_cep, h_rapidity_lbl, h_rapidity_pions};
    std::vector<TH1F*> hists_cos_theta = {h_cos_theta_cep, h_cos_theta_lbl, h_cos_theta_pions};
    std::vector<TH1F*> hists_total_pt = {h_total_pt_cep, h_total_pt_lbl, h_total_pt_pions};
    std::vector<TH1F*> hists_leading_photon_et = {h_leading_photon_et_cep, h_leading_photon_et_lbl, h_leading_photon_et_pions};
    std::vector<TH1F*> hists_leading_photon_eta = {h_leading_photon_eta_cep, h_leading_photon_eta_lbl, h_leading_photon_eta_pions};
    std::vector<TH1F*> hists_subleading_photon_et = {h_subleading_photon_et_cep, h_subleading_photon_et_lbl, h_subleading_photon_et_pions};
    std::vector<TH1F*> hists_subleading_photon_eta = {h_subleading_photon_eta_cep, h_subleading_photon_eta_lbl, h_subleading_photon_eta_pions};


    std::vector<std::string> labels = {"CEP", "LbyL", "#pi^{0}#pi^{0}#rightarrow(#gamma#gamma)(#gamma#gamma)"};

    TCanvas *c = new TCanvas("c", "Ratio Plot", 800, 800);
    c->SetTicks(1,1);
    c->SetLeftMargin(0.15);
    string name_of_file = "histograms_control_region_backg_sig.pdf"; 

    c->SaveAs((name_of_file + "[").c_str());
	
    // cross section 0.000090 mb

    draw_comparison_stack(hists_acoplanarity, labels);
	draw_text();
	c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison_stack(hists_invmass, labels);
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison_stack(hists_leading_photon_et, labels);
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison_stack(hists_leading_photon_eta, labels);
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison_stack(hists_rapidity, labels);
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison_stack(hists_total_pt, labels);
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();
    
    draw_comparison_stack(hists_cos_theta, labels);
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison_stack(hists_subleading_photon_et, labels);
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison_stack(hists_subleading_photon_eta, labels);
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    c->SaveAs((name_of_file + "]").c_str());

    delete c;

}


std::string extract_unit(const TH1* hist) {
    std::string xtitle = hist->GetXaxis()->GetTitle();

    auto l = xtitle.find('[');
    auto r = xtitle.find(']');

    if (l != std::string::npos && r != std::string::npos && r > l)
        return xtitle.substr(l + 1, r - l - 1);

    return ""; // brak jednostki
}

void correct_hist(TH1F *hist, Color_t color) {
	hist->SetStats(0);
    hist->SetLineColor(color);
    hist->SetLineWidth(3);
    hist->SetMarkerStyle(20);
    hist->SetMarkerColor(color);
    hist->SetFillColorAlpha(color, 0.2);
    // hist->SetFillStyle(3003);

    double scale = 1/hist->Integral();
    cout << hist->Integral() << endl;
    hist->Scale(scale);
    hist->GetYaxis()->SetRangeUser(0, 1.6 * hist->GetMaximum());
    hist->GetXaxis()->SetTitleSize(0.04);
    hist->GetYaxis()->SetTitleOffset(1.6);
    hist->GetYaxis()->SetTitleSize(0.04);
    hist->GetYaxis()->SetLabelSize(0.04);
    hist->GetXaxis()->SetLabelSize(0.04);

    hist->GetXaxis()->SetTitleOffset(1.1);
    hist->SetTitle("");

    float bin_width = hist->GetXaxis()->GetBinWidth(1);
    std::string unit = extract_unit(hist);

    if (!unit.empty())
        hist->GetYaxis()->SetTitle(Form("Events / %.3g %s", bin_width, unit.c_str()));
    else
        hist->GetYaxis()->SetTitle(Form("Events / %.3g", bin_width));

}

void draw_text(){
    TLatex Label_Text;
    Label_Text.SetTextSize(0.04);
    Label_Text.SetTextFont(42);
    Label_Text.DrawLatexNDC(0.45, 0.8, "Pb+Pb #it{#sqrt{s_{NN}}}= 5.36 TeV");
    Label_Text.DrawLatexNDC(0.45, 0.74, "#gamma#gamma#rightarrow#gamma#gamma (SuperChic 5.3)");
    Label_Text.DrawLatexNDC(0.45, 0.69, "gg#rightarrow#gamma#gamma (SuperChic 4.2)");
    // Label_Text.DrawLatexNDC(0.53, 0.73, "CEP gg#rightarrow#gamma#gamma (SuperChic 4.2)");
}

// void draw_comparison(TH1F *hist1, TH1F *hist2, std::string labelhist1, std::string labelhist2) {
 
//     THStack *hs = new THStack("hs", "");

//     hs->Add(hist1);
//     hs->Add(hist2);
//     hs->Draw("HIST");

//     hs->SetTitle(hist1->GetTitle());
//     hs->GetXaxis()->SetTitle(hist1->GetXaxis()->GetTitle());
//     hs->GetYaxis()->SetTitle(hist1->GetYaxis()->GetTitle());
//     hs->SetMinimum(0);
//     hs->SetMaximum(4 * hist1->GetMaximum());


//     TLegend *leg = new TLegend(0.55, 0.6, 0.8, 0.70);
    
//     leg->AddEntry(hist2, labelhist2.c_str(), "f");
//     leg->AddEntry(hist1, labelhist1.c_str(), "f");
//     leg->SetBorderSize(0);
//     leg->SetTextSize(0.03);
//     leg->SetTextFont(62);
//     leg->Draw();

// }
void draw_comparison(TH1F *hist1, TH1F *hist2, std::string labelhist1, std::string labelhist2) {


    // hist1->GetYaxis()->SetTitleOffset(0.9);
    
    double max1 = hist1->GetMaximum();
    double max2 = hist2->GetMaximum();

    if (max1 > max2) {
        hist1->Draw("HIST");
        hist2->Draw("HIST same");
    } else {
        hist2->Draw("HIST");
        hist1->Draw("HIST same");
}

    TLegend *leg = new TLegend(0.23, 0.73, 0.5, 0.83);
    leg->AddEntry(hist1, labelhist1.c_str());
    leg->AddEntry(hist2, labelhist2.c_str());
    leg->SetBorderSize(0);
    leg->SetTextSize(0.035);
    leg->SetTextFont(62);
    leg->Draw();

}

void CEP_vs_LbyL_control_hists(){

	TFile *file1 = TFile::Open("outputs/cep/output_evrec_cep-incoh_MMHT2015qed_nnlo_0_50k_control_reg.root");
	TFile *file2 = TFile::Open("outputs/lbyl/output_yytoyy_536tev_control_reg.root");


    TH1F *h_acoplanarity_cep = (TH1F*)file1->Get("/Entries_without_showering/Hists/h_acoplanarity");
    TH1F *h_invmass_cep = (TH1F*)file1->Get("/Entries_without_showering/Hists/h_invmass");
    TH1F *h_rapidity_cep = (TH1F*)file1->Get("/Entries_without_showering/Hists/h_rapidity");
    TH1F *h_total_pt_cep = (TH1F*)file1->Get("/Entries_without_showering/Hists/h_total_pt");
    TH1F *h_cos_theta_cep = (TH1F*)file1->Get("/Entries_without_showering/Hists/h_cos_theta");
    TH1F *h_leading_photon_et_cep = (TH1F*)file1->Get("/Entries_without_showering/Hists/h_leading_photon_et");
    TH1F *h_leading_photon_eta_cep = (TH1F*)file1->Get("/Entries_without_showering/Hists/h_leading_photon_eta");
    TH1F *h_subleading_photon_et_cep = (TH1F*)file1->Get("/Entries_without_showering/Hists/h_subleading_photon_et");
    TH1F *h_subleading_photon_eta_cep = (TH1F*)file1->Get("/Entries_without_showering/Hists/h_subleading_photon_eta");
    TH1F *h_scalar_asymmetry_cep = (TH1F*)file1->Get("/Entries_without_showering/Hists/h_sc_asymmetry");


	correct_hist(h_acoplanarity_cep, kRed+2);
    correct_hist(h_invmass_cep, kRed+2);
    correct_hist(h_rapidity_cep, kRed+2);
    correct_hist(h_cos_theta_cep, kRed+2);
    correct_hist(h_total_pt_cep, kRed+2);
    correct_hist(h_leading_photon_et_cep, kRed+2);
    correct_hist(h_leading_photon_eta_cep, kRed+2);
    correct_hist(h_subleading_photon_et_cep, kRed+2);
    correct_hist(h_subleading_photon_eta_cep, kRed+2);
    correct_hist(h_scalar_asymmetry_cep, kRed+2);


    TH1F *h_acoplanarity_lbl = (TH1F*)file2->Get("/Entries_without_showering/Hists/h_acoplanarity");
    TH1F *h_invmass_lbl = (TH1F*)file2->Get("/Entries_without_showering/Hists/h_invmass");
    TH1F *h_rapidity_lbl = (TH1F*)file2->Get("/Entries_without_showering/Hists/h_rapidity");
    TH1F *h_total_pt_lbl = (TH1F*)file2->Get("/Entries_without_showering/Hists/h_total_pt");
    TH1F *h_cos_theta_lbl = (TH1F*)file2->Get("/Entries_without_showering/Hists/h_cos_theta");
    TH1F *h_leading_photon_et_lbl = (TH1F*)file2->Get("/Entries_without_showering/Hists/h_leading_photon_et");
    TH1F *h_leading_photon_eta_lbl = (TH1F*)file2->Get("/Entries_without_showering/Hists/h_leading_photon_eta");
    TH1F *h_subleading_photon_et_lbl = (TH1F*)file2->Get("/Entries_without_showering/Hists/h_subleading_photon_et");
    TH1F *h_subleading_photon_eta_lbl = (TH1F*)file2->Get("/Entries_without_showering/Hists/h_subleading_photon_eta");
    TH1F *h_scalar_asymmetry_lbl = (TH1F*)file2->Get("/Entries_without_showering/Hists/h_sc_asymmetry");

    correct_hist(h_acoplanarity_lbl, kAzure-8);
    correct_hist(h_invmass_lbl, kAzure-8);
    correct_hist(h_rapidity_lbl, kAzure-8);
    correct_hist(h_cos_theta_lbl, kAzure-8);
    correct_hist(h_total_pt_lbl, kAzure-8);
    correct_hist(h_leading_photon_et_lbl, kAzure-8);
    correct_hist(h_leading_photon_eta_lbl, kAzure-8);
    correct_hist(h_subleading_photon_et_lbl, kAzure-8);
    correct_hist(h_subleading_photon_eta_lbl, kAzure-8);
    correct_hist(h_scalar_asymmetry_lbl, kAzure-8);

    h_scalar_asymmetry_lbl->GetXaxis()->SetNdivisions(6,5,0);
    h_scalar_asymmetry_cep->GetXaxis()->SetNdivisions(8,5,0);


    TCanvas *c = new TCanvas("c", "Ratio Plot", 800, 800);
    c->SetTicks(1,1);
    c->SetLeftMargin(0.15);
    string name_of_file = "histograms_control_region_cep_and_sig_superchic.pdf"; 

    c->SaveAs((name_of_file + "[").c_str());
	
    draw_comparison(h_acoplanarity_cep, h_acoplanarity_lbl, "CEP", "LbyL");
	draw_text();
	c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison(h_invmass_cep, h_invmass_lbl, "CEP", "LbyL");
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison(h_leading_photon_et_cep, h_leading_photon_et_lbl, "CEP", "LbyL");
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison(h_leading_photon_eta_cep, h_leading_photon_eta_lbl, "CEP", "LbyL");
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison(h_rapidity_cep, h_rapidity_lbl, "CEP", "LbyL");
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison(h_total_pt_cep, h_total_pt_lbl, "CEP", "LbyL");
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();
    
    draw_comparison(h_cos_theta_cep, h_cos_theta_lbl, "CEP", "LbyL");
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison(h_subleading_photon_et_cep, h_subleading_photon_et_lbl, "CEP", "LbyL");
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison(h_subleading_photon_eta_cep, h_subleading_photon_eta_lbl, "CEP", "LbyL");
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    draw_comparison(h_scalar_asymmetry_cep, h_scalar_asymmetry_lbl, "CEP", "LbyL");
	draw_text();
    c->SaveAs(name_of_file.c_str());
	c->Clear();

    c->SaveAs((name_of_file + "]").c_str());

    delete c;

}



void correct_hist(TH1F *hist, Color_t color) {
	hist->SetStats(0);
    hist->SetLineColor(kBlack);
    hist->SetLineWidth(2);
    hist->SetMarkerStyle(20);
    hist->SetMarkerColor(color);
    hist->SetFillColorAlpha(color, 1);
    // hist->SetFillStyle(3003);

    double scale = 1/hist->Integral();
    cout << hist->Integral() << endl;
    hist->Scale(scale);
    hist->GetYaxis()->SetRangeUser(0,1.2 * hist->GetMaximum());
    

}

void draw_text(){
    TLatex Label_Text;
    Label_Text.SetTextSize(0.04);
    Label_Text.SetTextFont(42);
    Label_Text.DrawLatexNDC(0.45, 0.75, "Pb+Pb #it{#sqrt{#it{s_{NN}}}}= 5.36 TeV");
    Label_Text.DrawLatexNDC(0.45, 0.7, "#gamma#gamma#rightarrow#pi^{0}#pi^{0} #font[42]{(UPCgen)}");
    // leg->AddEntry(h1, "#font[42]{UPCgen}", "l");
    // Label_Text.DrawLatexNDC(0.53, 0.73, "");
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

void draw(TH1F *hist, std::string labelhist) {

        
    hist->Draw("HIST");

    // TLegend *leg = new TLegend(0.53, 0.5, 0.8, 0.65);
    // leg->AddEntry(hist, labelhist.c_str(), "f");
    // leg->SetBorderSize(0);
    // leg->SetTextSize(0.03);
    // leg->SetTextFont(62);
    // leg->Draw();

}

void pions_controls() {
    TFile *file3 = TFile::Open("outputs/pions/output_pions_background_pairpair.root");

    // Pions Background
    TH1F *h_total_pt_pions = (TH1F*)file3->Get("/Entries_without_showering/Pions/h_system_total_pt1");
    TH1F *h_delta_R_pions = (TH1F*)file3->Get("/Entries_without_showering/Photons pairs from Pion/h_delta_R1");
    TH1F *h_acoplanarity_pions = (TH1F*)file3->Get("/Entries_without_showering/Photons pairs from Pion/h_acoplanarity1");
    

    correct_hist(h_delta_R_pions, kGreen+2);
    correct_hist(h_acoplanarity_pions, kGreen+2);
    correct_hist(h_total_pt_pions, kGreen+2);
    h_delta_R_pions->GetYaxis()->SetTitle("Events / 0.05");
    h_delta_R_pions->SetTitle("");

    TCanvas *c = new TCanvas("c", "Ratio Plot", 600, 600);
    c->SetTicks(1,1);
    c->SetRightMargin(0.05); // Zmniejszenie prawego marginesu
    c->SetTopMargin(0.05); // Zmniejszenie górnego marginesu

    TString name_of_file = "deltaR_pions.pdf";
    c->SaveAs(name_of_file + "["); // Otwiera plik PDF

    h_delta_R_pions->Draw("HIST");
    draw_text();
    c->SaveAs(name_of_file);

    c->SaveAs(name_of_file + "]"); // Zamknięcie pliku PDF
    
    delete c;
}


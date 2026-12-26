
void draw_text(){
    TLatex Label_Text;
    Label_Text.SetTextSize(0.03);
    Label_Text.SetTextFont(42);
    Label_Text.DrawLatexNDC(0.55, 0.8, "Pb+Pb #it{#sqrt{s_{NN}}}= 5.36 TeV");
    Label_Text.DrawLatexNDC(0.55, 0.75, "CEP gg#rightarrow#gamma#gamma (SuperChic 4.2)");
    Label_Text.DrawLatexNDC(0.55, 0.7, "#bf{Ratio uncertainties}");
}

void enhance_graph(TGraphAsymmErrors *graph){

    TLine *line = new TLine(0, 1, 0.101, 1);
    line->SetLineColor(kBlack);
    line->SetLineWidth(2);
    
    graph->GetXaxis()->SetRangeUser(0,0.1);
    graph->GetYaxis()->SetRangeUser(0, 2.0);
    graph->SetLineColor(kBlue);
    graph->SetLineWidth(3);
    graph->Draw();
    line->Draw();

}
void read_points(TGraphAsymmErrors *graph){

    int N = graph->GetN();  // Liczba punktów w grafie
    for (int i = 0; i < N; i++) {
        double x, y;
        graph->GetPoint(i, x, y);  // Pobranie współrzędnych punktu

        double errXlow  = graph->GetErrorXlow(i);   // Błąd dolny w X
        double errXhigh = graph->GetErrorXhigh(i);  // Błąd górny w X
        double errYlow  = graph->GetErrorYlow(i);   // Błąd dolny w Y
        double errYhigh = graph->GetErrorYhigh(i);  // Błąd górny w Y

        std::cout << "Punkt binu " << i << ": x = " << x << " ± (" << errXlow << ", " << errXhigh
                << "), y = " << y << " ± (" << errYlow << ", " << errYhigh << ")" << std::endl;
    }
}
void read_PDFmembers(){

	TFile *file1 = TFile::Open("outputs/cep/output_PDFs_Errors_Estimation_P.root");

    TH1F *h_aco_MMHT2015qed_nnlo_0 = (TH1F*)file1->Get("Nominal_to_members/MMHT2015qed_nnlo_0_Acoplanarity");
    TGraphAsymmErrors *graph_members = (TGraphAsymmErrors*)file1->Get("Nominal_to_members/Ratio_MMHT2015qed_nnlo_0_HessianErrors");
    TGraphAsymmErrors *graph_PDFs = (TGraphAsymmErrors*)file1->Get("Nominal_to_different_PDFs/Ratio_MMHT2015qed_nnlo_0_PDFsVariants");
	
    cout << "Nominal to its members: " << endl;
    read_points(graph_members);

    cout << "Nominal to other PDFs: " << endl;
    read_points(graph_PDFs);

    TString file_name1 = Form("Members Ratio Uncertainties.png");
    TString file_name2 = Form("Variants Ratio Uncertainties.png");
    TCanvas *c = new TCanvas("c", "Ratio", 800, 600);

    enhance_graph(graph_members);
    draw_text();

    c->SaveAs(file_name1);
    c->Clear();

    enhance_graph(graph_PDFs);
    draw_text();
    c->SaveAs(file_name2);
    c->Clear();
    delete c;

}


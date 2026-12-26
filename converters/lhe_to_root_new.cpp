#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <TFile.h>
#include <TTree.h>
#include <iomanip>

// Funkcja do podziału stringa na tokeny
std::vector<std::string> split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    while (std::getline(ss, token, delimiter)) {
        if (!token.empty()) { // Pomijanie pustych tokenów
            tokens.push_back(token);
        }
    }
    return tokens;
}

bool is_number(const std::string& s) {
    try {
        std::stod(s); // Sprawdza, czy ciąg może być zamieniony na liczbę
        return true;
    } catch (...) {
        return false;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " input.lhe output.root" << std::endl;
        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputFile = argv[2];

    // Otwieranie pliku wejściowego LHE
    std::ifstream lheFile(inputFile);
    if (!lheFile.is_open()) {
        std::cerr << "Error: Could not open file " << inputFile << std::endl;
        return 1;
    }

    // Tworzenie pliku ROOT i drzewa
    TFile* rootFile = new TFile(outputFile.c_str(), "RECREATE");
    TTree* tree = new TTree("Tree", "LHE Event Data");

    // Zmienne do przechowywania danych
    std::vector<double_t> px, py, pz, E, m;
    std::vector<int> pdg, status, mother1, mother2, daughter1, daughter2;
    std::vector<bool> isfinal;
    int no_event = 0, eventsize = 0;

    // Powiązanie gałęzi z danymi
    tree->Branch("px", &px);
    tree->Branch("py", &py);
    tree->Branch("pz", &pz);
    tree->Branch("E", &E);
    tree->Branch("m", &m);
    tree->Branch("pdg", &pdg);
    tree->Branch("no_event", &no_event);
    tree->Branch("eventsize", &eventsize);
    tree->Branch("status", &status);
    tree->Branch("mother1", &mother1);
    tree->Branch("daughter1", &daughter1);
    tree->Branch("mother2", &mother2);
    tree->Branch("daughter2", &daughter2);
    tree->Branch("isfinal", &isfinal);

    std::string line;
    bool insideEvent = false;

    while (std::getline(lheFile, line)) {
        if (line.find("<event>") != std::string::npos) {
            // Początek nowego eventu
            insideEvent = true;
            no_event++;
            px.clear();
            py.clear();
            pz.clear();
            E.clear();
            m.clear();
            pdg.clear();
            status.clear();
            mother1.clear();
            mother2.clear();
            daughter1.clear();
            daughter2.clear();
            isfinal.clear();
            continue;
        }

        if (line.find("</event>") != std::string::npos) {
            // Koniec eventu
            insideEvent = false;
            eventsize = px.size();
            tree->Fill();
            continue;
        }

        if (insideEvent) {
            // Parsowanie danych z eventu
            auto tokens = split(line, ' ');
            if (tokens.size() >= 13) {
                try {
                    pdg.push_back(std::stoi(tokens[0]));
                    status.push_back(std::stoi(tokens[1]));
                    mother1.push_back(std::stoi(tokens[2]));
                    mother2.push_back(std::stoi(tokens[3]));
                    daughter1.push_back(std::stoi(tokens[4]));
                    daughter2.push_back(std::stoi(tokens[5]));
                    px.push_back(std::stod(tokens[6]));
                    py.push_back(std::stod(tokens[7]));
                    pz.push_back(std::stod(tokens[8]));
                    E.push_back(std::stod(tokens[9]));
                    m.push_back(std::stod(tokens[10]));
                    isfinal.push_back(std::stoi(tokens[1]) == 1); // Status 1 oznacza cząstkę finalną

                } catch (const std::exception& e) {
                    std::cerr << "Error parsing line: " << line << "\n"
                              << "Reason: " << e.what() << std::endl;
                }
            }
        }
    }

    // Zapisanie pliku ROOT
    rootFile->Write();
    rootFile->Close();
    lheFile.close();

    std::cout << "Conversion complete. Output saved to " << outputFile << std::endl;
    return 0;
}


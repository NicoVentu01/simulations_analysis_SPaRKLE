#include <cmath>

void PID_plot() {
    TCanvas *canvas = new TCanvas("canvas", "PID vs Ed_total", 1000, 1000);
    canvas->SetLogx();
    //canvas->SetLogy();
    canvas->SetLogz();

    // Variables initialization:
    double Ed_Calo0, Thin_x0_y0_ID0, Thin_x0_y1_ID1, Thin_max, Ed_DrilledVeto, Ed_BottomVeto, PID, Ed_total;

    // Specify custom bin edges for logarithmic scale
    const int numBinsX = 250; // Number of bins in x-direction
    const int numBinsY = 250; // Number of bins in y-direction
    double logMinX = log10(3 * 1e-2); // Log10 of minimum x-value
    double logMaxX = log10(2 * 1e2);  // Log10 of maximum x-value
    double MinY = -3;                 // Minimum y-value
    double MaxY = 2.6;                // Maximum y-value

    // Create custom bin edges for x-axis
    double binEdgesX[numBinsX + 1];
    for (int i = 0; i <= numBinsX; ++i) {
        binEdgesX[i] = pow(10, logMinX + (logMaxX - logMinX) * i / numBinsX);
    }

    // Create custom bin edges for y-axis
    double binEdgesY[numBinsY + 1];
    for (int i = 0; i <= numBinsY; ++i) {
        binEdgesY[i] = MinY + (MaxY - MinY) * i / numBinsY;
    }

    TH2F *histogram = new TH2F("histogram", "; E_{tot} [MeV]; PID_{parameter}",
                               numBinsX, binEdgesX, numBinsY, binEdgesY);
    histogram->SetStats(0);

    // Electrons TTree upload
    std::string path = "/home/nico/Desktop/SPARKLE-SpaceRider/PID_plots/oldSimulations/";
    TFile *input1 = new TFile((path + "ELECTRON_2cm_0_um.root").c_str());
    TTree *inputTree1 = (TTree *)input1->Get("Edep");

    // New electrons TTree
    TFile *output1 = TFile::Open((path + "output_ELECTRON.root").c_str(), "RECREATE");
    TTree *outputTree1 = inputTree1->CloneTree(0);

    // Link the tree branches to the corresponding variables for reading data
    inputTree1->SetBranchAddress("Ed_Calo0", &Ed_Calo0);
    inputTree1->SetBranchAddress("Thin_x0_y0_ID0", &Thin_x0_y0_ID0);
    inputTree1->SetBranchAddress("Thin_x0_y1_ID1", &Thin_x0_y1_ID1);
    inputTree1->SetBranchAddress("Ed_DrilledVeto", &Ed_DrilledVeto);
    inputTree1->SetBranchAddress("Ed_BottomVeto", &Ed_BottomVeto);

    // Save selected events in a text file
    std::ofstream outFileElectrons((path + "ELECTRONS_selected.txt").c_str());
    outFileElectrons << "Ed_total\tPID\n"; // Header

    int nentries = inputTree1->GetEntries();

    for (int i = 0; i < nentries; i++) {
        inputTree1->GetEntry(i);

        if ((Ed_Calo0 > 0) && ((Thin_x0_y0_ID0 > 0) || (Thin_x0_y1_ID1 > 0)) &&
            (Ed_DrilledVeto == 0) && (Ed_BottomVeto == 0)) {

            Thin_max = (Thin_x0_y0_ID0 > Thin_x0_y1_ID1) ? Thin_x0_y0_ID0 : Thin_x0_y1_ID1;
            Ed_total = Ed_Calo0 + Thin_max;
            PID = log10(Thin_max * Ed_total);

            histogram->Fill(Ed_total, PID);
            outputTree1->Fill();

            outFileElectrons << Ed_total << "\t" << PID << "\n";
        }
    }

    // Protons TTree upload
    TFile *input2 = new TFile((path + "PROTON_2cm_0_um.root").c_str());
    TTree *inputTree2 = (TTree *)input2->Get("Edep");

    // New protons TTree
    TFile *output2 = TFile::Open((path + "output_PROTON.root").c_str(), "RECREATE");
    TTree *outputTree2 = inputTree2->CloneTree(0);

	// Link the tree branches to the corresponding variables for reading data
    inputTree2->SetBranchAddress("Ed_Calo0", &Ed_Calo0);
    inputTree2->SetBranchAddress("Thin_x0_y0_ID0", &Thin_x0_y0_ID0);
    inputTree2->SetBranchAddress("Thin_x0_y1_ID1", &Thin_x0_y1_ID1);
    inputTree2->SetBranchAddress("Ed_DrilledVeto", &Ed_DrilledVeto);
    inputTree2->SetBranchAddress("Ed_BottomVeto", &Ed_BottomVeto);

    std::ofstream outFileProtons((path + "PROTONS_selected.txt").c_str());
    outFileProtons << "Ed_total\tPID\n"; // Header

    nentries = inputTree2->GetEntries();

    for (int i = 0; i < nentries; i++) {
        inputTree2->GetEntry(i);

        if ((Ed_Calo0 > 0) && ((Thin_x0_y0_ID0 > 0) || (Thin_x0_y1_ID1 > 0)) &&
            (Ed_DrilledVeto == 0) && (Ed_BottomVeto == 0)) {

            Thin_max = (Thin_x0_y0_ID0 > Thin_x0_y1_ID1) ? Thin_x0_y0_ID0 : Thin_x0_y1_ID1;
            Ed_total = Ed_Calo0 + Thin_max;
            PID = log10(Thin_max * Ed_total);

            histogram->Fill(Ed_total, PID);
            outputTree2->Fill();

            outFileProtons << Ed_total << "\t" << PID << "\n";
        }
    }


    // Alphas TTree upload
    TFile *input3 = new TFile((path + "ALPHA_2cm_0_um.root").c_str());
    TTree *inputTree3 = (TTree *)input3->Get("Edep");

    // New alphas TTree
    TFile *output3 = TFile::Open((path + "output_ALPHA.root").c_str(), "RECREATE");
    TTree *outputTree3 = inputTree3->CloneTree(0);

	// Link the tree branches to the corresponding variables for reading data
    inputTree3->SetBranchAddress("Ed_Calo0", &Ed_Calo0);
    inputTree3->SetBranchAddress("Thin_x0_y0_ID0", &Thin_x0_y0_ID0);
    inputTree3->SetBranchAddress("Thin_x0_y1_ID1", &Thin_x0_y1_ID1);
    inputTree3->SetBranchAddress("Ed_DrilledVeto", &Ed_DrilledVeto);
    inputTree3->SetBranchAddress("Ed_BottomVeto", &Ed_BottomVeto);

    std::ofstream outFileAlphas((path + "ALPHAS_selected.txt").c_str());
    outFileAlphas << "Ed_total\tPID\n"; // Header

    nentries = inputTree3->GetEntries();

    for (int i = 0; i < nentries; i++) {
        inputTree3->GetEntry(i);

        if ((Ed_Calo0 > 0) && ((Thin_x0_y0_ID0 > 0) || (Thin_x0_y1_ID1 > 0)) &&
            (Ed_DrilledVeto == 0) && (Ed_BottomVeto == 0)) {

            Thin_max = (Thin_x0_y0_ID0 > Thin_x0_y1_ID1) ? Thin_x0_y0_ID0 : Thin_x0_y1_ID1;
            Ed_total = Ed_Calo0 + Thin_max;
            PID = Thin_max * Ed_total;

            histogram->Fill(Ed_total, PID);
            outputTree3->Fill();

            outFileAlphas << Ed_total << "\t" << PID << "\n";
        }
    }


	// Create an histogram:
    histogram->Draw("colz");
    histogram->GetXaxis()->SetTitle("E_{tot} [MeV]");
    histogram->GetXaxis()->SetTitleOffset(1.3);
    histogram->GetYaxis()->SetTitle("PID_{parameter}");
    canvas->Draw();

    TLatex text;
    text.SetNDC();
    text.SetTextFont(42);
    text.SetTextSize(0.05);
    text.DrawLatex(0.25, 0.45, "e^{-}");
    text.DrawLatex(0.35, 0.65, "p^{+}");
    //text.DrawLatex(0.35, 0.80, "#alpha");

    std::cout << "Elettroni che superano la selezione: " << outputTree1->GetEntries() << std::endl;
    std::cout << "Protoni che superano la selezione: " << outputTree2->GetEntries() << std::endl;
    //std::cout << "Particelle alfa che superano la selezione: " << outputTree3->GetEntries() << std::endl;

    // Save and close files
    output1->Write();
    output1->Close();
    input1->Close();

    // Save histogram
    std::string new_path = "/home/nico/Desktop/SPARKLE-SpaceRider/PID_plots/";
    canvas->SaveAs((new_path + "PID_histogram.png").c_str());
}
// PLOT OF ENERGY IN THE SILICON DETECTORS VS IN THE GAGG

#include <cmath>

void Silicon_vs_GaGG(){
	TCanvas *canvas = new TCanvas("canvas", "Ed_silicon vs Ed_total", 1000, 1000);
	canvas->SetLogx();
	canvas->SetLogy();
	canvas->SetLogz();
	
	// Definisco le variabili per leggere i valori delle foglie:
    double Ed_Calo0, Thin_x0_y0_ID0, Thin_x0_y1_ID1, Thin_max, Ed_DrilledVeto, Ed_BottomVeto, PID, Ed_total;
    	
    // Specify custom bin edges for logarithmic scale
    const int numBinsX = 250; // Number of bins in x-direction
    const int numBinsY = 250; // Number of bins in y-direction
    double logMinX = log10(3*1e-2); // Log10 of minimum x-value
    double logMaxX = log10(2*1e2); // Log10 of maximum x-value
    double logMinY = -2; // Log10 of minimum y-value
    double logMaxY = 1.3; // Log10 of maximum y-value

    // Create custom bin edges for x-axis
    double binEdgesX[numBinsX + 1];
    for (int i = 0; i <= numBinsX; ++i) {
        binEdgesX[i] = pow(10, logMinX + (logMaxX - logMinX) * i / numBinsX);
    }

    // Create custom bin edges for y-axis
    double binEdgesY[numBinsY + 1];
    for (int i = 0; i <= numBinsY; ++i) {
        binEdgesY[i] = pow(10, logMinY + (logMaxY - logMinY) * i / numBinsY);
    }

    TH2F *histogram = new TH2F("histogram", "; E_{tot} [MeV]; Energy Silicon Detectors [MeV]", numBinsX, binEdgesX, numBinsY, binEdgesY);
	
	histogram->SetStats(0);
	
	//carico il TTree degli elettroni
	std::string path ="/home/nico/Desktop/SPARKLE-SpaceRider/PID_plots/Simulations/";
    TFile *input1 = new TFile((path + "ELECTRON_2cm_0_um.root").c_str());
    TTree *inputTree1 = (TTree*)input1->Get("Edep");

	//Ne creo uno nuovo:
	TFile *output1 = TFile::Open((path + "output_ELECTRON.root").c_str(), "RECREATE");
	TTree *outputTree1 = inputTree1->CloneTree(0);

    	// Collega le variabili alle foglie del TTree
    	inputTree1->SetBranchAddress("Ed_Calo0", &Ed_Calo0);
    	inputTree1->SetBranchAddress("Thin_x0_y0_ID0", &Thin_x0_y0_ID0);
    	inputTree1->SetBranchAddress("Thin_x0_y1_ID1", &Thin_x0_y1_ID1);
    	inputTree1->SetBranchAddress("Ed_DrilledVeto", &Ed_DrilledVeto);
    	inputTree1->SetBranchAddress("Ed_BottomVeto", &Ed_BottomVeto);
	
		// Salvo gli eventi selzionati in un file di testo:
		std::ofstream outFileElectrons((path + "ELECTRONS_selected.txt").c_str());
		outFileElectrons << "Ed_total\tEd_Silicon\n"; // intestazione

    	// Copia solo gli eventi che soddisfano la condizione
    	int nentries = inputTree1->GetEntries();
    	
    	for (int i = 0; i < nentries; i++) {
        
        	inputTree1->GetEntry(i);
       	
       		if ((Ed_Calo0 > 0) && ((Thin_x0_y0_ID0 > 0)||(Thin_x0_y1_ID1 > 0)) && (Ed_DrilledVeto==0) && (Ed_BottomVeto==0)) {
       	
       			Thin_max = (Thin_x0_y0_ID0 > Thin_x0_y1_ID1) ? Thin_x0_y0_ID0 : Thin_x0_y1_ID1;
       			
       			histogram->Fill(Ed_Calo0, Thin_max);
            	outputTree1->Fill();

				// Scrivi su file
				outFileElectrons << Ed_total << "\t" << Thin_max << "\n";
        	}
    	}
    	
	//carico il TTree dei protoni
    	TFile *input2 = new TFile((path + "PROTON_2cm_0_um.root").c_str());
    	TTree *inputTree2 = (TTree*)input2->Get("Edep");
    	
    	//Ne creo uno nuovo:
	TFile *output2 = TFile::Open((path + "output_PROTON.root").c_str(), "RECREATE");
	TTree *outputTree2 = inputTree2->CloneTree(0);
	
	// Collega le variabili alle foglie del TTree
    	inputTree2->SetBranchAddress("Ed_Calo0", &Ed_Calo0);
    	inputTree2->SetBranchAddress("Thin_x0_y0_ID0", &Thin_x0_y0_ID0);
    	inputTree2->SetBranchAddress("Thin_x0_y1_ID1", &Thin_x0_y1_ID1);
    	inputTree2->SetBranchAddress("Ed_DrilledVeto", &Ed_DrilledVeto);
    	inputTree2->SetBranchAddress("Ed_BottomVeto", &Ed_BottomVeto);
    	
		// Salvo gli eventi selzionati in un file di testo:
		std::ofstream outFileProtons((path + "PROTONS_selected.txt").c_str());
		outFileProtons << "Ed_total\tPID\n"; // intestazione
		

    	// Copia solo gli eventi che soddisfano la condizione
    	nentries = inputTree2->GetEntries();
    	
    	for (int i = 0; i < nentries; i++) {
        
        	inputTree2->GetEntry(i);
       	
       		if ((Ed_Calo0 > 0) && ((Thin_x0_y0_ID0 > 0)||(Thin_x0_y1_ID1 > 0)) && (Ed_DrilledVeto==0) && (Ed_BottomVeto==0)) {
       	
       			Thin_max = (Thin_x0_y0_ID0 > Thin_x0_y1_ID1) ? Thin_x0_y0_ID0 : Thin_x0_y1_ID1;
       			
       			histogram->Fill(Ed_Calo0, Thin_max);
        		outputTree2->Fill();

				// Scrivi su file
				outFileProtons << Ed_total << "\t" << Thin_max << "\n";	
        	}
    	}

    	histogram->Draw("colz"); // Disegna l'istogramma a colori
    	histogram->GetXaxis()->SetTitle("Energy Calorimeters (GAGG) [MeV]");
    	histogram->GetXaxis()->SetTitleOffset(1.3);
    	histogram->GetYaxis()->SetTitle("Energy Silicon Detectors [MeV]");
    	canvas->Draw(); // Mostra il canvas
    	
    	TLatex text;
    	text.SetNDC();
    	text.SetTextFont(42);
    	text.SetTextSize(0.05);
    	text.DrawLatex(0.50, 0.18, "e^{-}");
    	text.DrawLatex(0.75, 0.43, "p^{+}");
    	//text.DrawLatex(0.35, 0.80, "#alpha");
    	
    	std::cout << "Elettroni che superano la selezione: " << outputTree1->GetEntries() << std::endl;
    	std::cout << "Protoni che superano la selezione: " << outputTree2->GetEntries() << std::endl;
    	//std::cout << "particelle alfa che superano la selezione: " << outputTree3->GetEntries() << std::endl;
    	
    	// Salva e chiudi i file
    	output1->Write();
    	output1->Close();
    	input1->Close();
		
		// Salvo l'isotgramma:
        std::string new_path ="/home/nico/Desktop/SPARKLE-SpaceRider/PID_plots/";
		canvas->SaveAs((new_path + "Silicon_vs_GaGG_histogram.png").c_str()); // Salva come PNG
}

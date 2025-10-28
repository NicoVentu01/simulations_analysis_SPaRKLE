#include <cmath>

double setPrecision(double value, int precision) {
    std::stringstream stream;
    stream << std::setprecision(precision) << std::fixed << value;
    double result;
    stream >> result;
    return result;
}

void normalizeHistogramAlongY(TH2F* h2) {
    int nBinsX = h2->GetNbinsX();
    int nBinsY = h2->GetNbinsY();

    // Iterare sui bin lungo l'asse X (colonne)
    for (int i = 1; i <= nBinsX; ++i) {
        // Calcolare la somma dei conteggi per la colonna i
        double colSum = 0;
        for (int j = 1; j <= nBinsY; ++j) {
            colSum += h2->GetBinContent(i, j);
        }
        
        // Normalizzare i bin della colonna i
        if (colSum != 0) {
            for (int j = 1; j <= nBinsY; ++j) {
                double content = h2->GetBinContent(i, j);
                double normalizedContent = content / colSum;
                h2->SetBinContent(i, j, setPrecision(normalizedContent, 4));
            }
        } else {
            // Se la somma della colonna è zero, stampare un avviso
            std::cerr << "Warning: Column " << i << " sum is zero. Skipping normalization for this column." << std::endl;
        }
    }
}


void PID_vs_energy_table(){
	TCanvas *c = new TCanvas("c", "PID vs ID", 1000, 800);

	c->SetLogy();
	//c->SetLogz();

	// Definisco le variabili per leggere i valori delle foglie:
    	double Ed_Calo0, Thin_x0_y0_ID0, Thin_x0_y1_ID1, Thin_max, Ed_DrilledVeto, Ed_BottomVeto, PID, ID;
    	
    // Specify custom bin edges for logarithmic scale
    const int numBinsX = 3; // Number of bins in x-direction
    const int numBinsY = 5; // Number of bins in y-direction
    double MinX = -2; // Log10 of minimum x-value
    double MaxX = 2; // Log10 of maximum x-value
    double logMinY = -3.0; // Log10 of minimum y-value
    double logMaxY = 3.0; // Log10 of maximum y-value

    // Create custom bin edges for x-axis
    double binEdgesX[numBinsX + 1];
    for (int i = 0; i <= numBinsX; ++i) {
        binEdgesX[i] = MinX + (MaxX - MinX) * i / numBinsX;
    }

	double binEdgesY[] = {0.001, 3, 5, 31, 50, 1000};

    TH2F *histogram = new TH2F("histogram", "; ; PID", numBinsX, binEdgesX, numBinsY, binEdgesY);

	histogram->GetXaxis()->SetLabelSize(0);
	histogram->GetXaxis()->SetTickLength(0);
	histogram->SetMinimum(-0.1);
	
	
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
	
    	// Copia solo gli eventi che soddisfano la condizione
    	int nentries = inputTree1->GetEntries();
    	
    	for (int i = 0; i < nentries; i++) {
        
        	inputTree1->GetEntry(i);
       	
       		if ((Ed_Calo0 > 0) && ((Thin_x0_y0_ID0 > 0)||(Thin_x0_y1_ID1 > 0)) && (Ed_DrilledVeto==0) && (Ed_BottomVeto==0)) {
       	
       			Thin_max = (Thin_x0_y0_ID0 > Thin_x0_y1_ID1) ? Thin_x0_y0_ID0 : Thin_x0_y1_ID1;
       			ID = -1;
       			PID = Thin_max*(Ed_Calo0+Thin_max);
       			
       			histogram->Fill(ID, PID);
            		outputTree1->Fill();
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
    	
    	// Copia solo gli eventi che soddisfano la condizione
    	nentries = inputTree2->GetEntries();
    	
    	for (int i = 0; i < nentries; i++) {
        
        	inputTree2->GetEntry(i);
       	
       		if ((Ed_Calo0 > 0) && ((Thin_x0_y0_ID0 > 0)||(Thin_x0_y1_ID1 > 0)) && (Ed_DrilledVeto==0) && (Ed_BottomVeto==0)) {
       	
       			Thin_max = (Thin_x0_y0_ID0 > Thin_x0_y1_ID1) ? Thin_x0_y0_ID0 : Thin_x0_y1_ID1;
       			ID = 0;
       			PID = Thin_max*(Ed_Calo0+Thin_max);
       			
       			histogram->Fill(ID, PID);
            		outputTree2->Fill();
        	}
    	}
    	
    	//carico il TTree delle particelle alpha
    	TFile *input3 = new TFile((path + "ALPHA_2cm_0_um.root").c_str());
    	TTree *inputTree3 = (TTree*)input3->Get("Edep");
    	
    	//Ne creo uno nuovo:
	TFile *output3 = TFile::Open((path + "output_ALPHA.root").c_str(), "RECREATE");
	TTree *outputTree3 = inputTree3->CloneTree(0);
	
	// Collega le variabili alle foglie del TTree
    	inputTree3->SetBranchAddress("Ed_Calo0", &Ed_Calo0);
    	inputTree3->SetBranchAddress("Thin_x0_y0_ID0", &Thin_x0_y0_ID0);
    	inputTree3->SetBranchAddress("Thin_x0_y1_ID1", &Thin_x0_y1_ID1);
    	inputTree3->SetBranchAddress("Ed_DrilledVeto", &Ed_DrilledVeto);
    	inputTree3->SetBranchAddress("Ed_BottomVeto", &Ed_BottomVeto);
    	
    	// Copia solo gli eventi che soddisfano la condizione
    	nentries = inputTree3->GetEntries();
    	
    	for (int i = 0; i < nentries; i++) {
        
        	inputTree3->GetEntry(i);
       	
       		if ((Ed_Calo0 > 0) && ((Thin_x0_y0_ID0 > 0)||(Thin_x0_y1_ID1 > 0)) && (Ed_DrilledVeto==0) && (Ed_BottomVeto==0)) {
       	
       			Thin_max = (Thin_x0_y0_ID0 > Thin_x0_y1_ID1) ? Thin_x0_y0_ID0 : Thin_x0_y1_ID1;
       			ID = 1;
       			PID = Thin_max*(Ed_Calo0+Thin_max);
       			
       			histogram->Fill(ID, PID);
            		outputTree3->Fill();
        	}
    	}
    	
    	histogram->Draw("COL TEXT"); // Disegna l'istogramma a colori
    	histogram->GetXaxis()->SetTitleOffset(1.3);
    	histogram->GetYaxis()->SetTitle("PID");
		histogram->GetYaxis()->SetTitleSize(0.05);
		histogram->GetYaxis()->SetTitleFont(42);

		for(int i = 0; i < 6; i++){
			TLine* l = new TLine(MinX, binEdgesY[i], MaxX, binEdgesY[i]);
			l -> SetLineWidth(1);
			l -> SetLineColor(kBlack);
			l -> Draw();
		}

		for(double i = 0; i < 4; i+=1.33333333333){
			TLine* l = new TLine(MinX+i, binEdgesY[0], MinX+i, binEdgesY[5]);
			l -> SetLineWidth(1);
			l -> SetLineColor(kBlack);
			l -> Draw();
		}
    	
    	TLatex text;
    	text.SetNDC();
    	text.SetTextFont(42);
    	text.SetTextSize(0.05);
    	text.DrawLatex(0.2, 0.04, "e^{-}");
    	text.DrawLatex(0.5, 0.04, "p^{+}");
    	text.DrawLatex(0.8, 0.04, "#alpha");

		normalizeHistogramAlongY(histogram);

    	c->Draw(); // Mostra il canvas
    	
    	std::cout << "Elettroni che superano la selezione: " << outputTree1->GetEntries() << std::endl;
    	std::cout << "Protoni che superano la selezione: " << outputTree2->GetEntries() << std::endl;
    	std::cout << "particelle alfa che superano la selezione: " << outputTree3->GetEntries() << std::endl;
    	
    	// Salva e chiudi i file
    	output1->Write();
    	output1->Close();
    	input1->Close();

		c->SaveAs("/home/nico/Desktop/SPARKLE-SpaceRider/PID_plots/PID_table.png");

}
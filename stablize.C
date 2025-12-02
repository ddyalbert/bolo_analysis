#include <fstream>
#include <iostream>
#include <TStyle.h>
#include <string>
#include "TVector.h"
#include "TCanvas.h"
#include "TF1.h"
#include "TH1.h"
#include "TTree.h"
#include "TFile.h"
#include "TMath.h"
#include "TGraph.h"
#include "TSpectrum.h"
#include "TH2D.h"

void stablize(){

	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_CS_1116/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_WTh_CS_1115/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/Background_CS/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_ustcBox_1118/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_OS_1123/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_1101/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN19/Background_biasCorr_0412/data/"; 	
	TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1202_4days/data/"; 

	Double_t        Amp; 
    Double_t        E_pre; 
    Double_t        BL_V; 
    
    TFile *f1 = new TFile(folderName + "../cutTree.root","READ"); 
    TTree *T1 = (TTree*) f1->Get("cutTree"); 
    
    T1->SetBranchAddress("Amp", &Amp); 
    T1->SetBranchAddress("E_pre", &E_pre); 
    T1->SetBranchAddress("BL_V", &BL_V);   
	
	// stablize coefficents 写入 ------------------------------------------------


	
	TString dummy;
	double Ef = 0.0;
	double kk = 1.0 , aa = 0.0;
	std::ifstream stabFile(folderName + "../stablize_coeff.txt");
	if(stabFile.is_open()){
		stabFile >> dummy >> kk;
		stabFile >> dummy >> aa;
	}
	stabFile.close();

    // -------------------------------------------------------------------------
	TH1D *hamp1 = new TH1D("hamp1","Calibration;Energy(MeV);Counts",200,0,8);
	TGraph *g1 = new TGraph();
	
	int n = T1->GetEntries();
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);
	
		if(E_pre < 4.9 || E_pre > 5.6) continue;
		if(E_pre < kk * BL_V + aa - 0.05) continue;
		if(E_pre > kk * BL_V + aa + 0.05) continue;

		g1->AddPoint(BL_V, E_pre);
		hamp1->Fill(E_pre);
		
	}

	TCanvas *ch1 = new TCanvas("ch1", "", 0, 0, 1000, 600);
	ch1->SetLogy();
	hamp1->Draw("SAME");    
	hamp1->SetLineColor(kBlue);

	TCanvas *c1 = new TCanvas("c1", "c1", 0, 0, 1000, 600);
	g1->Draw("AP");
	g1->GetXaxis()->SetTitle("Baseline(V)");
	g1->GetYaxis()->SetTitle("Energy(MeV)");

	g1->SetMarkerStyle(20);
	g1->SetMarkerSize(0.5);

	// fit --------------------------------------------------------
	TF1 *ff1 = new TF1("Linear Law","[0] * x  + [1]", -2.3 , -1.5);	
	g1->Fit(ff1,"R");

	std::ofstream stablize_out(folderName + "../stablize_coeff.txt", std::ios::trunc);
	stablize_out << "kk= " << ff1->GetParameter(0) << std::endl;
	stablize_out << "aa= " << ff1->GetParameter(1) << std::endl;
	stablize_out << "Ef= " << 5.407 << std::endl;
	stablize_out.close();

	// E = Ef * Amp / (k * Baseline + a) !!!

}






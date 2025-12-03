#include "TF1.h"
#include "TFile.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TGraph.h"
#include "TTree.h"
#include "TVectorD.h"

void anaCut(){

	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_CS_1116/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_WTh_CS_1115/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/Background_CS/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_ustcBox_1118/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_OS_1123/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_1101/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN19/Background_biasCorr_0412/data/"; 	
	TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1202_4days/data/"; 

	Double_t E_pre, E;
	Double_t BL_V, T_min, DT, RT, BL_RMS, correlation, chi2;

	TFile *cutFile = new TFile(folderName + "../cutTree.root","READ");
	if(!cutFile->IsOpen()){
		std::cout << "Cannot open cutTree file!" << std::endl;
		return;
	}
	TTree *cutTree = (TTree*) cutFile->Get("cutTree");
	cutTree->SetBranchAddress("E", &E_pre);
	cutTree->SetBranchAddress("BL_V", &BL_V);
	cutTree->SetBranchAddress("T_min", &T_min);
	cutTree->SetBranchAddress("DT", &DT);
	cutTree->SetBranchAddress("RT", &RT);
	cutTree->SetBranchAddress("BL_RMS", &BL_RMS);
	cutTree->SetBranchAddress("correlation", &correlation);
	cutTree->SetBranchAddress("chi2", &chi2);

	TFile *stablizeFile = new TFile(folderName + "../stablize.root","READ"); 
	if(!stablizeFile->IsOpen()){
		std::cout << "Cannot open stablize file!" << std::endl;
		return;
	}
	TTree *stablizeTree = (TTree*) stablizeFile->Get("stablizeTree"); 
    stablizeTree->SetBranchAddress("E", &E); 


	TH1D *hist_E = new TH1D("Energy",";Energy(MeV);Counts",1000,0,8);

	TGraph *g21 = new TGraph();
	TGraph *g22 = new TGraph();
	TGraph *g23 = new TGraph();
	TGraph *g24 = new TGraph();
	TGraph *g25 = new TGraph();
	TGraph *g31 = new TGraph();

    int n = cutTree->GetEntries();
	if(n != stablizeTree->GetEntries()){
		std::cout << "cutTree and stablizeTree have different number of entries!" << std::endl;
		return;
	}
	for(int i = 0;i < n;i ++){
		cutTree->GetEntry(i);
		stablizeTree->GetEntry(i);



		hist_E->Fill(E);

		g21->AddPoint(E, RT);
		g22->AddPoint(E, DT);
		g23->AddPoint(E, chi2);
		g24->AddPoint(E, correlation);
		g25->AddPoint(E, E_pre);
		g31->AddPoint(DT, RT);

	}
	cutFile->Close();
	stablizeFile->Close();


	TCanvas *ch0 = new TCanvas("Energy hist", "ch0", 0, 0, 1000, 600);
	ch0->SetLogy();
	hist_E->Draw("");    
	hist_E->SetLineColor(kBlue);

	TCanvas *c21 = new TCanvas("Energy-RiseTime", "c21", 0, 0, 800, 600);
	g21->Draw("AP");
	g21->SetTitle(";Energy(MeV);RiseTime(ms)");
	TCanvas *c22 = new TCanvas("Energy-DecayTime", "c22", 0, 0, 800, 600);
	g22->Draw("AP");	
	g22->SetTitle(";Energy(MeV);DecayTime(ms)");
	TCanvas *c23 = new TCanvas("Energy-chi2", "c23", 0, 0, 800, 600);
	g23->Draw("AP");	
	g23->SetTitle(";Energy(MeV);chi2");
	TCanvas *c24 = new TCanvas("Energy-correlation", "c24", 0, 0, 800, 600);
	g24->Draw("AP");	
	g24->SetTitle(";Energy(MeV);correlation");
	TCanvas *c25 = new TCanvas("Energy-E_pre", "c25", 0, 0, 800, 600);
	g25->Draw("AP");	
	g25->SetTitle(";Energy(MeV);Energy_pre(MeV)");
	TCanvas *c31 = new TCanvas("DecayTime-RiseTime", "c31", 0, 0, 800, 600);
	g31->Draw("AP");	
	g31->SetTitle(";DecayTime(ms);RiseTime(ms)");




}
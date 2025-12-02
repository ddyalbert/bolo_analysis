#include <fstream>
#include <iostream>
#include <TStyle.h>
#include <string>
#include "TParameter.h"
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

    Double_t        E_pre; 
    Double_t        BL_V;
    
    TFile *f1 = new TFile(folderName + "../cutTree.root","READ"); 
    TTree *T1 = (TTree*) f1->Get("cutTree"); 
    
    T1->SetBranchAddress("E", &E_pre); 
    T1->SetBranchAddress("BL_V", &BL_V);   
	
	// stablize coefficents 写入 ------------------------------------------------

	TParameter<Double_t> Ef_para("Ef", 1.0);
	TParameter<Double_t> kk_para("kk", 1.0);
	TParameter<Double_t> aa_para("aa", 0.0);

	TFile *stablizeFileR = new TFile(folderName + "../stablize.root","READ");
	if(stablizeFileR->IsOpen()){
		Ef_para.SetVal(((TParameter<Double_t>*)stablizeFileR->Get("Ef"))->GetVal());
		kk_para.SetVal(((TParameter<Double_t>*)stablizeFileR->Get("kk"))->GetVal());
		aa_para.SetVal(((TParameter<Double_t>*)stablizeFileR->Get("aa"))->GetVal());	
	}
	stablizeFileR->Close();
	double Ef = Ef_para.GetVal();
	double kk = kk_para.GetVal();
	double aa = aa_para.GetVal();

	double E;
	TTree *stablizeTree = new TTree("stablizeTree", "stablizeTree");
	stablizeTree->Branch("E", &E, "E/D");

    // -------------------------------------------------------------------------
	TH1D *hamp1 = new TH1D("hamp1","Calibration;Energy(MeV);Counts",200,0,8);
	TGraph *g1 = new TGraph();
	
	int n = T1->GetEntries();
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);

		E = E_pre * Ef / (kk * BL_V + aa);
		stablizeTree->Fill();
	
		if(E_pre < 4.9 || E_pre > 5.6) continue;
		if(E_pre < kk * BL_V + aa - 0.05) continue;
		if(E_pre > kk * BL_V + aa + 0.05) continue;

		g1->AddPoint(BL_V, E_pre);
		hamp1->Fill(E_pre);
	}

	// TCanvas *ch1 = new TCanvas("ch1", "", 0, 0, 1000, 600);
	// ch1->SetLogy();
	// hamp1->Draw("SAME");    
	// hamp1->SetLineColor(kBlue);

	TCanvas *c1 = new TCanvas("c1", "c1", 0, 0, 1000, 600);
	g1->Draw("AP");
	g1->GetXaxis()->SetTitle("Baseline(V)");
	g1->GetYaxis()->SetTitle("Energy(MeV)");

	g1->SetMarkerStyle(20);
	g1->SetMarkerSize(0.5);

	// fit --------------------------------------------------------
	TF1 *ff1 = new TF1("Linear Law","[0] * x  + [1]", -2.3 , -1.5);	
	g1->Fit(ff1,"R");

	Ef_para.SetVal(5.407);
	kk_para.SetVal(ff1->GetParameter(0));
	aa_para.SetVal(ff1->GetParameter(1));

	TFile *stablizeFile = new TFile(folderName + "../stablize.root","RECREATE");
	stablizeTree->Write();
	Ef_para.Write();
	kk_para.Write();	
	aa_para.Write();
	stablizeFile->Close();

}






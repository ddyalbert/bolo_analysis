#include "singleData.h"
#include "TParameter.h"
#include <iostream>
#include <fstream>
#include "TF1.h"
#include "TFile.h"
#include "TTree.h"
#include "TVectorD.h"

void singleData(TString folderName, TH1D *hamp1){

	Double_t E;
	TFile *calibFile = new TFile(folderName + "../calibration.root", "READ");
	if(!calibFile->IsOpen()){
		std::cout << "Cannot open calibration file!" << std::endl;
		return;
	}
	TTree *T1 = (TTree*) calibFile->Get("calibTree");
	T1->SetBranchAddress("E", &E);
	
	int n = T1->GetEntries();
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);
		hamp1->Fill(E);
	}
	calibFile->Close();

}

void singleData(TString folderName, TH1D *hamp1, double *pp, bool isWriteTree){

	Double_t E; 
    TFile *f1 = new TFile(folderName + "../stablize.root","READ"); 
	if(!f1->IsOpen()){
		std::cout << "Cannot open stablize file!" << std::endl;
		return;
	}
    TTree *T1 = (TTree*) f1->Get("stablizeTree"); 
    T1->SetBranchAddress("E", &E); 

	double EE;
	TTree *calibTree = new TTree("calibTree", "calibTree");
	calibTree->Branch("E", &EE, "E/D");
	
    int n = T1->GetEntries();
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);
		EE = pp[0] + pp[1] * E + pp[2] * pow(E,2);
		hamp1->Fill(EE);
		if(isWriteTree) calibTree->Fill();
	}
	f1->Close();

	TVectorD pp_vec(3, pp);
	TFile *calibFile = new TFile(folderName + "../calibration.root", "RECREATE");
	if(isWriteTree) calibTree->Write();
	pp_vec.Write("calib_coff");
	calibFile->Close();

}
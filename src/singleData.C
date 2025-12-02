#include "singleData.h"
#include "TParameter.h"
#include <iostream>
#include <fstream>
#include "TF1.h"
#include "TFile.h"
#include "TTree.h"

double singleData(TString folderName, TH1D *hamp1){

	double pp[3] = {0.0, 1.0, 0.0};
	std::ifstream calibFile(folderName + "../calib_stabilize.txt");
	if(calibFile.is_open()){
		std::string dummy;
		calibFile >> dummy >> pp[0];
		calibFile >> dummy >> pp[1];
		calibFile >> dummy >> pp[2];
		calibFile.close();
	}

	return singleData(folderName, hamp1, pp);
}

double singleData(TString folderName, TH1D *hamp1, double *pp){

    Double_t        E_pre; 
    Double_t        BL_V; 

    TFile *f1 = new TFile(folderName + "../cutTree.root","READ"); 
    TTree *T1 = (TTree*) f1->Get("cutTree"); 

    T1->SetBranchAddress("E_pre", &E_pre); 
    T1->SetBranchAddress("BL_V", &BL_V); 

	TFile *paraFile = new TFile(folderName + "../parametes.root", "READ");
	double time = ((TParameter<Double_t>*)paraFile->Get("dataLength(h)"))->GetVal();
	if(!paraFile->IsOpen()){
		std::cout << "Cannot open parametes file!" << std::endl;
		return 0;
	}
	paraFile->Close();
	

	// stablize coefficents 写入 ------------------------------------------------
	std::string dummy;
	double kk = 1.0 , aa = 0.0; double Ef = 1.0;
	std::ifstream stabFile(folderName + "../stablize_coeff.txt");
	stabFile >> dummy >> kk;
	stabFile >> dummy >> aa;
	stabFile >> dummy >> Ef;
	stabFile.close();


    int n = T1->GetEntries();
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);

		double E = E_pre * Ef / (kk * BL_V + aa);
		E = pp[0] + pp[1] * E + pp[2] * pow(E,2);

		hamp1->Fill(E);
		
	}

	f1->Close();

	std::ofstream calibFile(folderName + "../calib_stabilize.txt", std::ios::trunc);
	calibFile << "pp[0]= " << pp[0] << std::endl;
	calibFile << "pp[1]= " << pp[1] << std::endl;
	calibFile << "pp[2]= " << pp[2] << std::endl;
	calibFile.close();

	return time;

}
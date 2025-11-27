#include "singleData.h"

#include <iostream>
#include <fstream>
#include "TF1.h"
#include "TFile.h"
#include "TTree.h"

using namespace TMath;

int singleData(TString folderName, TH1D *hamp1){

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

int singleData(TString folderName, TH1D *hamp1, double *pp){

	Long64_t        MaxPos;
	Double_t        Baseline;
	Double_t        Amp_raw;
	Float_t         Amp_filtered;
	Long64_t        RiseTime;
	Long64_t        DecayTime;
	Double_t        TVL;
	Double_t        TVR;
	Double_t        Chi2raw;
	Double_t        Chi2filtered;
	Double_t        amp_rawfit;
	Double_t        bl_rawfit;
	Double_t        lstsq_rawfit;
	Double_t        amp_filterfit;
	Double_t        bl_filterfit;
	Double_t        lstsq_filterfit;
	Double_t        bl_RMS;
	Double_t        bl_slope;
	Double_t        bl_chi2;

    TFile *f1 = new TFile(folderName + "TriggerEvent.root","READ");
	TTree *T1 = (TTree*) f1->Get("tree1");

    // Set branch addresses and branch pointers	-------------------------------------
	T1->SetBranchAddress("MaxPos", &MaxPos);
	T1->SetBranchAddress("Baseline", &Baseline);
	T1->SetBranchAddress("Amp_raw", &Amp_raw);
	T1->SetBranchAddress("Amp_filtered", &Amp_filtered);
	T1->SetBranchAddress("RiseTime", &RiseTime);
	T1->SetBranchAddress("DecayTime", &DecayTime);
	T1->SetBranchAddress("TVL", &TVL);
	T1->SetBranchAddress("TVR", &TVR);
	T1->SetBranchAddress("Chi2raw", &Chi2raw);
	T1->SetBranchAddress("Chi2filtered", &Chi2filtered);
	T1->SetBranchAddress("amp_rawfit", &amp_rawfit);
	T1->SetBranchAddress("bl_rawfit", &bl_rawfit);
	T1->SetBranchAddress("lstsq_rawfit", &lstsq_rawfit);
	T1->SetBranchAddress("amp_filterfit", &amp_filterfit);
	T1->SetBranchAddress("bl_filterfit", &bl_filterfit);
	T1->SetBranchAddress("lstsq_filterfit", &lstsq_filterfit);
	T1->SetBranchAddress("bl_RMS", &bl_RMS);
	T1->SetBranchAddress("bl_slope", &bl_slope);
	T1->SetBranchAddress("bl_chi2", &bl_chi2);

	std::string dummy;
    // 从文件读取cut条件参数 ---------------------------------------------------------
	int RT_min = 0, RT_max = 100;
	int DT_min = 0, DT_max = 100;
	double Chi2_max = 100;
	double ff_min = 0.0;

	std::ifstream cutFile(folderName + "../cut_condition.txt");
	cutFile >> dummy >> RT_min;
	cutFile >> dummy >> RT_max;
	cutFile >> dummy >> DT_min;
	cutFile >> dummy >> DT_max;	
	cutFile >> dummy >> Chi2_max;
	cutFile >> dummy >> ff_min;
	cutFile.close();

	// stablize coefficents 写入 ------------------------------------------------
	double kk = 1.0 , aa = 0.0; double Ef = 1.0;
	std::ifstream stabFile(folderName + "../stablize_coeff.txt");
	stabFile >> dummy >> kk;
	stabFile >> dummy >> aa;
	stabFile >> dummy >> Ef;
	stabFile.close();


    int n = T1->GetEntries();
	int time = 0;
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);

		if(Amp_raw < 0 || Amp_filtered < 0 || amp_filterfit < 0 || amp_rawfit < 0) continue;
		if(RiseTime <= 0 || DecayTime <= 0) continue;
		
		if(RiseTime < RT_min || RiseTime >= RT_max)continue;
		if(DecayTime < DT_min || DecayTime >= DT_max)continue;		
		if(Chi2filtered > Chi2_max)continue;
		if(amp_filterfit < ff_min) continue;

		if(time < MaxPos){
			time = MaxPos;
		}

		double amp = amp_filterfit * Amp_filtered;
		double E = amp * Ef / (kk * Baseline + aa);
		E = pp[0] + pp[1] * E + pp[2] * pow(E,2);

		hamp1->Fill(E);
		
	}


	std::ofstream calibFile(folderName + "../calib_stabilize.txt", std::ios::trunc);
	calibFile << "pp[0]= " << pp[0] << std::endl;
	calibFile << "pp[1]= " << pp[1] << std::endl;
	calibFile << "pp[2]= " << pp[2] << std::endl;
	calibFile.close();

	return time;

}
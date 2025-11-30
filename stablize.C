#include <fstream>
#include <iostream>
#include <TStyle.h>
#include <string>
#include "TCanvas.h"
#include "TF1.h"
#include "TH1.h"
#include "TTree.h"
#include "TFile.h"
#include "TMath.h"
#include "TGraph.h"
#include "TSpectrum.h"
#include "TH2D.h"

using namespace TMath;


void stablize(){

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
	
	// TString folderName = "~/disk/bolometer/Data/RUN33/NTD_CS_1116/data/"; 
	// TString folderName = "~/disk/bolometer/Data/RUN33/NTD_WTh_CS_1115/data/"; 
	// TString folderName = "~/disk/bolometer/Data/RUN33/Background_CS/data/"; 
	// TString folderName = "~/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/"; 
	TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/fHuL_WTh_CS/heat/data/"; 
	// TString folderName = "~/disk/bolometer/Data/RUN33/WTh_CS_ustcBox_1118/data/"; 
	// TString folderName = "~/disk/bolometer/Data/RUN33/WTh_CS_1101/data/"; 
	// TString folderName = "~/disk/bolometer/Data/RUN19/Background_biasCorr_0412/data/"; 	

	TFile *f1 = new TFile(folderName + "TriggerEvent.root","READ");
	TTree *T1 = (TTree*) f1->Get("tree1");

	// Set branch addresses and branch pointers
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

	// 从文件读取刻度系数写入 -----------------------------------------------------
	double pp[3] = {0., 0., 0.};
	std::ifstream calibFile(folderName + "../calib_coeff.txt");
	std::string dummy;
	calibFile >> dummy >> pp[0];
	calibFile >> dummy >> pp[1];
	calibFile >> dummy >> pp[2];
	calibFile.close();
	
	// cut conditions 写入 	-----------------------------------------------------
	int RT_min = 0, RT_max = 100;
	int DT_min = 0, DT_max = 100;
	double Chi2_max = 100;
	double ff_min = 0.0, ff_max = 100.0;

	std::ifstream cutFile(folderName + "../cut_condition.txt");
	cutFile >> dummy >> RT_min;
	cutFile >> dummy >> RT_max;
	cutFile >> dummy >> DT_min;
	cutFile >> dummy >> DT_max;	
	cutFile >> dummy >> Chi2_max;
	cutFile >> dummy >> ff_min;
	cutFile >> dummy >> ff_max;
	cutFile.close();
	
	// stablize coefficents 写入 ------------------------------------------------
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
	
	int k = 0;
	int n = T1->GetEntries();
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);
		
		if(Amp_raw < 0 || Amp_filtered < 0 || amp_filterfit < 0 || amp_rawfit < 0) continue;
		if(RiseTime <= 0 || DecayTime <= 0) continue;
		
		if(RiseTime < RT_min || RiseTime >= RT_max)continue;
		if(DecayTime < DT_min || DecayTime >= DT_max)continue;		
		if(Chi2filtered > Chi2_max)continue;
		if(amp_filterfit < ff_min || amp_filterfit > ff_max) continue;
		// if(RiseTime < 20 || RiseTime >= 40)continue;
		// if(DecayTime < 55 || DecayTime >= 90)continue;
		// if(Amp_raw < 3.5E4) continue;
		// if(Amp_filtered > 3.3E6) continue;	

		double amp = amp_filterfit * Amp_filtered;
		double E = pp[0] + pp[1] * amp + pp[2] * pow(amp,2);

		if(amp < 2.84E4 || amp > 2.96E4) continue;
		if(amp < kk * Baseline + aa - 100) continue;
		if(amp > kk * Baseline + aa + 100) continue;

		// if(Baseline < 5.8E6) continue;
		g1->SetPoint(k, Baseline, amp);
		hamp1->Fill(E);

		k++;
	}

	TCanvas *ch1 = new TCanvas("ch1", "", 0, 0, 1000, 600);
	ch1->SetLogy();
	hamp1->Draw("SAME");    
	hamp1->SetLineColor(kBlue);

	TCanvas *c1 = new TCanvas("c1", "c1", 0, 0, 1000, 600);
	g1->Draw("AP");
	g1->GetXaxis()->SetTitle("Baseline(ADC)");
	g1->GetYaxis()->SetTitle("Amplitude(ADC)");

	g1->SetMarkerStyle(20);
	g1->SetMarkerSize(0.5);

	// fit --------------------------------------------------------
	TF1 *ff1 = new TF1("Linear Law","[0] * x  + [1]", 2.0E4 , 2.5E4);	
	g1->Fit(ff1,"R");

	std::ofstream stablize_out(folderName + "../stablize_coeff.txt", std::ios::trunc);
	stablize_out << "kk= " << ff1->GetParameter(0) << std::endl;
	stablize_out << "aa= " << ff1->GetParameter(1) << std::endl;
	stablize_out << "Ef= " << 5.407 << std::endl;
	stablize_out.close();

	// E = Ef * Amp / (k * Baseline + a) !!!

}






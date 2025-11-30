#include <fstream>
#include <iostream>
#include <TStyle.h>
#include <TString.h>
#include <string>
#include "TCanvas.h"
#include "TF1.h"
#include "TH1.h"
#include "TTree.h"
#include "TFile.h"
#include "TMath.h"
#include "TGraph.h"

using namespace TMath;


void ADC_hist(){

// 用于简单CUT和肉眼的calibration
// 写入初步的calibration的系数到文件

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
	
	TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/fHuL_WTh_CS/light/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_OS_1123/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_CS_1116/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/Background_OS/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_1103/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN19/Na22_30h_0317/data/"; 

	std::cout << folderName + "TriggerEvent.root" << std::endl;
	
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


	// 初步刻度系数 ------------------------------------------------------------------
	double pp[] = {0., 2E-4}; // energy = pp[0] + pp[1] * ADC

	std::ofstream calibFile(folderName + "../calib_coeff.txt", std::ios::trunc);
	calibFile << "pp[0]= " << pp[0] << std::endl;
	calibFile << "pp[1]= " << pp[1] << std::endl;
	calibFile.close();


	// 绘图 ----------------------------------------------------------------------------
	TGraph *g1 = new TGraph();
	TGraph *g2 = new TGraph();
	TGraph *g3 = new TGraph();
	TGraph *g4 = new TGraph();
 
	TH1D *hamp1 = new TH1D("hamp1","Amplitude;ADC;Counts",250,0, 60E3);


	int k = 0;
	int n = T1->GetEntries();

	int time = 0;

	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);

		if(Amp_raw < 0 || Amp_filtered < 0 || amp_filterfit < 0 || amp_rawfit < 0) continue;
		if(RiseTime <= 0 || DecayTime <= 0) continue;

		// if(RiseTime < 10 || RiseTime >= 35)continue;
		// if(DecayTime < 100 || DecayTime >= 220)continue;
		// if(Chi2filtered > 0.4) continue;
		
		// if(RiseTime < 10 || RiseTime >= 35)continue;
		// if(DecayTime < 100 || DecayTime >= 220)continue;
		// if(Chi2filtered > .32) continue;
		

		double amp = amp_filterfit * Amp_filtered;

		g1->SetPoint(k, amp, Chi2filtered );
		g2->SetPoint(k, amp, RiseTime);
		g3->SetPoint(k, amp, DecayTime);
		g4->SetPoint(k, amp, Amp_raw);

		hamp1->Fill(amp);

		if(time < MaxPos) time = MaxPos;

		k ++;
	}

	std::cout << "time = " << time/5000./3600. << std::endl;


    TCanvas *ch1 = new TCanvas("ch1", "", 0, 0, 1000, 600);
	ch1->SetLogy();
    hamp1->Draw("HIST");

	TCanvas *c1 = new TCanvas("c1", "c1", 0, 0, 800, 600);
	g1->Draw("AP");
	g1->SetTitle(";Amplitude(ADC);Chi2");
	TCanvas *c2 = new TCanvas("c2", "c2", 0, 0, 800, 600);
	g2->Draw("AP");
	g2->SetTitle(";Amplitude(ADc);RiseTime");
	TCanvas *c3 = new TCanvas("c3", "c3", 0, 0, 800, 600);
	g3->Draw("AP");
	g3->SetTitle(";Amplitude(ADC);DecayTime");	
	TCanvas *c4 = new TCanvas("c4", "c4", 0, 0, 800, 600);
	g4->Draw("AP");
	g4->SetTitle(";Amp(ADC);Amp_raw(ADC)");	



}

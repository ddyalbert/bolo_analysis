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


void light(){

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

	// 绘图 ----------------------------------------------------------------------------
	TGraph *g1 = new TGraph();
	TGraph *g2 = new TGraph();
	TGraph *g3 = new TGraph();
	TGraph *g4 = new TGraph();
	TGraph *g5 = new TGraph();
	TGraph *g6 = new TGraph();
	TGraph *g7 = new TGraph();
	TGraph *g8 = new TGraph();
	TGraph *g9 = new TGraph();

	TH1D *hamp1 = new TH1D("hamp1","Amplitude;ADC;Counts",1000,0, 3E4);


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
		
		if(RiseTime < 10 || RiseTime >= 20)continue;
		if(DecayTime < 18 || DecayTime >= 28)continue;
		if(Chi2filtered > 0.68 || Chi2filtered < 0.64) continue;


		double amp = amp_filterfit * Amp_filtered;
		if(amp < 1000) continue;
		



		g1->SetPoint(k, MaxPos, Baseline);
		g2->SetPoint(k, amp, RiseTime);
		g3->SetPoint(k, amp, DecayTime);
		g4->SetPoint(k, amp, Chi2filtered);

		g5->SetPoint(k, Baseline, amp);
		// g6->SetPoint(k, Baseline, RiseTime);
		// g7->SetPoint(k, Baseline, DecayTime);

		g8->SetPoint(k, Amp_filtered, Amp_raw);
		g9->SetPoint(k, amp, amp_filterfit);

		hamp1->Fill(amp);

		if(time < MaxPos) time = MaxPos;

		k ++;
	}

	std::cout << "time = " << time/5000./3600. << std::endl;


    TCanvas *ch1 = new TCanvas("ch1", "", 0, 0, 1000, 600);
	// ch1->SetLogy();
    hamp1->Draw("HIST");

	TCanvas *c1 = new TCanvas("c1", "c1", 0, 0, 800, 600);
	g1->Draw("AP");
	g1->SetTitle(";Time(Point);Baseline(ADC)");
	TCanvas *c2 = new TCanvas("c2", "c2", 0, 0, 800, 600);
	g2->Draw("AP");
	g2->SetTitle(";Amp(ADC);RiseTime");
	TCanvas *c3 = new TCanvas("c3", "c3", 0, 0, 800, 600);
	g3->Draw("AP");
	g3->SetTitle(";Amp(ADC);DecayTime");
	TCanvas *c4 = new TCanvas("c4", "c4", 0, 0, 800, 600);
	g4->Draw("AP");
	g4->SetTitle(";Amp(ADC);Chi2");

	TCanvas *c5 = new TCanvas("c5", "c5", 0, 0, 800, 600);
	g5->Draw("AP");
	g5->SetTitle(";Baseline(ADC);Amp(ADC)");
	// TCanvas *c6 = new TCanvas("c6", "c6", 0, 0, 800, 600);	
	// g6->Draw("AP");
	// g6->SetTitle(";Baseline(ADC);RiseTime");
	// TCanvas *c7 = new TCanvas("c7", "c7", 0, 0, 800, 600);
	// g7->Draw("AP");
	// g7->SetTitle(";Baseline(ADC);DecayTime");
	
	TCanvas *c8 = new TCanvas("c8", "c8", 0, 0, 800, 600);
	g8->Draw("AP");
	g8->SetTitle(";Amp_filtered(ADC);Amp_raw(ADC)");


	TCanvas *c9 = new TCanvas("c9", "c9", 0, 0, 800, 600);
	g9->Draw("AP");
	g9->SetTitle(";Amp(ADC);Amp_filterfit(ADC)");




}

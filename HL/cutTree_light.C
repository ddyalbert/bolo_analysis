#include <fstream>
#include <iostream>
#include <TStyle.h>
#include <vector>
#include <string>
#include "TCanvas.h"
#include "TF1.h"
#include "TH1.h"
#include "TMath.h"
#include "TGraph.h"
#include "TSpectrum.h"
#include "TH2D.h" 
#include "TParameter.h"
#include "TFile.h"

#include "myMacros.h"

bool lineCut(double x, double y, std::vector<double> xn, std::vector<double> yn);
void cutTree_light(bool isWrite = false){

	// gROOT->SetBatch(kTRUE);
	TString folderName = MYFOLDERNAME;
	folderName = folderName + "../../light/data/";

	READ_RAW_TREE

	TFile *paraFile = new TFile(folderName + "../dataInfo.root", "READ");
	if(!paraFile->IsOpen()){
		std::cout << "Cannot open dataInfo file!" << std::endl;
		return;
	}
	Double_t pp = ((TParameter<Double_t>*)paraFile->Get("preCalibCoff"))->GetVal();
	Int_t sampling = ((TParameter<Int_t>*)paraFile->Get("sampling"))->GetVal();
	paraFile->Close();

	// 绘图 ----------------------------------------------------------------------------

	TH1D *hamp1 = new TH1D("hamp1",";Energy(keV);Counts",1000,0,3000);
	TH1D *hamp2 = new TH1D("hamp2",";Baseline Slope(V/s);Counts",500, -2, 2);
	TH1D *hamp3 = new TH1D("hamp3",";Baseline RMS(mV);Counts",100,0,10);

	float DTMax = 10, RTMax = 10, binWidth = 0.2;
	TH2D *hamp4 = new TH2D("hamp4",";DecayTime(ms);RiseTime(ms)",DTMax/binWidth,0,DTMax,RTMax/binWidth,0,RTMax);

	TGraph *g11 = new TGraph();
	TGraph *g21 = new TGraph();
	TGraph *g22 = new TGraph();
	TGraph *g23 = new TGraph();
	TGraph *g24 = new TGraph();
	TGraph *g31 = new TGraph();
	TGraph *g32 = new TGraph();
	TGraph *g33 = new TGraph();
	TGraph *g41 = new TGraph();
	TGraph *g42 = new TGraph();
	TGraph *g51 = new TGraph();


	// cutTree ----------------------------------------------------------------------------
	
	double E_pre, BL_V, T_min, DT, RT, Amp, BL_RMS, BL_slope;
	TTree *cutTree = new TTree("cutTree", "cutTree");

	if(isWrite){
		cutTree->Branch("Amp", &Amp, "Amp/D");
		cutTree->Branch("E", &E_pre, "E/D");
		cutTree->Branch("BL_V", &BL_V, "BL_V/D");
		cutTree->Branch("BL_RMS", &BL_RMS, "BL_RMS/D");
		cutTree->Branch("T_min", &T_min, "T_min/D");
		cutTree->Branch("DT", &DT, "DT/D");
		cutTree->Branch("RT", &RT, "RT/D");
		cutTree->Branch("correlation", &correlation, "correlation/D");
		cutTree->Branch("chi2", &Chi2filtered, "chi2/D");
		cutTree->Branch("BL_slope", &BL_slope, "BL_slope/D");
	}
	

	std::vector<double> xn{0,   200, 500,  1000,    2000,    4000,     10000,  25000};
	std::vector<double> yn{0.9, 0.9, 0.95, 0.98, 0.995, 0.995, 0.995,0.995};
	TGraph *glines = new TGraph(xn.size(), &xn[0], &yn[0]);


	int n = T1->GetEntries();
	int k = 0;
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);

		if(Amp_raw < 0 || Amp_filtered < 0 || amp_filterfit < 0 || amp_rawfit < 0) continue;
		if(RiseTime <= 0 || DecayTime <= 0) continue;

		// cut events ----------------------------------------------

		// if(correlation < 0.994) continue;
		// if(Chi2filtered > 0.85 || Chi2filtered < 0.77) continue;

		Amp = amp_filterfit * Amp_filtered;
		E_pre = pp * Amp; 
		// if(E_pre < 1000) continue;
		// if(!lineCut(E_pre, correlation, xn, yn)) continue;

		BL_RMS = 5000.0/pow(2,22) * bl_RMS;
		BL_slope = 5.0/pow(2,22) * bl_slope * sampling;
		// if(BL_RMS > 2) continue;
		// if(BL_slope < -0.4 || BL_slope > 0.4) continue;
		
		DT = 1000.0/sampling * DecayTime;
		RT = 1000.0/sampling * RiseTime;
		// if(DT < 3.5 || DT > 5.2) continue;
		// if(RT < 0.8 || RT > 1.2) continue;


		BL_V = 5.0/pow(2,22) * Baseline - 10;
		T_min = 1.0*MaxPos/sampling/60;

		hamp1->Fill(E_pre);
		hamp2->Fill(BL_slope);
		hamp3->Fill(BL_RMS);
		hamp4->Fill(DT,RT);

		// g11->AddPoint(T_min, BL_V);
		g21->AddPoint(E_pre, RT);
		g22->AddPoint(E_pre, DT);
		g23->AddPoint(E_pre, Chi2filtered);
		g24->AddPoint(E_pre, correlation);
		g31->AddPoint(BL_V, E_pre);
		// g32->AddPoint(BL_V, RiseTime);
		// g33->AddPoint(BL_V, DecayTime);
		g41->AddPoint(Amp_filtered, Amp_raw);
		// g42->AddPoint(E_pre, amp_filterfit);
        // g51->AddPoint(T_min, E_pre);

		if(isWrite) cutTree->Fill();
		
		k++;
	}

	if (!isWrite){
	
		TCanvas *ch1 = new TCanvas("Energy hist", "", 0, 0, 1000, 600);
		// ch1->SetLogy();
		hamp1->Draw("SAME");    
		hamp1->SetLineColor(kBlue);

		TCanvas *ch2 = new TCanvas("Baseline Slope hist", "", 0, 0, 900, 600);
		hamp3->Draw("SAME");
		TCanvas *ch3 = new TCanvas("Baseline RMS hist", "", 0, 0, 900, 600);
		hamp2->Draw("SAME");

		// TCanvas *c11 = new TCanvas("Time-Baseline", "c11", 0, 0, 800, 600);
		// g11->Draw("AP");
		// g11->SetTitle(";Time(min);Baseline(V)");

		TCanvas *c21 = new TCanvas("Energy-RiseTime", "c21", 0, 0, 800, 600);
		g21->Draw("AP");
		g21->SetTitle(";Energy(keV);RiseTime(ms)");
		TCanvas *c22 = new TCanvas("Energy-DecayTime", "c22", 0, 0, 800, 600);
		g22->Draw("AP");
		g22->SetTitle(";Energy(keV);DecayTime(ms)");
		TCanvas *c23 = new TCanvas("Energy-Chi2", "c23", 0, 0, 800, 600);
		g23->Draw("AP");
		g23->SetTitle(";Energy(keV);Chi2");
		TCanvas *c24 = new TCanvas("Energy-Correlation", "c24", 0, 0, 800, 600);
		// g24->SetTitle(";Energy(keV);Correlation");
		glines->SetLineColor(kRed);
		g24->Draw("AP");
		glines->Draw("SAME");
		c24->Update();

		// TCanvas *c31 = new TCanvas("Baseline-Energy", "c31", 0, 0, 800, 600);
		// g31->Draw("AP");
		// g31->SetTitle(";Baseline(V);Energy(keV)");
		// TCanvas *c32 = new TCanvas("Baseline-RiseTime", "c32", 0, 0, 800, 600);
		// g32->Draw("AP");
		// g32->SetTitle(";Baseline(V);RiseTime");
		// TCanvas *c33 = new TCanvas("Baseline-DecayTime", "c33", 0, 0, 800, 600);
		// g33->Draw("AP");
		// g33->SetTitle(";Baseline(V);DecayTime");

		TCanvas *c41 = new TCanvas("Amp_filtered-Amp_raw", "c41", 0, 0, 800, 600);
		g41->Draw("AP");
		g41->SetTitle(";Amp_filtered(ADC);Amp_raw(ADC)");

		TF1 *linefit = new TF1("linefit", "[0] * x + [1]", 0, 3E6);
		g41->Fit(linefit, "R");

		// TCanvas *c42 = new TCanvas("Energy-Amp_filterfit", "c42", 0, 0, 800, 600);
		// g42->Draw("AP");
		// g42->SetTitle(";Energy(keV);Amp_filterfit");

		// TCanvas *c51 = new TCanvas("Time-Energy", "c51", 0, 0, 800, 600);
		// g51->Draw("AP");
		// g51->SetTitle(";Time(min);Energy(keV)");

		TCanvas *ch4 = new TCanvas("DecayTime-RiseTime hist", "", 0, 0, 800, 600);
		hamp4->SetStats(0);
		hamp4->Draw("COLZ");

	}


	if(isWrite){
		TFile *cutFile = new TFile(folderName + "../cutTree.root", "RECREATE");
		cutTree->Write();
		cutFile->Close();
	}

	f1->Close();

	std::cout << "Total events = " << n << std::endl;
	std::cout << "Cut events = " << k << std::endl;
	
}


bool lineCut(double x, double y, std::vector<double> xn, std::vector<double> yn){

	if (x < xn[0]) return true;
	for(size_t i = 0;i < xn.size() - 1;i++){
		if(x < xn[i + 1]){
			double k = (yn[i+1] - yn[i]) / (xn[i+1] - xn[i]);
			double b = yn[i] - k * xn[i];

			if(y >= k * x + b) return true;
			else return false;
		}
	}
	return true;
}
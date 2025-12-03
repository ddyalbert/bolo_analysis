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

#include "myMacros.h"

bool lineCut(double x, double y, std::vector<double> xn, std::vector<double> yn);
void cutTree(bool isWrite = false){

	// gROOT->SetBatch(kTRUE);

	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_CS_1116/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_WTh_CS_1115/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/Background_CS/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_ustcBox_1118/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_OS_1123/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_1101/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN19/Background_biasCorr_0412/data/"; 	
	TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1202_4days/data/"; 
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

	TH1D *hamp1 = new TH1D("hamp1",";Energy(MeV);Counts",200,0,3);
	TH1D *hamp2 = new TH1D("hamp2",";Baseline Slope;Counts",500, -1000, 1000);
	TH1D *hamp3 = new TH1D("hamp3",";Baseline RMS(mV);Counts",100,0,10);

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
	TGraph *g52 = new TGraph();


	// cutTree ----------------------------------------------------------------------------
	
	double E_pre, BL_V, T_min, DT, RT, Amp, BL_RMS;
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
	}
	

	std::vector<double> xn{0.00,0.25,0.50};
	std::vector<double> yn{0.86,0.86,0.96};

	int n = T1->GetEntries();
	int k = 0;
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);

		if(Amp_raw < 0 || Amp_filtered < 0 || amp_filterfit < 0 || amp_rawfit < 0) continue;
		if(RiseTime <= 0 || DecayTime <= 0) continue;

		// cut events ----------------------------------------------
		Amp = amp_filterfit * Amp_filtered;
		E_pre = pp * Amp;
		BL_RMS = 5000.0/pow(2,22) * bl_RMS;
		DT = 1000.0/sampling * DecayTime;
		RT = 1000.0/sampling * RiseTime;

		// if(E_pre < 5.25 || E_pre > 5.5) continue;
		if(correlation < 0.95) continue;
		if(E_pre > 8) continue;


		if(Chi2filtered > 0.84 || Chi2filtered < 0.78) continue;
		if(bl_slope < -150 || bl_slope > 200) continue;
		if(BL_RMS > 3 ) continue;

		if(DT < 8 || DT > 12) continue;
		if(RT < 3 || RT > 6) continue;

		if(bl_RMS > 2000 ) continue;


		
		BL_V = 5.0/pow(2,22) * Baseline - 10;
		
		T_min = MaxPos/sampling/60;



		hamp1->Fill(E_pre);

		hamp2->Fill(bl_slope);
		hamp3->Fill(BL_RMS);

		// outfile << MaxPos << " " << Amp_raw << " " << Amp_filtered << " " << E_pre << std::endl;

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
        g52->AddPoint(DT, RT);

		if(isWrite) cutTree->Fill();
		
		k++;
	}

	if(isWrite){
		TFile *cutFile = new TFile(folderName + "../cutTree.root", "RECREATE");
		cutTree->Write();
		cutFile->Close();
	}

	if (!isWrite){
	
		TCanvas *ch1 = new TCanvas("Energy hist", "", 0, 0, 1000, 600);
		ch1->SetLogy();
		hamp1->Draw("SAME");    
		hamp1->SetLineColor(kBlue);

		TCanvas *ch2 = new TCanvas("Baseline Slope hist", "", 0, 0, 800, 600);
		hamp3->Draw("SAME");

		TCanvas *ch3 = new TCanvas("Baseline RMS hist", "", 0, 0, 800, 600);
		hamp2->Draw("SAME");


		TCanvas *c11 = new TCanvas("Time-Baseline", "c11", 0, 0, 800, 600);
		g11->Draw("AP");
		g11->SetTitle(";Time(min);Baseline(V)");

		TCanvas *c21 = new TCanvas("Energy-RiseTime", "c21", 0, 0, 800, 600);
		g21->Draw("AP");
		g21->SetTitle(";Energy(MeV);RiseTime(ms)");
		TCanvas *c22 = new TCanvas("Energy-DecayTime", "c22", 0, 0, 800, 600);
		g22->Draw("AP");
		g22->SetTitle(";Energy(MeV);DecayTime(ms)");
		TCanvas *c23 = new TCanvas("Energy-Chi2", "c23", 0, 0, 800, 600);
		g23->Draw("AP");
		g23->SetTitle(";Energy(MeV);Chi2");
		TCanvas *c24 = new TCanvas("Energy-Correlation", "c24", 0, 0, 800, 600);
		g24->Draw("AP");
		g24->SetTitle(";Energy(MeV);Correlation");

		TCanvas *c31 = new TCanvas("Baseline-Energy", "c31", 0, 0, 800, 600);
		g31->Draw("AP");
		g31->SetTitle(";Baseline(V);Energy(MeV)");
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
		// g42->SetTitle(";Energy(MeV);Amp_filterfit");

		// TCanvas *c51 = new TCanvas("Time-Energy", "c51", 0, 0, 800, 600);
		// g51->Draw("AP");
		// g51->SetTitle(";Time(min);Energy(MeV)");

		TCanvas *c52 = new TCanvas("DecayTime-RiseTime", "c52", 0, 0, 800, 600);
		g52->Draw("AP");
		g52->SetTitle(";DecayTime(ms);RiseTime(ms)");	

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
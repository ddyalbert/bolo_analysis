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

void energy_hist(){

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
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_CS_1116/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_WTh_CS_1115/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/Background_CS/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_ustcBox_1118/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_OS_1123/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_1101/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN19/Background_biasCorr_0412/data/"; 	

	TFile *f1 = new TFile(folderName + "TriggerEvent.root","READ");
	TTree *T1 = (TTree*) f1->Get("tree1");

	// Set branch addresses and branch pointers -------------------------------------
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

	// 从文件读取刻度系数写入变量 -----------------------------------------------------
	std::string dummy;
	double pp[] = {0., 1.};
	std::ifstream calibFile(folderName + "../calib_coeff.txt");
	if(!calibFile.is_open()){
		std::cout << "Cannot open calibration file!" << std::endl;
		return;
	}
	calibFile >> dummy >> pp[0];
	calibFile >> dummy >> pp[1];
	calibFile.close();

	// 绘图 ----------------------------------------------------------------------------
	TH1D *hamp1 = new TH1D("hamp1","Calibration;Energy(MeV);Counts",200,0,3);

	TGraph *g1 = new TGraph();
	TGraph *g2 = new TGraph();
	TGraph *g3 = new TGraph();
	TGraph *g4 = new TGraph();
	TGraph *g5 = new TGraph();
	TGraph *g6 = new TGraph();
	TGraph *g7 = new TGraph();
	TGraph *g8 = new TGraph();
	TGraph *g9 = new TGraph();

	// cut conditions ---------------------------------------------------------------------
	int RT_min = 10, RT_max = 18;
	int DT_min = 16, DT_max = 30;
	double Chi2_max = 0.68;
	double ff_min = 0 , ff_max = 100;

	// int RT_min = 0, RT_max = 100;
	// int DT_min = 0, DT_max = 100;
	// double Chi2_max = 100;
	// double ff_min = 0 , ff_max = 100;

	std::ofstream cut_out(folderName + "../cut_condition.txt", std::ios::trunc);
	cut_out << "RT_min= " << RT_min << std::endl;
	cut_out << "RT_max=	" << RT_max << std::endl;
	cut_out << "DT_min=	" << DT_min << std::endl;
	cut_out << "DT_max=	" << DT_max << std::endl;
	cut_out << "Chi2_max= " << Chi2_max << std::endl;
	cut_out << "ff_min=	" << ff_min << std::endl;
	cut_out << "ff_max=	" << ff_max << std::endl;
	cut_out.close();


	int k = 0;
	int n = T1->GetEntries();
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);

		if(Amp_raw < 0 || Amp_filtered < 0 || amp_filterfit < 0 || amp_rawfit < 0) continue;
		if(RiseTime <= 0 || DecayTime <= 0) continue;

		// if(RiseTime < 15 || RiseTime >= 30)continue;
		// if(DecayTime < 40 || DecayTime >= 60)continue;
		// if(Amp_raw < 3.5E4) continue;
		if(Amp_filtered < 1000) continue;	

		// if(Chi2filtered > 0.68)continue;
		// if(amp_filterfit > 1.4) continue;
		// if(Amp_raw > 0.7819 * Amp_filtered + 27617) continue;

		if(RiseTime < RT_min || RiseTime >= RT_max)continue;
		if(DecayTime < DT_min || DecayTime >= DT_max)continue;	
		if(Chi2filtered > Chi2_max)continue;
		// if(amp_filterfit < ff_min || amp_filterfit > ff_max) continue;

		double amp = amp_filterfit * Amp_filtered;
		double E = pp[0] + pp[1] * amp;

		double Baseline_V = 5/pow(2,22) * Baseline - 10;
		double Time = MaxPos/5000.0/60;

		hamp1->Fill(E);

		// outfile << MaxPos << " " << Amp_raw << " " << Amp_filtered << " " << E << std::endl;


		g1->SetPoint(k, Time, Baseline_V);
		g2->SetPoint(k, E, RiseTime);
		g3->SetPoint(k, E, DecayTime);
		g4->SetPoint(k, E, Chi2filtered);

		g5->SetPoint(k, Baseline_V,E);
		// g6->SetPoint(k, Baseline_V, RiseTime);
		// g7->SetPoint(k, Baseline_V, DecayTime);

		g8->SetPoint(k, Amp_filtered, Amp_raw);
		g9->SetPoint(k, E, amp_filterfit);
		
		k++;
	}

	TCanvas *ch1 = new TCanvas("ch1", "", 0, 0, 1000, 600);
	// ch1->SetLogy();
    hamp1->Draw("SAME");    
	hamp1->SetLineColor(kBlue);

	TCanvas *c1 = new TCanvas("c1", "c1", 0, 0, 800, 600);
	g1->Draw("AP");
	g1->SetTitle(";Time(min);Baseline(V)");
	TCanvas *c2 = new TCanvas("c2", "c2", 0, 0, 800, 600);
	g2->Draw("AP");
	g2->SetTitle(";Energy(MeV);RiseTime");
	TCanvas *c3 = new TCanvas("c3", "c3", 0, 0, 800, 600);
	g3->Draw("AP");
	g3->SetTitle(";Energy(MeV);DecayTime");
	TCanvas *c4 = new TCanvas("c4", "c4", 0, 0, 800, 600);
	g4->Draw("AP");
	g4->SetTitle(";Energy(MeV);Chi2");

	TCanvas *c5 = new TCanvas("c5", "c5", 0, 0, 800, 600);
	g5->Draw("AP");
	g5->SetTitle(";Baseline(V);Energy(MeV)");
	// TCanvas *c6 = new TCanvas("c6", "c6", 0, 0, 800, 600);	
	// g6->Draw("AP");
	// g6->SetTitle(";Baseline(V);RiseTime");
	// TCanvas *c7 = new TCanvas("c7", "c7", 0, 0, 800, 600);
	// g7->Draw("AP");
	// g7->SetTitle(";Baseline(V);DecayTime");
	


	TCanvas *c8 = new TCanvas("c8", "c8", 0, 0, 800, 600);
	g8->Draw("AP");
	g8->SetTitle(";Amp_filtered(ADC);Amp_raw(ADC)");

	// TF1 *ff1 = new TF1("ff1","[0] + x * [1]",0,1E7);
	// g8->Fit(ff1,"R");


	TCanvas *c9 = new TCanvas("c9", "c9", 0, 0, 800, 600);
	g9->Draw("AP");
	g9->SetTitle(";Energy(MeV);Amp_filterfit(ADC)");




	
}


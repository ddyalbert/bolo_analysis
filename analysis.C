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
#include "TLegend.h"
#include "fitFunc.h"

using namespace TMath;

void analysis(){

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
	
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_CS_1116/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_WTh_CS_1115/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/Background_CS/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_ustcBox_1118/data/"; 
	TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/"; 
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
    calibFile >> dummy >> pp[0];
    calibFile >> dummy >> pp[1];
    calibFile.close();

    double kk = 0.0 , aa = 1/pp[1]; double Ef = 1.0;

	std::ifstream stabFile(folderName + "../stablize_coeff.txt");
    if(stabFile.is_open()){
        stabFile >> dummy >> kk;
        stabFile >> dummy >> aa;
        stabFile >> dummy >> Ef;
        stabFile.close();
    }



	// cut conditions ---------------------------------------------------------------------
	int RT_min = 0, RT_max = 100;
	int DT_min = 0, DT_max = 100;
	double Chi2_max = 100;
	double ff_min = 0, ff_max = 100;

    std::ifstream cutFile(folderName + "../cut_condition.txt");
    if(!cutFile.is_open()){
        std::cout << "Cannot open cut_condition.txt file!" << std::endl;
    }else{
        cutFile >> dummy >> RT_min;
        cutFile >> dummy >> RT_max;
        cutFile >> dummy >> DT_min;
        cutFile >> dummy >> DT_max;	
        cutFile >> dummy >> Chi2_max;
        cutFile >> dummy >> ff_min;
        cutFile >> dummy >> ff_max;
        cutFile.close();
    }
    
	
    // 绘图 ----------------------------------------------------------------------------
	TH1D *hamp1 = new TH1D("hamp1","C1;Energy(MeV);Counts",200,0,10);
    TH1D *hamp2 = new TH1D("hamp2","C2;Energy(MeV);Counts",200,0,8);

	TGraph *g1 = new TGraph();
	TGraph *g21 = new TGraph();
	TGraph *g22 = new TGraph();
	TGraph *g23 = new TGraph();
	TGraph *g31 = new TGraph();
	TGraph *g32 = new TGraph();
	TGraph *g33 = new TGraph();
	TGraph *g41 = new TGraph();
	TGraph *g42 = new TGraph();
	TGraph *g51 = new TGraph();
	TGraph *g52 = new TGraph();

    std::ofstream outfile("./temp/maxpos.txt", std::ios::trunc);

	int k = 0;
	int n = T1->GetEntries();
	int Time = 0;
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);

		if(Amp_raw < 0 || Amp_filtered < 0 || amp_filterfit < 0 || amp_rawfit < 0) continue;
		if(RiseTime <= 0 || DecayTime <= 0) continue;
		
		// if(RiseTime < RT_min || RiseTime >= RT_max)continue;
		// if(DecayTime < DT_min || DecayTime >= DT_max)continue;	


		// if(Chi2filtered > Chi2_max)continue;
        // if(amp_filterfit < ff_min || amp_filterfit > ff_max) continue;

		// if(RiseTime  < 10 || RiseTime  >= 25)continue;
		// if(DecayTime < 40 || DecayTime >= 60)continue;	

		// if(Chi2filtered > 0.9)continue;
		// if(amp_filterfit < 1.6) continue;
        // if(Amp_raw > 3E6) continue;
        // if(Amp_filtered < 12500 && Amp_raw < 33000) continue;

        // if(Amp_raw/Amp_filtered < 1.2) continue;

		if(Time < MaxPos) Time = MaxPos;

		double amp = amp_filterfit * Amp_filtered;
        double Es = amp * Ef / (kk * Baseline + aa);
        double E = pp[0] + pp[1] * amp;

		// if(E < 1) continue;

		double Baseline_V = 5/pow(2,22) * Baseline - 10;
		double Time = MaxPos/5000.0/60;

		// outfile << MaxPos << " " << Amp_raw << " " << Amp_filtered << " " << Es << std::endl;

		hamp1->Fill(E);
        hamp2->Fill(Es);


		g1->SetPoint(k, Time, Baseline_V);

		g21->SetPoint(k, E, RiseTime);
		g22->SetPoint(k, E, DecayTime);
		g23->SetPoint(k, E, Chi2filtered);

		g31->SetPoint(k, Baseline_V,E);
		// g32->SetPoint(k, Baseline_V, RiseTime);
		// g33->SetPoint(k, Baseline_V, DecayTime);

		g41->SetPoint(k, Amp_filtered, Amp_raw);
		g42->SetPoint(k, E, amp_filterfit);

        g51->SetPoint(k, Time, Es);
        g52->SetPoint(k, DecayTime, RiseTime);

		
		k++;
	}

	std::cout << "采样时间: " << Time/5000.0/3600. << "h" << std::endl;
	outfile.close();

	TCanvas *ch1 = new TCanvas("ch1", "", 0, 0, 1000, 600);
	ch1->SetLogy();
    hamp1->Draw("SAME");    
	hamp1->SetLineColor(kBlue);

    // hamp2->SetLineColor(kRed);
	// hamp2->SetLineStyle(2);
	// hamp2->SetLineWidth(2);
    // hamp2->Draw("SAME HIST");

    // TLegend *leg = new TLegend(0.60,0.70,0.88,0.88);
    // leg->SetBorderSize(0);
    // leg->SetFillStyle(0);
    // leg->AddEntry(hamp1, "Before Stablize", "l");
    // leg->AddEntry(hamp2, " After Stablize", "l");
    // leg->Draw();

    // ch1->Update();

	TCanvas *c1 = new TCanvas("c1", "c1", 0, 0, 800, 600);
	g1->Draw("AP");
	g1->SetTitle(";Time(min);Baseline(V)");

	TCanvas *c21 = new TCanvas("c21", "c21", 0, 0, 800, 600);
	g21->Draw("AP");
	g21->SetTitle(";Energy(MeV);RiseTime");
	TCanvas *c22 = new TCanvas("c22", "c22", 0, 0, 800, 600);
	g22->Draw("AP");
	g22->SetTitle(";Energy(MeV);DecayTime");
	TCanvas *c23 = new TCanvas("c23", "c23", 0, 0, 800, 600);
	g23->Draw("AP");
	g23->SetTitle(";Energy(MeV);Chi2");

	TCanvas *c31 = new TCanvas("c31", "c31", 0, 0, 800, 600);
	g31->Draw("AP");
	g31->SetTitle(";Baseline(V);Energy(MeV)");
	// TCanvas *c32 = new TCanvas("c32", "c32", 0, 0, 800, 600);
	// g32->Draw("AP");
	// g32->SetTitle(";Baseline(V);RiseTime");
	// TCanvas *c33 = new TCanvas("c33", "c33", 0, 0, 800, 600);
	// g33->Draw("AP");
	// g33->SetTitle(";Baseline(V);DecayTime");

	TCanvas *c41 = new TCanvas("c41", "c41", 0, 0, 800, 600);
	g41->Draw("AP");
	g41->SetTitle(";Amp_filtered(ADC);Amp_raw(ADC)");
	TCanvas *c42 = new TCanvas("c42", "c42", 0, 0, 800, 600);
	g42->Draw("AP");
	g42->SetTitle(";Energy(MeV);Amp_filtered(ADC)");

	// TCanvas *c51 = new TCanvas("c51", "c51", 0, 0, 800, 600);
	// g51->Draw("AP");
	// g51->SetTitle(";Time(min);Energy(MeV)");

	// TCanvas *c52 = new TCanvas("c52", "c52", 0, 0, 800, 600);
	// g52->Draw("AP");
	// g52->SetTitle(";DecayTime;RiseTime");





	
}


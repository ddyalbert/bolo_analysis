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
#include "TParameter.h"

#include "myMacros.h"

// 第一步执行，用于绘制ADC直方图，并且初步肉眼定义一个刻度系数pp
// 如果实在没有参考峰，请更改pp, 将感兴趣的ADC范围缩放到[0,8]

void ADC_hist(){

	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/fHuL_WTh_CS/light/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_OS_1123/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_CS_1116/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/Background_OS/data/"; 
	TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1202_4days/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_1103/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN19/Na22_30h_0317/data/"; 

	READ_RAW_TREE

	// 绘图 ----------------------------------------------------------------------------
	TGraph *g1 = new TGraph();
	TGraph *g2 = new TGraph();
	TGraph *g3 = new TGraph();
	TGraph *g4 = new TGraph();
	TGraph *g5 = new TGraph();
 
	TH1D *hamp1 = new TH1D("hamp1","Amplitude;ADC;Counts",250,0, 6E6);



	int n = T1->GetEntries();
	Double_t time = 0;
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);

		if(Amp_raw < 0 || Amp_filtered < 0 || amp_filterfit < 0 || amp_rawfit < 0) continue;
		if(RiseTime <= 0 || DecayTime <= 0) continue;

		// if(RiseTime < 10 || RiseTime >= 35)continue;
		// if(DecayTime < 100 || DecayTime >= 220)continue;
		// if(Chi2filtered > 0.4) continue;
		
		double amp = amp_filterfit * Amp_filtered;

		g1->AddPoint(amp, correlation);
		g2->AddPoint(amp, Chi2filtered);
		g3->AddPoint(amp, RiseTime);
		g4->AddPoint(amp, DecayTime);
		g5->AddPoint(amp, Amp_raw);

		hamp1->Fill(amp);
		if(time < MaxPos) time = MaxPos;
	}

	TFile *paraFile = new TFile(folderName + "../parametes.root", "RECREATE");

	Int_t sampling = 2000;
	time = time/sampling/3600;
	Double_t pp = 2.03706E-6; // energy_byEyes = pp * ADC

	TParameter<Double_t> pp_para("preCalibCoff", pp);
	TParameter<Double_t> time_para("dataLength(h)", time);
	TParameter<Int_t> sampling_para("sampling", sampling);
	pp_para.Write();
	time_para.Write();
	sampling_para.Write();
	paraFile->Close();

	std::cout << "time = " << time << std::endl;

    TCanvas *ch1 = new TCanvas("ch1", "", 0, 0, 1000, 600);
	ch1->SetLogy();
    hamp1->Draw("HIST");

	TCanvas *c1 = new TCanvas("c1", "c1", 0, 0, 800, 600);
	g1->Draw("AP");
	g1->SetTitle(";Amplitude(ADC);Correlation");
	TCanvas *c2 = new TCanvas("c2", "c2", 0, 0, 800, 600);
	g2->Draw("AP");
	g2->SetTitle(";Amplitude(ADC);Chi2");
	TCanvas *c3 = new TCanvas("c3", "c3", 0, 0, 800, 600);
	g3->Draw("AP");
	g3->SetTitle(";Amplitude(ADc);RiseTime");
	TCanvas *c4 = new TCanvas("c4", "c4", 0, 0, 800, 600);
	g4->Draw("AP");
	g4->SetTitle(";Amplitude(ADC);DecayTime");	
	TCanvas *c5 = new TCanvas("c5", "c5", 0, 0, 800, 600);
	g5->Draw("AP");
	g5->SetTitle(";Amp(ADC);Amp_raw(ADC)");	

}

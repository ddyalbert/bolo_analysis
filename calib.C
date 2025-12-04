#include <fstream>
#include <iostream>
#include <sstream>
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

#include "fitFunc.h"
#include "singleData.h"
#include "settingMacros.h"


using namespace TMath;

double pp[3] = {0.,1.,0.}; 

void fitCalib();

void calib(bool isWriteTree = false){

	fitCalib();

	TString folderName = MYFOLDERNAME;
	TH1D *hamp1 = new TH1D("hamp",";Energy(MeV);Counts",2000,0,8);
	singleData(folderName, hamp1, pp, isWriteTree);

	TFile *fout = new TFile("./RootFile/temp.root","RECREATE");
	// hamp1->Write();
	fout->Close();

	TCanvas *ch1 = new TCanvas("ch1", "", 0, 0, 1500, 800);
	// ch1->SetLogy();
    hamp1->Draw("SAME");    
	hamp1->SetLineColor(kBlue);

}


void fitCalib(){
	TGraph *g1 = new TGraph();

	// g1->AddPoint(0.2569, 0.238632);
	// g1->AddPoint(0.3478, 0.338320);
	// g1->AddPoint(0.5503, 0.510770);
	// g1->AddPoint(0.6365, 0.583191);
	// g1->AddPoint(0.9955, 0.911204);
	// g1->AddPoint(1.0448, 0.968971);

	// 1121 -----------------------------------------
	// g1->AddPoint(0.253, 0.238632);
	// g1->AddPoint(0.549, 0.510770);
	// g1->AddPoint(0.627, 0.583191);
	// g1->AddPoint(0.989, 0.911204);
	// g1->AddPoint(0.787, 0.727330);
	// g1->AddPoint(2.792, 2.614533);

	// ----------------------------------------------

	g1->AddPoint(0.2616, 0.238632);
	// g1->AddPoint(0.3478, 0.338320);
	g1->AddPoint(0.5616, 0.511);
	g1->AddPoint(0.6416, 0.583191);
	g1->AddPoint(0.8017, 0.727330);
	g1->AddPoint(1.0033, 0.911204);
	g1->AddPoint(1.0656, 0.968971);
	g1->AddPoint(2.7916, 2.614533);


	// g1->AddPoint(0.488, 0.511);
	// g1->AddPoint(1.409, 1.460820);
	// g1->AddPoint(2.526, 2.614533);



	TCanvas *c2 = new TCanvas("c2", "", 0, 0, 800, 600);
	g1->SetTitle("Calibration;\\text{ADC}/10^6;Energy (MeV)"); 
	g1->Draw("AP");
	g1->SetMarkerStyle(20);
	g1->SetMarkerSize(1);

	TF1 *califunc = new TF1("califunc", "[1] * x + [2] * x * x", 0.05, 3);
	g1->Fit(califunc, "R");

	for (int i = 0; i < 3; i++){
		pp[i] = califunc->GetParameter(i);
	}


}


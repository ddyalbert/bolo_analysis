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


using namespace TMath;

double pp[3] = {0.,1.,0.}; 

void fitCalib();
void fitPeak(double peakPos,  double r1, double r2, int nbins, double (*fun)(double*,double*) = lineGaus );
TH1D* createHamp(double r1, double r2, int nbin);
void getEs(double E0);



void calib(){

	// TH1D *hamp2 = createHamp(0,3,450);
	fitCalib();
	TH1D *hamp1 = createHamp(0,8,2000);

	// TFile *fout = new TFile("./RootFile/RUN33_WTh_CS_WP_ustcBox_1121.root","RECREATE");
	// hamp1->Write();
	// fout->Close();

	TCanvas *ch1 = new TCanvas("ch1", "", 0, 0, 1500, 800);
	ch1->SetLogy();
    hamp1->Draw("SAME");    
	hamp1->SetLineColor(kBlue);


	// ---------------------------------------------------------------

	fitPeak(5.407, 5.205, 5.23, 50);
	// fitPeak(0.510, 0.500, 0.52, 20 );
	// fitPeak(0.583, 0.576, 0.586, 10 );
	// fitPeak(0.911, 0.9, 0.93, 10 );

	// fitPeak(2.62, 2.61, 2.63, 20, normalGaus);


	// fitPeak(0.968, 0.970, 0.980, 20);
	// fitPeak(0.238, 0.242, 0.250, 20 );

}

TH1D* createHamp(double r1, double r2, int nbin){

	TH1D *hamp = new TH1D("hamp",";Energy(MeV);Counts",nbin,r1,r2);
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/fHuL_WTh_CS/light/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_OS_1123/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_CS_1116/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/Background_OS/data/"; 
	TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1202_4days/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_1103/data/"; 
	// TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN19/Na22_30h_0317/data/"; 

	singleData(folderName, hamp, pp);
	return hamp;
}


void fitPeak(double peakPos, double r1, double r2, int nbins, double (*fun)(double*,double*) = lineGaus){


	std::ostringstream oss;
	oss << peakPos * 1E3 << " keV Peak Fit";

	TCanvas *cc = new TCanvas(oss.str().c_str(), "", 0, 0, 800, 600);
	TH1D* htemp = createHamp(r1,r2,nbins);
	htemp->SetTitle(oss.str().c_str());

	htemp->Draw();

	TF1 *func = new TF1(oss.str().c_str(), fun, r1 , r2,  5 );
	func->SetParameters( 0, 0 , peakPos , 0.01 , 100);
	htemp->Fit(func,"R+");

}






void fitCalib(){


	TGraph *g1 = new TGraph();

	

	// g1->AddPoint(0.2569, 0.238632);
	// g1->AddPoint(0.3478, 0.338320);
	// g1->AddPoint(0.5503, 0.510770);
	// g1->AddPoint(0.6365, 0.583191);
	// g1->AddPoint(0.9955, 0.911204);
	// g1->AddPoint(1.0448, 0.968971);


	// g1->AddPoint(0.253, 0.238632);
	// g1->AddPoint(0.549, 0.510770);
	// g1->AddPoint(0.627, 0.583191);
	// g1->AddPoint(0.989, 0.911204);
	// g1->AddPoint(0.787, 0.727330);
	// g1->AddPoint(2.792, 2.614533);

	// g1->AddPoint(0.253, 0.238632);
	// g1->AddPoint(0.3478, 0.338320);
	g1->AddPoint(0.56188, 0.511);
	g1->AddPoint(0.641795, 0.583191);
	g1->AddPoint(0.989, 0.911204);
	// g1->AddPoint(1.596, 1.460820);
	// g1->AddPoint(0.787, 0.727330);
	g1->AddPoint(2.79132, 2.614533);


	// g1->AddPoint(0.488, 0.511);
	// g1->AddPoint(1.409, 1.460820);
	// g1->AddPoint(2.526, 2.614533);



	TCanvas *c2 = new TCanvas("c2", "", 0, 0, 800, 600);
	g1->SetTitle("Calibration;\\text{ADC}/10^6;Energy (MeV)"); 
	g1->Draw("AP");
	g1->SetMarkerStyle(20);
	g1->SetMarkerSize(1);

	TF1 *califunc = new TF1("califunc", "[1] * x + [2] * x * x", 0.2, 3);
	g1->Fit(califunc, "R");

	for (int i = 0; i < 3; i++){
		pp[i] = califunc->GetParameter(i);
	}

	

}

void getEs(double E0){
	double a = pp[2], b = pp[1], c = pp[0] - E0;
	double delta = sqrt(b*b - 4*a*c);
	std::cout << "Es = " << (delta - b)/2/a << " MeV; E = " << E0 << " MeV" << std::endl;
}



// ===================================================================
// TF1 *func = new TF1("0511", expGaus, 0.45, 0.55, 5);
// func->SetParameters(5, 5e3, 0.5 , 0.1, 1e2);
// hamp1->Fit(func,"R+");
// ADC_cali[0] = func->GetParameter(2) / para[0] - para[1];

// TF1 *myfit2 = new TF1("1274", expGaus, 1.23, 1.32, 5);
// myfit2->SetParameters(3, 5e3, 1.27 , 1e-2, 250);
// hamp1->Fit(myfit2,"R+");
// ADC_cali[1] = myfit2->GetParameter(2) / para[0] - para[1];

// TF1 *myfit3 = new TF1("1460", expGaus, 1.4, 1.5, 5);
// myfit3->SetParameters(1, 1.e4, 1.460, 1e-2, 10);
// hamp1->Fit(myfit3,"R+");
// ADC_cali[2] = myfit3->GetParameter(2) / para[0] - para[1];

// TF1 *myfit4 = new TF1("2615", expGaus, 2.55, 2.65, 5);
// myfit4->SetParameters(1, 1.e4, 2.615, 1e-2,5);
// hamp1->Fit(myfit4,"R+");
// ADC_cali[3] = myfit4->GetParameter(2) / para[0] - para[1];

// 	TF1 *func = new TF1("alpha", expGaus, 11170,11300, 5);
// 	func->SetParameters(100, 0 , 11328 , 1000 , 0);
// 	hamp1->Fit(func,"R+");

// ---------------------------------------------------------

// std::ofstream outFile("./CloseHist.txt");
// if(outFile.is_open()) {
//     for (int i = 1; i <= hamp1->GetNbinsX(); ++i) {
//         double binCenter = hamp1->GetBinCenter(i);
//         double binContent = hamp1->GetBinContent(i);
//         outFile << binCenter << " " << binContent << std::endl;
//     }
//     outFile.close();
// } else {
//     std::cerr << "无法打开文件用于写入直方图数据" << std::endl;
// }
#include <fstream>
#include <iostream>
#include <sstream>
#include <TStyle.h>
#include <string>

#include "TCanvas.h"
#include "TF1.h"
#include "TH1.h"
#include "TFile.h"
#include "TMath.h"

#include "fitFunc.h"
#include "singleData.h"
#include "settingMacros.h"

TH1D* createHamp(double r1, double r2, int nbin);
void singlePeak(double peakPos,  double r1, double r2, int nbins, double (*fun)(double*,double*) = lineGaus );


void fitPeak(){

	// singlePeak(5.407, 5.39, 5.42, 50);

	// singlePeak(0.510, 0.550, 0.57, 10 );
	// singlePeak(0.583, 0.576, 0.586, 10 );
	// singlePeak(0.911, 0.9, 0.93, 10 );

	// singlePeak(2.62, 2.61, 2.63, 20, normalGaus);


	// singlePeak(0.968, 0.970, 0.980, 20);
	// singlePeak(0.238, 0.242, 0.250, 20 );


}

TH1D* createHamp(double r1, double r2, int nbin){
	TH1D *hamp = new TH1D("hamp",";Energy(MeV);Counts",nbin,r1,r2);
	TString folderName = MYFOLDERNAME; 
	singleData(folderName, hamp);
	return hamp;
}


void singlePeak(double peakPos, double r1, double r2, int nbins, double (*fun)(double*,double*) = lineGaus){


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
#include <TStyle.h>

#include "TCanvas.h"
#include "TF1.h"
#include "TH1.h"
#include "TFile.h"
#include "TGraph.h"
#include "TGraphErrors.h"


void calibLine(){

	TGraphErrors *g1 = new TGraphErrors();
	// TGraph *g1 = new TGraph();


	// g1->AddPoint(0.2569, 0.238632);
	// g1->AddPoint(0.3478, 0.338320);
	// g1->AddPoint(0.5503, 0.510770);
	// g1->AddPoint(0.6365, 0.583191);
	// g1->AddPoint(0.9955, 0.911204);
	// g1->AddPoint(1.0448, 0.968971);

	// 1121 -----------------------------------------
	g1->SetPoint(0, 0, 0);  				// g1->SetPointError(0, 0.01, 0.00021);
	g1->SetPoint(1, 0.253634, 0.238632);	// g1->SetPointError(1, 0.01, 0.000493567);
	g1->SetPoint(2, 0.548976, 0.510770);	// g1->SetPointError(2, 0.01, 0.00031727);
	g1->SetPoint(3, 0.628214, 0.583191);	// g1->SetPointError(3, 0.01, 0.000419824 );
	g1->SetPoint(4, 0.785707, 0.727330);	// g1->SetPointError(4, 0.01, 0.0015213);
	g1->SetPoint(5, 0.990553, 0.911204);	// g1->SetPointError(5, 0.01, 0.000780485);
	g1->SetPoint(7, 1.053, 0.9689);
	g1->SetPoint(6, 2.794, 2.614533);		// g1->SetPointError(6, 0.01, 0.00107089);
	// g1->SetPoint(7, 1.735, 1.620);

	g1->SetPointError(0,0,0.01);
	g1->SetPointError(1,0,0.01);
	g1->SetPointError(2,0,0.01);
	g1->SetPointError(3,0,0.01);
	g1->SetPointError(4,0,0.01);
	g1->SetPointError(5,0,0.01);
	g1->SetPointError(6,0,0.01);
	g1->SetPointError(7,0,0.01);



	// 4day
	// g1->SetPoint(0, 0, 0);  				g1->SetPointError(0, 0.01, 0.00021);
	// g1->SetPoint(1, 0.260111, 0.238632);	g1->SetPointError(1, 0.01, 0.000271602);
	// g1->SetPoint(2, 0.549, 0.510770);		g1->SetPointError(2, 0.01, 0.000270156);
	// g1->SetPoint(3, 0.639974, 0.583191);	g1->SetPointError(3, 0.01, 0.000365121);
	// g1->SetPoint(5, 0.799206, 0.727330);	g1->SetPointError(5, 0.01, 0.00036863);
	// g1->SetPoint(4, 1.00146, 0.911204);		g1->SetPointError(4, 0.01, 0.000308628);
	// g1->SetPoint(6, 2.79627, 2.614533);		g1->SetPointError(6, 0.01, 0.00107089);
	// g1->SetPoint(7, 1.06382, 0.9689);		g1->SetPointError(7, 0.01, 0.000648072);
	// g1->SetPoint(8, 1.73912, 1.620);		g1->SetPointError(8, 0.01, 0.000811981);
	// ----------------------------------------------

	// g1->AddPoint(0.2616, 0.238632);
	// // g1->AddPoint(0.3478, 0.338320);
	// g1->AddPoint(0.5616, 0.511);
	// g1->AddPoint(0.6416, 0.583191);
	// g1->AddPoint(0.8017, 0.727330);
	// g1->AddPoint(1.0033, 0.911204);
	// g1->AddPoint(1.0656, 0.968971);
	// g1->AddPoint(2.7916, 2.614533);


	// g1->AddPoint(0.488, 0.511);
	// g1->AddPoint(1.409, 1.460820);
	// g1->AddPoint(2.526, 2.614533);

	gStyle->SetOptFit(1111);

	TCanvas *c2 = new TCanvas("c2", "", 0, 0, 800, 600);
	g1->SetTitle("Calibration;\\text{ADC}/10^6;Energy (MeV)"); 
	g1->Draw("AP");
	g1->SetMarkerStyle(20);
	g1->SetMarkerSize(1);

	TF1 *califunc = new TF1("califunc", "[0] + [1] * x + [2] * x * x", -1, 3);
	califunc->SetParNames("Constant", "Slope", "Quadratic");
	g1->Fit(califunc, "SR+");



}


#include "TF1.h"
#include "TFile.h"
#include "TH1.h"
#include "TCanvas.h"
#include "TGraph.h"
#include "TTree.h"
#include "TVectorD.h"
#include "TH2.h"
#include "TPad.h"
#include "TExec.h"
#include "TList.h"
#include "TObject.h"
#include "TROOT.h"
#include "TLatex.h"

#include "myMacros.h"
#include "fitFunc.h"
#include "InteractFunc.h"


void cut_getI(){

    gROOT->SetStyle("Plain");
	TString folderName = MYFOLDERNAME; 
	READ_CUT_TREE

	TH1D *hist_E = new TH1D("Energy",";Energy(MeV);Counts",50, 5.39, 5.43);

	TH1D *hist_BL_slope = new TH1D("BL_slope",";BL_slope(V/s);Counts",100, -1, 1);
	TH1D *hist_BL_RMS = new TH1D("BL_RMS",";BL_RMS(mV);Counts",100, 0, 10);	

	TGraph *g21 = new TGraph();
	TGraph *g22 = new TGraph();
	TGraph *g23 = new TGraph();
	TGraph *g24 = new TGraph();
	TGraph *g25 = new TGraph();
	TGraph *g26 = new TGraph();


    // 清空 MaxPos 值向量
    gIndex.clear();

    int n = cutTree->GetEntries();
	for(int i = 0;i < n;i ++){
		cutTree->GetEntry(i);
		stablizeTree->GetEntry(i);

		// if(correlation < 0.999) continue;
		// if (E < 5.39 || E > 5.43) continue;
		// if (BL_slope < -0.1 || BL_slope > 0.1) continue;

		hist_E->Fill(E);
		hist_BL_slope->Fill(BL_slope);
		hist_BL_RMS->Fill(BL_RMS);

		g21->AddPoint(E, RT);
		g22->AddPoint(E, DT);
		g23->AddPoint(E, chi2);
		g24->AddPoint(E, correlation);
		g25->AddPoint(E, E_pre);
		g26->AddPoint(E, BL_slope);

        gIndex.push_back(i);
	}

	TCanvas *ch0 = new TCanvas("Energy_hist", "", 0, 0, 1000, 600);
	// ch0->SetLogy();
	hist_E->Draw();

	TF1 *gausFit = new TF1("gausFit", lineGaus, 5.35, 5.43, 5);
	gausFit->SetParameters(0.0, 0.0, 5.407, 0.01, 100 );
	hist_E->Fit(gausFit, "R+");

	TCanvas *ch1 = new TCanvas("BL_slope_hist", "", 0, 0, 900, 600);
	hist_BL_slope->Draw();
	TCanvas *ch2 = new TCanvas("BL_RMS_hist", "", 0, 0, 900, 600);
	hist_BL_RMS->Draw();

	TCanvas *c21 = new TCanvas("Energy-RiseTime", "c21", 0, 0, 800, 600);
    c21->SetEditable(kTRUE);
	g21->Draw("AP");
	g21->SetTitle(";Energy(MeV);RiseTime(ms)");
    TExec *exe = new TExec("exe", "DisplayIndexRightClick(gPad->GetEvent(), gPad->GetEventX(), gPad->GetEventY());");
    exe->Draw();
    
	TCanvas *c22 = new TCanvas("Energy-DecayTime", "c22", 0, 0, 800, 600);
    c22->SetEditable(kTRUE);
	g22->Draw("AP");	
	g22->SetTitle(";Energy(MeV);DecayTime(ms)");
    TExec *exe2 = new TExec("exe2", "DisplayIndexRightClick(gPad->GetEvent(), gPad->GetEventX(), gPad->GetEventY());");
    exe2->Draw();
    
	TCanvas *c23 = new TCanvas("Energy-chi2", "c23", 0, 0, 800, 600);
    c23->SetEditable(kTRUE);
	g23->Draw("AP");	
	g23->SetTitle(";Energy(MeV);chi2");
    TExec *exe3 = new TExec("exe3", "DisplayIndexRightClick(gPad->GetEvent(), gPad->GetEventX(), gPad->GetEventY());");
    exe3->Draw();
    
	TCanvas *c24 = new TCanvas("Energy-correlation", "c24", 0, 0, 800, 600);
    c24->SetEditable(kTRUE);
	g24->Draw("AP");	
	g24->SetTitle(";Energy(MeV);correlation");
    TExec *exe4 = new TExec("exe4", "DisplayIndexRightClick(gPad->GetEvent(), gPad->GetEventX(), gPad->GetEventY());");
    exe4->Draw();
    
	TCanvas *c25 = new TCanvas("Energy-E_pre", "c25", 0, 0, 800, 600);
    c25->SetEditable(kTRUE);
	g25->Draw("AP");	
	g25->SetTitle(";Energy(MeV);Energy_pre(MeV)");
    TExec *exe5 = new TExec("exe5", "DisplayIndexRightClick(gPad->GetEvent(), gPad->GetEventX(), gPad->GetEventY());");
    exe5->Draw();

	TCanvas *c26 = new TCanvas("Energy-BL_slope", "c26", 0, 0, 800, 600);
    c26->SetEditable(kTRUE);
	g26->Draw("AP");	
	g26->SetTitle(";Energy(MeV);BL_slope(V/s)");
    TExec *exe6 = new TExec("exe6", "DisplayIndexRightClick(gPad->GetEvent(), gPad->GetEventX(), gPad->GetEventY());");
    exe6->Draw();




}
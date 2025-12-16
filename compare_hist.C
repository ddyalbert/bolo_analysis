#include <iostream>
#include <fstream>
#include <TCanvas.h>
#include <TGraph.h>
#include <TStyle.h>
#include <TH1D.h>
#include <TLegend.h>
#include "TFile.h"
#include "TTree.h"



void compare_hist() {

    double r1 = 5, r2 = 5.5;
    int nbin = 100;

    TFile *f1 = new TFile("./rootFile/calibration_FDU_nocut(1).root");
    TFile *f2 = new TFile("./rootFile/WTh_CS_WP_ustcBox_1121.root");

    TH1D *hamp1 = new TH1D("hamp1", "hamp1", nbin, r1, r2);
    TH1D *hamp2 = new TH1D("hamp2", "hamp2", nbin, r1, r2);
    
    TTree *tree1 = (TTree*)f1->Get("tree");
    Double_t E1;
    tree1->SetBranchAddress("OF_amplitude", &E1);

    TTree *tree2 = (TTree*)f2->Get("trees/rawTree");
    Double_t E2;
    tree2->SetBranchAddress("V", &E2);

    int n = tree1->GetEntries();
    for (size_t i = 0; i < n; i++)
    {
        tree1->GetEntry(i);
        hamp1->Fill(E1/1000);
    }

    n = tree2->GetEntries();
    for (size_t i = 0; i < n; i++)
    {
        tree2->GetEntry(i);
        hamp2->Fill(E2 * 1.8);
    }

    Double_t max1 = hamp1->GetMaximum();
    Double_t max2 = hamp2->GetMaximum();
    Double_t ymax = TMath::Max(max1, max2);


    TCanvas *c1 = new TCanvas("c1", "Comparison of Histograms", 1200, 700);
    // c1->SetLogy();
    hamp1->Draw("SAME");
    hamp1->SetLineColor(kBlue);
    hamp1->GetYaxis()->SetRangeUser(0, ymax * 1.15);

    hamp2->SetLineColor(kRed);
	hamp2->SetLineStyle(2);
	hamp2->SetLineWidth(2);
    hamp2->Draw("SAME");
    hamp2->GetYaxis()->SetRangeUser(0, ymax * 1.15);


    TLegend *leg = new TLegend(0.60,0.70,0.88,0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->AddEntry(hamp1, "FDU", "l");
    leg->AddEntry(hamp2, "USTC", "l");
    leg->Draw();

    TFile *fout = new TFile("./rootFile/compare_hist.root", "RECREATE");
    hamp1->Write();
    hamp2->Write();
    fout->Close();


    
}

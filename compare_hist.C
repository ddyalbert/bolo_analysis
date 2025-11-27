#include <iostream>
#include <fstream>
#include <TCanvas.h>
#include <TGraph.h>
#include <TStyle.h>
#include <TH1D.h>
#include <TLegend.h>

#include "singleData.h"


void compare_hist() {

    double r1 = 0.0, r2 = 3.0;
    int nbin = 300;

    TH1D *hamp1 = new TH1D("hamp1",";Energy(MeV);Counts",nbin,r1,r2);
    TH1D *hamp2 = new TH1D("hamp2",";Energy(MeV);Counts",nbin,r1,r2);
    TH1D *hampC = new TH1D("hampC","Close/Open Ratio;Energy(MeV);Ratio",nbin,r1,r2);
    
    double t1 = singleData("/mnt/wsl/disk/bolometer/Data/RUN33/Background_OS/data/", hamp1);
    double t2 = singleData("/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/", hamp2);

    t1 = t1/5000/3600;
    t2 = t2/5000/3600;

    double count1 = hamp1->Integral(20,300)/t1/60;
    double count2 = hamp2->Integral(20,300)/t2/60;

    std::cout << "Total Counts in hamp1: " << count1 << std::endl;
    std::cout << "Total Counts in hamp2: " << count2 << std::endl;

    for (int i = 1; i <= hamp1->GetNbinsX(); i++) {

        double y1 = hamp1->GetBinContent(i) / t1;
        double y2 = hamp2->GetBinContent(i) / t2;

        hamp1->SetBinContent(i, y1);
        hamp2->SetBinContent(i, y2);

        if(y1 == 0 || y2 == 0){
            hampC->SetBinContent(i, hampC->GetBinContent(i - 1));
        }else{
            hampC->SetBinContent(i, y2/y1);
        }
        
        

    }


    TCanvas *c1 = new TCanvas("c1", "Comparison of Histograms", 1200, 700);
    c1->SetLogy();

    hamp1->Draw("SAME");
    hamp1->SetLineColor(kBlue);

    hamp2->SetLineColor(kRed);
	hamp2->SetLineStyle(2);
	hamp2->SetLineWidth(2);
    hamp2->Draw("SAME HIST");

    TLegend *leg = new TLegend(0.60,0.70,0.88,0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->AddEntry(hamp1, "Open Shield", "l");
    leg->AddEntry(hamp2, "Close Shield", "l");
    leg->Draw();


    TCanvas *c2 = new TCanvas("c2", "Ratio of Histograms", 1200, 700);
    c2->SetLogy();
    hampC->Draw("HIST");



    
    // double x1, y1, x2, y2;
    // double x[N], yval1[N], yval2[N];
    // int n = 0;
    // while(in1 >> x1 >> y1 && in2 >> x2 >> y2) {
    //     x[n] = x1;
    //     yval1[n] = y1;
    //     yval2[n] = y2;
    //     n++;
    // }
    // in1.close();
    // in2.close();

    // TCanvas* c = new TCanvas("c", "Close/Open Histograms", 1200, 700);
    // TGraph* gr1 = new TGraph(n, x, yval1);
    // TGraph* gr2 = new TGraph(n, x, yval2);

    // c->SetLogy();
    // gr1->SetTitle("Histograms (Close: Blue, Open: Red);Energy (MeV);Counts");
    // gr1->SetLineColor(kBlue);
    // gr1->SetMarkerColor(kBlue);
    // gr1->SetMarkerStyle(20);
    // gr1->SetMarkerSize(0.7);
    // gr1->SetLineWidth(2);
    // gr1->Draw("APL");

    // gr2->SetLineColor(kRed);
    // gr2->SetMarkerColor(kRed);
    // gr2->SetMarkerStyle(21);
    // gr2->SetMarkerSize(0.7);
    // gr2->SetLineWidth(2);
    // gr2->Draw("PL SAME");
}

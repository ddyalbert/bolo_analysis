#include <iostream>
#include <fstream>
#include <TCanvas.h>
#include <TGraph.h>
#include <TStyle.h>


void compare_hist() {
    std::ifstream in1("./CloseHist.txt");
    std::ifstream in2("./OpenHist.txt");
    
    if(!in1.is_open() || !in2.is_open()) {
        std::cerr << "无法打开直方图文件" << std::endl;
        return;
    }

    const int N = 2000; // 最大bin数，够用
    double x1, y1, x2, y2;
    double x[N], yval1[N], yval2[N];
    int n = 0;
    while(in1 >> x1 >> y1 && in2 >> x2 >> y2) {
        x[n] = x1;
        yval1[n] = y1;
        yval2[n] = y2;
        n++;
    }
    in1.close();
    in2.close();

    TCanvas* c = new TCanvas("c", "Close/Open Histograms", 1200, 700);
    TGraph* gr1 = new TGraph(n, x, yval1);
    TGraph* gr2 = new TGraph(n, x, yval2);

    c->SetLogy();
    gr1->SetTitle("Histograms (Close: Blue, Open: Red);Energy (MeV);Counts");
    gr1->SetLineColor(kBlue);
    gr1->SetMarkerColor(kBlue);
    gr1->SetMarkerStyle(20);
    gr1->SetMarkerSize(0.7);
    gr1->SetLineWidth(2);
    gr1->Draw("APL");

    gr2->SetLineColor(kRed);
    gr2->SetMarkerColor(kRed);
    gr2->SetMarkerStyle(21);
    gr2->SetMarkerSize(0.7);
    gr2->SetLineWidth(2);
    gr2->Draw("PL SAME");
}

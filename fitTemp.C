#include "TF1.h"
#include "TGraph.h"
#include "TCanvas.h"
#include "TMath.h"
#include "TStyle.h"
#include <fstream>


using namespace TMath;

Double_t tempfunc1(Double_t* x, Double_t* para);
Double_t tempfunc2(Double_t* x, Double_t* para);

void fitTemp(){

    // TString folderName = "~/disk/bolometer/Data/RUN33/NTD_CS_1116/data/"; 
	// TString folderName = "~/disk/bolometer/Data/RUN33/NTD_WTh_CS_1115/data/"; 
	// TString folderName = "~/disk/bolometer/Data/RUN33/Background_CS/data/"; 
	// TString folderName = "~/disk/bolometer/Data/RUN33/WTh_CS_ustcBox_1118/data/"; 
	TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/fHuL_WTh_CS/light/data/"; 
	// TString folderName = "~/disk/bolometer/Data/RUN33/WTh_CS_1101/data/"; 
	// TString folderName = "~/disk/bolometer/Data/RUN19/Background_biasCorr_0412/data/"; 	

    TGraph *g1 = new TGraph();

    std::ifstream file(folderName + "signaltemplate.txt", std::ios::in);

    int sampling = 5000;
    double vv;
    for (int i = 0; file >> vv; i++)
    {
        g1->SetPoint(i, 1.0 * i / sampling , vv);
    }
    
    file.close();


    TCanvas *c1 = new TCanvas("c1","c1",800,600);
    g1->SetTitle("Signal Template;Time(s);Amplitude");
    g1->SetMarkerStyle(20);
    g1->SetMarkerSize(0.7);
    g1->Draw("AP");

    // TF1 *fit1 = new TF1("fit1", tempfunc1, 0, 1, 5);
    // fit1->SetParameters(1.0, 0.1, 0.01, 0.1 , 0);
    // g1->Fit(fit1, "R");

    // TF1 *fit1 = new TF1("fit1", tempfunc1, 0, 4, 7);
    // fit1->SetParameters(10.0, 0.5, 0.1, 0.01, 0.01, 1 , 0);
    // g1->Fit(fit1, "R");

}

Double_t tempfunc2(Double_t* x, Double_t* para){
    
    // para = {A, td, tr, t0 , v0} 
    // y = A * ( exp(-t/td)  - exp(-t/tr) )
    
    Double_t xx = x[0] - para[3];
    if(xx <= 0) return 0;
    return para[0] * ( exp(-xx/para[1]) -  exp(-xx/para[2]) ) + para[4];


}

Double_t tempfunc1(Double_t* x, Double_t* para){
    
    // para = {A, p , td1, td2, tr, t0 , v0}  7
    // y = A * ( p * exp(-t/td1) + (1-p) * exp(-t/td2)  - exp(-t/tr)  )
    
    Double_t xx = x[0] - para[5];
    if(xx <= 0) return 0;
    return para[0] * ( para[1]*exp(-xx/para[2]) + (1-para[1])*exp(-xx/para[3]) -  exp(-xx/para[4]) ) + para[6];


}














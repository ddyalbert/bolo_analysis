#include<iostream>
#include "TTree.h"
#include "TFile.h"
#include "TString.h"
#include "TMath.h"
#include "TGraph.h"
#include "TCanvas.h"
#include "TH1D.h"
#include "TF1.h"
#include <fstream>
using namespace std;


void heatlight()
{

    Int_t fs = 5000;
    Long64_t    trigpos[2];
    Double_t    rawamp[2];
    Double_t    filamp[2];
    Double_t    baseline[2];
    Double_t    baselineRMS[2];
    Double_t    correlation[2];
    Double_t    tv[2];
    Double_t    tvl[2];
    Double_t    tvr[2];
    Double_t    SI[2];
    Double_t    baseline_slope[2];
    Double_t    fitted_baseline[2];
    Double_t    fitted_rawamp[2];
    Double_t    risetime[2];
    Double_t    decaytime[2];
    Double_t    delayamp[2];
    Double_t    meantime[2];
    Double_t    rawarea[2];
    Double_t    filarea[2];
    Double_t    correlation_narrow[2];
    
	TString pathName = "/mnt/wsl/disk/bolometer/Data/RUN33/fHuL_WTh_CS/heat/data/"; 
    TString fNameH = pathName + "heat2.root";
    TString fNameL = pathName + "light2.root";

    TFile *fH = new TFile(fNameH); TTree *tH = (TTree*)fH->Get("tree1");
    TFile *fL = new TFile(fNameL); TTree *tL = (TTree*)fL->Get("tree1");

    tH->SetBranchAddress("trigpos", &trigpos[0]);                       tL->SetBranchAddress("trigpos", &trigpos[1]);
    tH->SetBranchAddress("rawamp", &rawamp[0]);                         tL->SetBranchAddress("rawamp", &rawamp[1]);
    tH->SetBranchAddress("filamp", &filamp[0]);                         tL->SetBranchAddress("filamp", &filamp[1]);
    tH->SetBranchAddress("baseline", &baseline[0]);                     tL->SetBranchAddress("baseline", &baseline[1]);
    tH->SetBranchAddress("baselineRMS", &baselineRMS[0]);               tL->SetBranchAddress("baselineRMS", &baselineRMS[1]);   
    tH->SetBranchAddress("correlation", &correlation[0]);               tL->SetBranchAddress("correlation", &correlation[1]);   
    tH->SetBranchAddress("tv", &tv[0]);                                 tL->SetBranchAddress("tv", &tv[1]);
    tH->SetBranchAddress("tvl", &tvl[0]);                               tL->SetBranchAddress("tvl", &tvl[1]);
    tH->SetBranchAddress("tvr", &tvr[0]);                               tL->SetBranchAddress("tvr", &tvr[1]);
    tH->SetBranchAddress("SI", &SI[0]);                                 tL->SetBranchAddress("SI", &SI[1]);
    tH->SetBranchAddress("baseline_slope", &baseline_slope[0]);         tL->SetBranchAddress("baseline_slope", &baseline_slope[1]);
    tH->SetBranchAddress("fitted_baseline", &fitted_baseline[0]);       tL->SetBranchAddress("fitted_baseline", &fitted_baseline[1]);
    tH->SetBranchAddress("fitted_rawamp", &fitted_rawamp[0]);           tL->SetBranchAddress("fitted_rawamp", &fitted_rawamp[1]);
    tH->SetBranchAddress("risetime", &risetime[0]);                     tL->SetBranchAddress("risetime", &risetime[1]);
    tH->SetBranchAddress("decaytime", &decaytime[0]);                   tL->SetBranchAddress("decaytime", &decaytime[1]);
    tH->SetBranchAddress("delayamp", &delayamp[0]);                     tL->SetBranchAddress("delayamp", &delayamp[1]);
    tH->SetBranchAddress("meantime", &meantime[0]);                     tL->SetBranchAddress("meantime", &meantime[1]);
    tH->SetBranchAddress("rawarea", &rawarea[0]);                       tL->SetBranchAddress("rawarea", &rawarea[1]);
    tH->SetBranchAddress("filarea", &filarea[0]);                       tL->SetBranchAddress("filarea", &filarea[1]);   
    tH->SetBranchAddress("correlation_narrow", &correlation_narrow[0]); tL->SetBranchAddress("correlation_narrow", &correlation_narrow[1]);

    double kkk = 1.0 , aa = 0.0; double Ef = 1.0;
	std::string dummy;
	std::ifstream stabFile(pathName + "../stablize_coeff.txt");
    if(!stabFile.is_open()){
        std::cerr << "Error: Failed to open stablize_coeff.txt" << std::endl;
    }
	stabFile >> dummy >> kkk;
	stabFile >> dummy >> aa;
	stabFile >> dummy >> Ef;
	stabFile.close();


    TGraph *gr_HL = new TGraph(); gr_HL->SetMarkerColor(kBlue);
    TGraph *gr_LY = new TGraph(); gr_LY->SetMarkerColor(kBlue);

    TGraph *gr[20];
    for(int i=0; i < 20; i++){
        gr[i] = new TGraph();
        gr[i]->SetMarkerStyle(7);
        gr[i]->SetMarkerColor(kBlue);
    }

    TH1D *hamp_Eh = new TH1D("Heat Energy"," ;Heat Energy(MeV);Counts", 500, 0, 8);
    TH1D *hamp_El = new TH1D("Light Energy"," ;light Energy(keV);Counts", 200, 0, 100);
    TH1D *hamp_SI = new TH1D("SI"," ;SI;Counts", 500, 0, 280000);

    TH1D *histo_ly = new TH1D("histo_hly"," ;Light yield (keV/MeV);Counts",140,0,4);
    TH1D *histo_betagamma = new TH1D("histo_betagamma"," ;Light yield (keV/MeV);Counts",200,0,8);
    TH1D *histo_alpha = new TH1D("histo_alpha"," ;Light yield (keV/MeV);Counts",200,0,8);

    Int_t kk = 0;
    Int_t n = tH->GetEntries();
    for(int i=0; i < n; i++){

        // if(risetime[0] <= 0 || decaytime[0] <= 0) continue;
        // if(risetime[1] <= 0 || decaytime[1] <= 0) continue;
        // if(filamp[0] <= 0   || filamp[1] <= 0)    continue;

        tH->GetEntry(i);
        tL->GetEntry(i);
        
        //if(correlation[0] > 300)continue;
        //if(correlation[1] < 0.995)continue;
        //if(correlation_narrow[1] < 0.2)continue;
        //if(filamp[0] > 2.3E5)continue;
        
        kk += 1;  
        if(correlation[0] < 0.998)continue;  // 相关性阈值筛选
        if(correlation[1] < 0.998)continue;  // 相关性阈值筛选

        
		double Eh = filamp[0] * Ef / (kkk * baseline[0] + aa);
        double El = filamp[1]*100.6/1730;
        double LY = El/Eh;
        double time = trigpos[0]*1.0/fs/3600.;
        
        // 填充各种图形数据点
        gr[1] ->AddPoint(time, baseline[1]);            // 时间vs光探测器基线
        gr[2] ->AddPoint(time, baselineRMS[1]);         // 时间vs光探测器基线RMS

        gr[3] ->AddPoint(Eh, correlation[0]);                     // 热探测器滤波幅度vs相关性
        gr[4] ->AddPoint(El, correlation[1]);                     // 光探测器滤波幅度vs相关性
        gr[5] ->AddPoint(Eh, risetime[0]);                        // 热探测器滤波幅度vs上升时间
        gr[6] ->AddPoint(Eh, decaytime[0]);                       // 热探测器滤波幅度vs衰减时间
        gr[7] ->AddPoint(El, risetime[1]);                        // 光探测器滤波幅度vs上升时间
        gr[8] ->AddPoint(El, decaytime[1]);                       // 光探测器滤波幅度vs衰减时间

        gr[9] ->AddPoint(Eh, delayamp[0]);                // 校准幅度vs延迟幅度比
        
        // 填充直方图
        hamp_Eh->Fill(Eh);                 // 热探测器滤波幅度分布
        hamp_El->Fill(El);     // 热探测器原始幅度与基线差值分布
        hamp_SI->Fill(SI[0]);                     // 热探测器形状指数分布
        
        // 填充热-光散点图和光产额图
        gr_HL->AddPoint(Eh, El);            // 热能vs光能
        gr_LY->AddPoint(Eh, El/Eh);         // 热能vs光产额(keV/MeV)
        

        if(correlation[0] < 0.998)continue;  // 相关性阈值筛选
        if(Eh < 1.000)continue;          
        if(Eh < 2.700) histo_betagamma->Fill(El/Eh);  // beta/gamma事件光产额
        if(Eh > 4.000) histo_alpha->Fill(El/Eh);     // alpha事件光产额
    } 
    cout<<"Total number:\t"<< n  <<endl;
    cout<<"Keep number:\t" << kk <<endl;

    TCanvas *ch_Eh = new TCanvas("ch_Eh", "ch_Eh", 0, 0, 800, 600);
    hamp_Eh->Draw("HIST");
    ch_Eh->SetLogy();
    TCanvas *ch_El = new TCanvas("ch_El", "ch_El", 0, 0, 800, 600);
    hamp_El->Draw("HIST");
    ch_El->SetLogy();
    TCanvas *ch_SI = new TCanvas("ch_SI", "ch_SI", 0, 0, 800, 600);
    hamp_SI->Draw("HIST");

    TCanvas *cg1 = new TCanvas("cg1", "cg1", 0, 0, 800, 600);
    gr[1]->Draw("AP");
    gr[1]->SetTitle(";Time(hr);Baseline(ADC)");
    TCanvas *cg2 = new TCanvas("cg2", "cg2", 0, 0, 800, 600);
    gr[2]->Draw("AP");
    gr[2]->SetTitle(";Time(hr);Baseline RMS(ADC)");

    TCanvas *cg3 = new TCanvas("cg3", "cg3", 0, 0, 800, 600);
    gr[3]->Draw("AP");
    gr[3]->SetTitle(";Heat Energy(MeV);Correlation");
    TCanvas *cg4 = new TCanvas("cg4", "cg4", 0, 0, 800, 600);
    gr[4]->Draw("AP");
    gr[4]->SetTitle(";Light Energy(keV);Correlation");
    TCanvas *cg5 = new TCanvas("cg5", "cg5", 0, 0, 800, 600);
    gr[5]->Draw("AP");
    gr[5]->SetTitle(";Heat Energy(MeV);Rise Time");
    TCanvas *cg6 = new TCanvas("cg6", "cg6", 0, 0, 800, 600);
    gr[6]->Draw("AP");
    gr[6]->SetTitle(";Heat Energy(MeV);Decay Time");
    TCanvas *cg7 = new TCanvas("cg7", "cg7", 0, 0, 800, 600);
    gr[7]->Draw("AP");
    gr[7]->SetTitle(";Light Energy(keV);Rise Time");
    TCanvas *cg8 = new TCanvas("cg8", "cg8", 0, 0, 800, 600);
    gr[8]->Draw("AP");
    gr[8]->SetTitle(";Light Energy(keV);Decay Time");
    
    TCanvas *cg9 = new TCanvas("cg9", "cg9", 0, 0, 800, 600);
    gr[9]->Draw("AP");
    gr[9]->SetTitle(";Heat Energy(MeV);Delay Amplitude");



    


    // TCanvas *cg_HL = new TCanvas("cgHL", "cgHL", 0, 0, 800, 600);
    // gr_HL->Draw("AP");
    // gr_HL->GetXaxis()->SetTitle("Heat (keV)");
    // gr_HL->GetYaxis()->SetTitle("Light (keV)");
    // gr_HL->SetMarkerStyle(7);
    // gr_HL->SetMarkerColor(kBlue);

    // TCanvas *cg_LY = new TCanvas("cg_LY", "cg_LY", 0, 0, 800, 600);
    // gr_LY->Draw("AP");
    // gr_LY->GetXaxis()->SetTitle("Heat (keV)");
    // gr_LY->GetYaxis()->SetTitle("Light yield (keV/MeV)");
    // gr_LY->GetXaxis()->SetRangeUser(0,8000);
    // gr_LY->GetYaxis()->SetRangeUser(-1,2);

    // TF1 *fgaus = new TF1("fgaus","gaus(0)+gaus(3)",-0.2,0.6);
    // fgaus->SetParameters(10,0.05,0.01,100,0.2,0.2);

    TCanvas *cg_LYre = new TCanvas("cg_LYre", "cg_LYre", 0, 0, 800, 600);
    histo_alpha->SetLineColor(kRed);
    histo_alpha->Draw("");
    histo_betagamma->SetLineColor(kBlue);
    histo_betagamma->Draw("SAME");

    /*
    histo_ly->Draw();
    histo_ly->Fit("fgaus");
    Double_t paras[6] = {0.0};
    //Double_t paras_err[6] = {0.0};
    //fgaus->GetParErrors(paras_err);
    fgaus->GetParameters(paras);
    Double_t dp = (paras[4]-paras[1])/TMath::Sqrt(paras[2]*paras[2]+paras[5]*paras[5]);
    TPaveText *pt = new TPaveText(.15,.7,0.35,0.9,"TL NDC");
    pt->AddText(Form("DP=%.4f",dp));
    pt->AddText(Form("LY_{#alpha}=%.4f #pm %.4f",paras[1],paras[2]));
    pt->AddText(Form("LY_{#beta/#gamma}=%.4f #pm %.4f",paras[4],paras[5]));

    pt->Draw("same");
    */

}

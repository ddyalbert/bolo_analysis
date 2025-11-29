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

    Double_t    trigpos[2];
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


    TGraph *gr_HL = new TGraph();
    TGraph *gr_LY = new TGraph();
    gr_HL->SetMarkerColor(kBlue);
    gr_LY->SetMarkerColor(kBlue);

    TGraph *gr[20];
    for(int i=0; i < 20; i++){
        gr[i] = new TGraph();
        gr[i]->GetXaxis()->SetTitle("Filtered amp (#muV)");
        gr[i]->SetMarkerStyle(7);
        gr[i]->SetMarkerColor(kBlue);
    }
    gr[0]->SetMarkerColor(kRed);


    
    
    Int_t tmp_pos = 0;
    Int_t Time = 0;
    Float_t new_amp = 0.0;
    Float_t ave_amp = 0.0;
    Float_t ene_h, ene_l = 0.0;

    const Int_t Nbin = 560;
    TH1D *hamp1 = new TH1D("hamp1"," ;Amplitude;Counts", Nbin,0,280000);
    TH1D *hamp2 = new TH1D("hamp2"," ;Amplitude;Counts", Nbin,0,280000);
    TH1D *hamp3 = new TH1D("hamp3"," ;Amplitude;Counts", Nbin,0,280000);

    //TH1D *histo_ly = new TH1D("histo_hly"," ;Light yield (keV/MeV);Counts",140,-0.2,0.5);
    TH1D *histo_ly = new TH1D("histo_hly"," ;Light yield (keV/MeV);Counts",140,-10,10);
    TH1D *histo_betagamma = new TH1D("histo_betagamma"," ;Light yield (keV/MeV);Counts",200,-10,10);
    TH1D *histo_alpha = new TH1D("histo_alpha"," ;Light yield (keV/MeV);Counts",200,-10,10);

    Int_t kk[4] = {0};
    Int_t n = tH->GetEntries();
    for(int i=0; i < n; i++){

          // 获取第i个事件的数据
        tH->GetEntry(i);
        tL->GetEntry(i);
        
        /*
        if(time_h<tmp_pos){
            Time += tmp_pos;
        }
        tmp_pos = time_h;
        */
        
        kk[1] += 1;  // 总事件计数器
        
        // 数据筛选条件
        //if(correlation[0] > 300)continue;
        //if(correlation[1] < 0.995)continue;
        //if(correlation_narrow[1] < 0.2)continue;
        //if(filamp[0] > 2.3E5)continue;
        
        kk[0] += 1;  // 通过筛选条件的事件计数器
        
        // 基于基线值进行幅度校准
        if(baseline[0]<-380000){
            // 当基线小于-380000时使用第一组校准参数
            new_amp = filamp[0]*201681*(1.0/(baseline[0]*-0.0208395+190002));
        }
        else{
            // 否则使用第二组校准参数
            new_amp = filamp[0]*201681*(1.0/(baseline[0]*-0.0188948+191259));
        }
        
        // 使用简化校准公式
        new_amp = filamp[0]*1460/2029.94;
        
        // 填充各种图形数据点
        gr[1]->SetPoint(kk[0], (trigpos[0])/fs/3600., baseline[1]);            // 时间vs光探测器基线
        gr[2]->SetPoint(kk[0], (trigpos[0])/fs/3600., baselineRMS[1]);         // 时间vs光探测器基线RMS
        gr[3]->SetPoint(kk[0], filamp[0], correlation[0]);                     // 热探测器滤波幅度vs相关性
        gr[3]->SetPoint(kk[0], filamp[1], correlation[1]);                     // 光探测器滤波幅度vs相关性
        gr[4]->SetPoint(kk[0], filamp[0], tv[0]);                              // 热探测器滤波幅度vs时值
        gr[5]->SetPoint(kk[0], filamp[0], 1000*tvl[0]);                        // 热探测器滤波幅度vs左时值(放大1000倍)
        gr[6]->SetPoint(kk[0], filamp[0], 1000*tvr[0]);                        // 热探测器滤波幅度vs右时值(放大1000倍)
        gr[7]->SetPoint(kk[0], filamp[0], risetime[0]);                        // 热探测器滤波幅度vs上升时间
        gr[8]->SetPoint(kk[0], filamp[0], decaytime[0]);                       // 热探测器滤波幅度vs衰减时间
        gr[9]->SetPoint(kk[0], new_amp, delayamp[0]/filamp[0]);                // 校准幅度vs延迟幅度比
        gr[10]->SetPoint(kk[0], new_amp, meantime[0]/filamp[0]);               // 校准幅度vs平均时间比
        gr[11]->SetPoint(kk[0], new_amp, rawarea[0]/filamp[0]);                // 校准幅度vs原始面积比
        gr[12]->SetPoint(kk[0], new_amp, filarea[0]/filamp[0]);                // 校准幅度vs滤波面积比
        gr[13]->SetPoint(kk[0], filamp[0], fitted_rawamp[0]);                  // 滤波幅度vs拟合原始幅度
        gr[14]->SetPoint(kk[0], 1000*tvl[0], 1000*tvr[0]);                     // 左时值vs右时值(都放大1000倍)
        gr[15]->SetPoint(kk[0], risetime[0], decaytime[0]);                    // 上升时间vs衰减时间
        gr[16]->SetPoint(kk[0], baseline[0], fitted_baseline[0]);              // 基线vs拟合基线
        gr[17]->SetPoint(kk[0], baseline[0], filamp[0]);                       // 基线vs滤波幅度
        gr[18]->SetPoint(kk[0], new_amp, SI[0]/filamp[0]);                     // 校准幅度vs形状指数比
        gr[19]->SetPoint(kk[0], new_amp, delayamp[0]/filamp[0]);               // 校准幅度vs延迟幅度比(重复?)
        
        // 填充直方图
        hamp1->Fill(filamp[0]);                 // 热探测器滤波幅度分布
        hamp2->Fill(rawamp[0]-baseline[0]);     // 热探测器原始幅度与基线差值分布
        hamp3->Fill(SI[0]);                     // 热探测器形状指数分布
        
        ene_h = new_amp;  // 将校准后的幅度作为热能
        
        // 如果热能小于0则跳过该事件
        if(ene_h < 0)continue;
        
        kk[2] += 1;  // 有效事件计数器
        
        // 计算光能(光探测器数据校准)
        ene_l = filamp[1]*100.6/430.12;
        
        // 填充热-光散点图和光产额图
        gr_HL->SetPoint(kk[2], ene_h, ene_l);                    // 热能vs光能
        gr_LY->SetPoint(kk[2], ene_h, 1000*ene_l/ene_h);         // 热能vs光产额(keV/MeV)
        
        // 进一步筛选条件
        if(correlation[0]<0.994)continue;  // 相关性阈值筛选
        if(ene_h < 1000)continue;          // 热能下限筛选
        if(ene_h < 2700)histo_betagamma->Fill(1000*ene_l/ene_h);  // beta/gamma事件光产额
        if(ene_h > 4000)histo_alpha->Fill(1000*ene_l/ene_h);     // alpha事件光产额
        if (ene_h <5000-20)continue;       // 热能上限筛选
        if (ene_l < 0.2)continue;          // 光能下限筛选
        
        // 累加光探测器幅度用于计算平均值
        ave_amp += filamp[1];
        kk[3]+=1;  // 符合所有条件的事件计数器


    } 
    cout<<"Total number:\t"<<kk[1]<<endl;
    cout<<"Keep number:\t"<<kk[0]<<endl;
    cout<<"Ave amp:\t"<<ave_amp/kk[3]<<endl;



    TCanvas *cg3 = new TCanvas("cg3", "cg3", 0, 0, 800, 600);
    gr[3]->Draw("AP");
    gr[3]->GetYaxis()->SetTitle("Correlation");
    TCanvas *cg1 = new TCanvas("cg1", "cg1", 0, 0, 800, 600);
    gr[1]->Draw("AP");
    gr[1]->GetXaxis()->SetTitle("Time (hour)");
    gr[1]->GetYaxis()->SetTitle("Baseline (#muV)");
    //gr[0]->Draw("P SAME");
    TCanvas *cg2 = new TCanvas("cg2", "cg2", 0, 0, 800, 600);
    gr[2]->Draw("AP");
    gr[2]->GetXaxis()->SetTitle("Time (hour)");
    gr[2]->GetYaxis()->SetTitle("Baseline RMS (#muV)");
    /*
       TCanvas *cg9 = new TCanvas("cg9", "cg9", 0, 0, 800, 600);
       gr[9]->Draw("AP");
       gr[9]->GetYaxis()->SetTitle("Delayed amp (#muV)/Amp");
       TCanvas *cg10 = new TCanvas("cg10", "cg10", 0, 0, 800, 600);
       gr[10]->Draw("AP");
       gr[10]->GetYaxis()->SetTitle("Mean time (s)/Amp");
       TCanvas *cg11 = new TCanvas("cg11", "cg11", 0, 0, 800, 600);
       gr[11]->Draw("AP");
       gr[11]->GetYaxis()->SetTitle("Area raw/Amp");
       TCanvas *cg12 = new TCanvas("cg12", "cg12", 0, 0, 800, 600);
       gr[12]->Draw("AP");
       gr[12]->GetYaxis()->SetTitle("Area filt/Amp");
       TCanvas *cg4 = new TCanvas("cg4", "cg4", 0, 0, 800, 600);
       gr[4]->Draw("AP");
       gr[4]->GetYaxis()->SetTitle("TV");
       TCanvas *cg5 = new TCanvas("cg5", "cg5", 0, 0, 800, 600);
       gr[5]->Draw("AP");
       gr[5]->GetYaxis()->SetTitle("TVL");
       TCanvas *cg6 = new TCanvas("cg6", "cg6", 0, 0, 800, 600);
       gr[6]->Draw("AP");
       gr[6]->GetYaxis()->SetTitle("TVR");
       TCanvas *cg14 = new TCanvas("cg14", "cg14", 0, 0, 800, 600);
       gr[14]->Draw("AP");
       gr[14]->GetXaxis()->SetTitle("TVL");
       gr[14]->GetYaxis()->SetTitle("TVR");
       TCanvas *cg15 = new TCanvas("cg15", "cg15", 0, 0, 800, 600);
       gr[15]->Draw("AP");
    //gr[15]->GetXaxis()->SetTitle("Correlation");
    gr[15]->GetXaxis()->SetTitle("Rise time (s)");
    gr[15]->GetYaxis()->SetTitle("Decay time (s)");
    TCanvas *cg13 = new TCanvas("cg13", "cg13", 0, 0, 800, 600);
    gr[13]->Draw("AP");
    gr[13]->GetYaxis()->SetTitle("#chi{^2} raw");
    TCanvas *cg7 = new TCanvas("cg7", "cg7", 0, 0, 800, 600);
    gr[7]->Draw("AP");
    gr[7]->GetYaxis()->SetTitle("Rise time (s)");
    TCanvas *cg8 = new TCanvas("cg8", "cg8", 0, 0, 800, 600);
    gr[8]->Draw("AP");
    gr[8]->GetYaxis()->SetTitle("Decay time (s)");
    TCanvas *cg16 = new TCanvas("cg16", "cg16", 0, 0, 800, 600);
    gr[16]->Draw("AP");
    gr[16]->GetXaxis()->SetTitle("Baseline (#muV)");
    gr[16]->GetYaxis()->SetTitle("Fitted baseline (#muV)");
    TCanvas *cg17 = new TCanvas("cg17", "cg17", 0, 0, 800, 600);
    gr[17]->Draw("AP");
    gr[17]->GetXaxis()->SetTitle("Baseline (#muV)");
    gr[17]->GetYaxis()->SetTitle("Filtered amp (#muV)");
    TCanvas *cg18 = new TCanvas("cg18", "cg18", 0, 0, 800, 600);
    gr[18]->Draw("AP");
    gr[18]->GetYaxis()->SetTitle("Fitted amp");
    TCanvas *cg19 = new TCanvas("cg19", "cg19", 0, 0, 800, 600);
    gr[19]->Draw("AP");
    gr[19]->GetYaxis()->SetTitle("Delayed amp");
    */
    /*
    */
    /*
       TCanvas *camp1 = new TCanvas("camp1", "", 0, 0, 800, 600);
       hamp1->Draw("HIST");
       hamp1->GetXaxis()->SetTitle("Amplitude (#muV)");
       hamp1->GetYaxis()->SetTitle("Counts");
       hamp2->Draw("SAME");
       */

    TCanvas *cg_HL = new TCanvas("cgHL", "cgHL", 0, 0, 800, 600);
    gr_HL->Draw("AP");
    gr_HL->GetXaxis()->SetTitle("Heat (keV)");
    gr_HL->GetYaxis()->SetTitle("Light (keV)");
    gr_HL->SetMarkerStyle(7);
    gr_HL->SetMarkerColor(kBlue);

    TCanvas *cg_LY = new TCanvas("cg_LY", "cg_LY", 0, 0, 800, 600);
    gr_LY->Draw("AP");
    gr_LY->GetXaxis()->SetTitle("Heat (keV)");
    gr_LY->GetYaxis()->SetTitle("Light yield (keV/MeV)");
    gr_LY->GetXaxis()->SetRangeUser(0,8000);
    //gr_LY->GetYaxis()->SetRangeUser(-1,2);

    TF1 *fgaus = new TF1("fgaus","gaus(0)+gaus(3)",-0.2,0.6);
    fgaus->SetParameters(10,0.05,0.01,100,0.2,0.2);

    TCanvas *cg_LYre = new TCanvas("cg_LYre", "cg_LYre", 0, 0, 800, 600);
    histo_alpha->Draw("");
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

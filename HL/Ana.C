#include <iostream>
#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"
#include "TString.h"
#include "TGraph.h"
#include "TCanvas.h"
#include "TMath.h"

using namespace std;

// 前置分析函数声明，接受输入文件路径作为参数
void PreAna(TString input_file = "");

// 主函数Ana，程序入口点
int Ana() {
    // 调用前置分析函数，传入默认数据文件路径
    PreAna(".//data/light.root");
    return 0;
}

// 前置分析函数实现，执行主要的数据处理和分析工作
void PreAna(TString input_file)
{
    

    Double_t fs = 5000.;
    Double_t vol = 1.0*2*5/(TMath::Power(2,16)-1);


    
    /* 数据分支说明：
          []      "trigpos",       触发位置
          [0]     "rawamp",        原始幅度
          [1]     "filamp",        滤波后幅度
          [2]     "baseline",      基线
          [3]     "baselineRMS",   基线均方根
          [4]     "correlation",   相关性
          [5]     "tv",            总变差
          [6]     "tvl",           左侧总变差
          [7]     "tvr",           右侧总变差
          [8]     "SI",            形状指数
          [9]     "baseline_slope",基线斜率
          [10]    "fitted_baseline",拟合基线
          [11]    "fitted_rawamp", 拟合原始幅度
          [12]    "risetime",      上升时间
          [13]    "decaytime",     衰减时间
          [14]    "delayamp",      延迟幅度
          [15]    "meantime",      平均时间
          [16]    "rawarea",       原始面积
          [17]    "filarea",       滤波后面积
          [18]    "correlation_narrow" 窄相关性
    */
    
    // 清除之前定义的对象（如果有的话）
    gDirectory->Delete("all");
    
    // 定义所有数据分支名称的数组
    std::string branches[] = {"trigpos","rawamp","filamp","baseline","baselineRMS","correlation","tv","tvl","tvr","SI","baseline_slope","fitted_baseline","fitted_rawamp","risetime","decaytime","delayamp","meantime","rawarea","filarea","correlation_narrow"};
    
    // 定义触发位置变量和数据条目数组
    Long64_t first_entry = 0;
    Double_t entries[19] = {0.0};
    const int float_entries = 19;

    // 打开输入文件并获取TTree对象
    TFile *infile = new TFile(input_file);
    TTree *t1 = (TTree*)infile->Get("tree1");
    
    // 设置TTree各分支的地址
    t1->SetBranchAddress(branches[0].c_str(), &first_entry);
    for(int i=0; i < float_entries; i++){
        t1->SetBranchAddress(branches[i+1].c_str(), &entries[i]);
    }

    // 处理文件名，提取不带路径和扩展名的部分
    TString filename = input_file;
    filename.Remove(0,filename.Last('/')+1);
    filename.Remove(filename.Last('.'));

    // 设置直方图参数
    const Int_t Nbin = 3000;  // 直方图bins数量
    
    // 创建三个幅度直方图用于数据分析
    TH1D *hamp1 = new TH1D("hamp1"," ;Amplitude;Counts", Nbin,0,300000);
    TH1D *hamp2 = new TH1D("hamp2"," ;Amplitude;Counts", Nbin,0,300000);
    TH1D *hamp3 = new TH1D("hamp3"," ;Amplitude;Counts", Nbin,0,300000);
    
    // 设置第一个直方图的颜色为红色
    hamp1->SetLineColor(kRed);

    // 创建20个TGraph对象用于绘制各种关系图
    TGraph *gr[20];
    for(int i=0; i < 20; i++){
        gr[i] = new TGraph();
        gr[i]->GetXaxis()->SetTitle("Filtered amp (#muV)");
        gr[i]->SetMarkerStyle(7);
        gr[i]->SetMarkerColor(kBlue);
    }
    // 设置第一个图形的标记颜色为红色
    gr[0]->SetMarkerColor(kRed);

    // 定义计数器数组
    Int_t kgr[10] = {0};
    
    // 获取TTree中的事件总数
    Int_t Num = t1->GetEntries();
    
    // 获取第二个事件的数据（调试用途）
    t1->GetEntry(1);
    cout<<first_entry<<"\t"<<entries[17]<<endl;
    
    // 定义临时变量用于时间计算
    Int_t tmp_pos = 0;
    Float_t Time = 0.0;
    
    // 定义幅度和平均幅度变量
    Float_t new_amp = 0.0;
    Float_t ave_amp = 0.0;

    // 禁用所有分支以提高读取效率
    t1->SetBranchStatus("*", 0);
    // 只激活需要的分支："trigpos"和"filamp"
    for (auto activeBranchName : {"trigpos", "filamp"})
        t1->SetBranchStatus(activeBranchName, 1);

    // 定义能量变量
    Float_t ene = 0.0;
    
    // 主循环：遍历所有事件
    for(int i=0; i < Num; i++){
        // 获取当前事件的数据
        t1->GetEntry(i);
        
        /* 时间处理代码段（已注释）
        if(first_entry<tmp_pos){
            Time += tmp_pos*1.0/5000/3600;
            cout<<Time<<endl;
        }
        tmp_pos = first_entry;
        */
        
        // 总事件计数器加1
        kgr[1] += 1;
        
        // 基线RMS筛选条件：如果基线RMS小于0.9则跳过该事件
        //if(entries[3] > 260)continue;
        if(entries[4] < 0.9)continue;
        
        /* 其他筛选条件（已注释）
        // 选择tl-208谱线的关联度筛选
        if(entries[4] < 0.999)continue;
        // 幅度筛选
        if(entries[1] > 2.05E5)continue;
        if(entries[1] < 1.96E5)continue;
        */
        
        /* 特殊条件筛选（已注释）
           if(entries[12]/entries[1] < 0.03){
           kgr[5] += 1;
           gr[0]->SetPoint(kgr[5], (first_entry/2000./3600+Time)/4, entries[2]);}
        */
        
        /* 幅度校正方法1（已注释）
           new_amp = entries[1]*100*(1.0/(entries[2]*-0.02058+190013));
           if(new_amp < 99.6)continue;
           if(new_amp > 100.6)continue;
        */
        
        // 通过筛选的事件计数器加1
        kgr[0] += 1;
        
        // 累加原始幅度用于计算平均值
        ave_amp += entries[1];
        
        /* 幅度校正方法2 */
        // 根据基线值选择不同的校正参数
        if(entries[2]<-380000){
            new_amp = entries[1]*261400*(1.0/(entries[2]*-0.0209239+191274));
        }
        else{
            new_amp = entries[1]*261400*(1.0/(entries[2]*-0.0184512+192654));
        }
        
        // 如果新幅度超过10E5则跳过该事件
        if(new_amp > 10E5)continue;
        
        // 计算能量值：使用二次多项式拟合
        ene = new_amp*1.00e-02+new_amp*new_amp*-2.17879e-10;
        
        // 设置新幅度为原始幅度值
        new_amp = entries[1];

        // 填充各个TGraph对象的数据点
        gr[1]->SetPoint(kgr[0], (first_entry/fs/3600), 1000*vol*entries[2]);
        gr[2]->SetPoint(kgr[0], (first_entry/fs/3600), 1000*vol*entries[3]);
        gr[3]->SetPoint(kgr[0], new_amp, entries[4]);
        gr[4]->SetPoint(kgr[0], new_amp, entries[5]);
        gr[5]->SetPoint(kgr[0], new_amp, entries[6]);
        gr[6]->SetPoint(kgr[0], new_amp, entries[7]);
        gr[7]->SetPoint(kgr[0], new_amp, entries[12]);
        gr[8]->SetPoint(kgr[0], new_amp, entries[13]);
        gr[9]->SetPoint(kgr[0],  new_amp, entries[14]);
        gr[10]->SetPoint(kgr[0], new_amp, entries[15]);
        gr[11]->SetPoint(kgr[0], new_amp, entries[16]);
        gr[12]->SetPoint(kgr[0], new_amp, entries[17]);
        gr[13]->SetPoint(kgr[0], new_amp, entries[18]);
        gr[14]->SetPoint(kgr[0], 1000*entries[6], 1000*entries[7]);
        gr[15]->SetPoint(kgr[0], entries[12], entries[13]);
        gr[16]->SetPoint(kgr[0], entries[2], entries[10]);
        gr[17]->SetPoint(kgr[0], entries[2], new_amp);
        gr[18]->SetPoint(kgr[0], new_amp, entries[11]/new_amp);
        gr[19]->SetPoint(kgr[0], new_amp, entries[14]/new_amp);
        
        // 填充三个幅度直方图
        hamp1->Fill(new_amp);
        
        // 第165行：将原始幅度值(entries[1])填充到hamp2直方图中
        // entries[1]对应的是"filamp"(滤波后幅度)分支的数据
        // 这个直方图用于展示未经任何幅度校正的原始滤波幅度分布
        hamp2->Fill(entries[1]);
        
        // 将第9个分支(SI形状指数)的数据填充到hamp3直方图中
        hamp3->Fill(entries[8]);
        
        // 能量筛选：如果能量小于4980则跳过该事件
        if(ene < 5000-20)continue;
        //if(ene > 1460+20)continue;
    }
    
    // 创建画布并绘制各个TGraph图形
    TCanvas *cg1 = new TCanvas("cg1", "cg1", 0, 0, 800, 600);
    gr[1]->Draw("AP");
    gr[1]->GetXaxis()->SetTitle("Time (hour)");
    gr[1]->GetYaxis()->SetTitle("Baseline (mV)");
    
    TCanvas *cg2 = new TCanvas("cg2", "cg2", 0, 0, 800, 600);
    gr[2]->Draw("AP");
    gr[2]->GetXaxis()->SetTitle("Time (hour)");
    gr[2]->GetYaxis()->SetTitle("Baseline RMS (mV)");
    
    TCanvas *cg3 = new TCanvas("cg3", "cg3", 0, 0, 800, 600);
    gr[3]->Draw("AP");
    gr[3]->GetYaxis()->SetTitle("Correlation");
    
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
    gr[15]->GetXaxis()->SetTitle("Rise time (s)");
    gr[15]->GetYaxis()->SetTitle("Decay time (s)");
    
    TCanvas *cg13 = new TCanvas("cg13", "cg13", 0, 0, 800, 600);
    gr[13]->Draw("AP");
    gr[13]->GetYaxis()->SetTitle("Narrow correlation");
    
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
    gr[17]->GetXaxis()->SetTitle("Baseline (ADC)");
    gr[17]->GetYaxis()->SetTitle("Filtered amp (ADC)");
    
    TCanvas *cg18 = new TCanvas("cg18", "cg18", 0, 0, 800, 600);
    gr[18]->Draw("AP");
    gr[18]->GetYaxis()->SetTitle("Fitted amp");
    
    TCanvas *cg19 = new TCanvas("cg19", "cg19", 0, 0, 800, 600);
    gr[19]->Draw("AP");
    gr[19]->GetYaxis()->SetTitle("Delayed amp");
    
    // 创建画布并绘制幅度直方图
    TCanvas *camp1 = new TCanvas("camp1", "", 0, 0, 800, 600);
    hamp1->Draw("");
    hamp1->GetXaxis()->SetTitle("Amplitude (#muV)");
    hamp1->GetYaxis()->SetTitle("Counts");
    hamp2->Draw("SAME");

    // 第241行：输出总处理事件数
    // kgr[1]记录的是总的处理事件数（包括被筛选掉的事件）
    cout<<"Total number:\t"<<kgr[1]<<endl;
    
    // 输出通过筛选的事件数
    // kgr[0]记录的是通过所有筛选条件的有效事件数
    cout<<"Keep number:\t"<<kgr[0]<<endl;
    
    // 输出平均幅度值
    // ave_amp是所有通过筛选事件的原始幅度累加值，除以通过筛选的事件数得到平均幅度
    cout<<"Ave amp:\t"<<ave_amp/kgr[0]<<endl;

}
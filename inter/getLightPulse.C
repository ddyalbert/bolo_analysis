#include "TF1.h"
#include "TFile.h"
#include "TH1.h"
#include "TCanvas.h"
#include "TGraph.h"
#include "TTree.h"
#include "TVectorD.h"
#include "TMultiGraph.h"
#include <iostream>
#include <fstream>
#include <vector>
#include "TLegend.h"
#include "TLatex.h"

std::vector<Int_t> getPulse(Long64_t maxPos, std::ifstream& file) {
    // 读取数据
    std::vector<Int_t> waveform;

    Long64_t startPos = maxPos - 1000;
    Long64_t endPos = maxPos + 5000;
    file.seekg(startPos * sizeof(Int_t));
    
    for (Long64_t i = 0; i < (endPos - startPos); i++) {
        UInt_t adcValue;
        if (file.read(reinterpret_cast<char*>(&adcValue), sizeof(UInt_t))) {
            waveform.push_back(adcValue);
        } else break;
    }
    return waveform;
}




std::vector<Int_t> getPulse(Long64_t maxPos, TString BINfile) {
    // 打开原始数据树
    std::cout << "BINfile = " << BINfile << std::endl;
    std::ifstream file(BINfile, std::ios::binary);
    return getPulse(maxPos, file);
}


void getLightPulse(){

    TString treeName = "/home/duandy/disk/bolometer/Data/RUN33/uHfL_WTh_CS/heat/data/TriggerEvent.root";
    TString BINfile = "/home/duandy/disk/bolometer/Data/RUN33/uHfL_WTh_CS/light/Run33_uHfL_WP_WTh_CS_1128_light.BIN2";
    // TString treeName = "/home/duandy/disk/bolometer/Data/RUN33/uHfL_WTh_CS/heat/cutTree.root";

    TFile *f = new TFile(treeName,"READ");
    TTree *T1 = (TTree*) f->Get("tree1");

    Long64_t        MaxPos;            
    Double_t        Baseline;         
    Double_t        Amp_raw;           
    Float_t         Amp_filtered;       
    Long64_t        RiseTime;          
    Long64_t        DecayTime;          
    Double_t        TVLx;               
    Double_t        TVRx;               
    Double_t        Chi2rawx;         
    Double_t        Chi2filtered;       
    Double_t        amp_filterfit;      
    Double_t        bl_RMS;            
    Double_t        bl_slope;           
    Double_t        correlation;        
    Double_t        amp_rawfit;   

    T1->SetBranchAddress("MaxPos", &MaxPos); 
    T1->SetBranchAddress("Baseline", &Baseline); 
    T1->SetBranchAddress("Amp_raw", &Amp_raw); 
    T1->SetBranchAddress("Amp_filtered", &Amp_filtered); 
    T1->SetBranchAddress("RiseTime", &RiseTime); 
    T1->SetBranchAddress("DecayTime", &DecayTime); 
    T1->SetBranchAddress("TVL", &TVLx); 
    T1->SetBranchAddress("TVR", &TVRx); 
    T1->SetBranchAddress("Chi2raw", &Chi2rawx); 
    T1->SetBranchAddress("Chi2filtered", &Chi2filtered); 
    T1->SetBranchAddress("amp_rawfit", &amp_rawfit); 
    T1->SetBranchAddress("amp_filterfit", &amp_filterfit); 
    T1->SetBranchAddress("bl_RMS", &bl_RMS); 
    T1->SetBranchAddress("bl_slope", &bl_slope); 
    T1->SetBranchAddress("correlation", &correlation);

    TH1D *hamp1 = new TH1D("Energy",";Energy(MeV);Counts",2000, 0, 1E7);

    // TMultiGraph *mg = new TMultiGraph();
    // mg->SetTitle("All Pulse Waveforms;Time (samples);ADC Value");

    std::ifstream binStream(BINfile, std::ios::binary);
    if(!binStream.is_open()){
        std::cerr << "Error: Failed to open BIN file " << BINfile << std::endl;
        return;
    }
    std::vector<std::vector<Int_t>> allWaveforms;

    int k = 0;
	int n = T1->GetEntries();
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);
        if(Amp_raw < 0 || Amp_filtered < 0 || amp_filterfit < 0 || amp_rawfit < 0) continue;
		if(RiseTime <= 0 || DecayTime <= 0) continue;
        if(correlation < 0.9) continue;

        if(Amp_filtered < 2560E3 || Amp_filtered > 2640E3) continue;

        if(k > 1000) break;

        std::vector<Int_t> waveform = getPulse(MaxPos, binStream);

        // TGraph *gr = new TGraph();
        // gr->SetLineColor(i % 9 + 1); // 使用不同的颜色
        // gr->SetLineWidth(1);

        Long64_t sum = 0;
        for (size_t j = 0; j < waveform.size(); j++) {
            sum += waveform[j];
        }
        Int_t mean = sum / (waveform.size());
        for (size_t j = 0; j < waveform.size(); j++) {
            waveform[j] -= mean;
        }
        allWaveforms.push_back(waveform);

        // for (size_t j = 0; j < waveform.size(); j++) {
        //     gr->SetPoint(j, j, waveform[j] - mean);
        // }
        // mg->Add(gr,"L");

        k++;

		hamp1->Fill(Amp_filtered);
	}

    binStream.close();
    size_t waveformLength = allWaveforms[0].size();

    TGraph *avgGraph = new TGraph();
    avgGraph->SetTitle("Average Pulse Waveform;Time (samples);Average ADC Value");
    avgGraph->SetLineColor(kRed);
    avgGraph->SetLineWidth(2);

    for (size_t j = 0; j < waveformLength; j++) {
        double sum = 0.0;
        for (size_t i = 0; i < allWaveforms.size(); i++) {
            sum += allWaveforms[i][j];
        }
        double average = sum / allWaveforms.size();
        avgGraph->SetPoint(j, j, average);
    }
    TCanvas *cc = new TCanvas("AveragePulseWaveform", "Average Pulse Waveform", 1200, 800);
    avgGraph->Draw("AL");
    avgGraph->GetYaxis()->SetTitle("Average ADC Value");
    avgGraph->GetXaxis()->SetTitle("Time (samples)");

    TLatex *tex = new TLatex();
    tex->SetNDC();
    tex->SetTextSize(0.03);
    tex->DrawLatex(0.15, 0.85, Form("Number of waveforms averaged: %zu", allWaveforms.size()));
    tex->DrawLatex(0.15, 0.82, Form("Waveform length: %zu samples", waveformLength));
    // TCanvas *cc = new TCanvas("PulseWaveforms", "All Pulse Waveforms", 1200, 800);
    // mg->Draw("A");
    
    // TLegend *leg = new TLegend(0.7, 0.7, 0.9, 0.9);
    // leg->SetHeader("Pulse Events", "C");
    // leg->SetBorderSize(0);
    // leg->SetFillStyle(0);
    // leg->Draw();


    TCanvas *c = new TCanvas("Energy_hist", "", 0, 0, 1000, 600);
	// ch0->SetLogy();
	hamp1->Draw();



}


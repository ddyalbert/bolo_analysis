#include "TCanvas.h"
#include "TGraph.h"
#include "TFile.h"
#include "TTree.h"
#include "TString.h"
#include "TSystem.h"
#include "TMath.h"
#include "TParameter.h"
#include <iostream>
#include <fstream>
#include <vector>

#include "getMaxPos.h"
#include "myMacros.h"


void test() {
    // 打开原始数据树

    float halfWindow = 10; // second
    std::vector<UInt_t> indices;
    indices.push_back(6539);
    indices.push_back(3586);
    indices.push_back(16843);



	TString folderName = MYFOLDERNAME;
    std::vector<Long64_t>* maxPosVec = cutMaxPos(folderName, indices);
    std::string BINfile = findFilesExt((folderName+"../").Data(), ".BIN2")->at(0);

    std::cout << "BINfile = " << BINfile << std::endl;

    TFile *paraFile = new TFile(folderName + "../dataInfo.root", "READ");
	Int_t sampling = ((TParameter<Int_t>*)paraFile->Get("sampling"))->GetVal();
	paraFile->Close();

    

    // 为每个索引创建波形图
    for (size_t idx = 0; idx < maxPosVec->size(); idx++) {
        
        Long64_t maxPos = (*maxPosVec)[idx];
        std::cout << "MaxPos = " << maxPos << std::endl;
        
        // 打开二进制文件
        std::ifstream file(BINfile, std::ios::binary);
        
        // 计算读取范围
        Long64_t startPos = maxPos - int(halfWindow * sampling);
        Long64_t endPos = maxPos + int(halfWindow * sampling);
        
        // 确保起始位置不小于0
        if (startPos < 0) startPos = 0; 
        
        // 移动到起始位置
        file.seekg(startPos * sizeof(Int_t));
        
        // 读取数据
        std::vector<Int_t> waveform;
        std::vector<Long64_t> timeAxis;
        
        for (Long64_t i = 0; i < (endPos - startPos); i++) {
            UInt_t adcValue;
            if (file.read(reinterpret_cast<char*>(&adcValue), sizeof(UInt_t))) {
                waveform.push_back(adcValue);
                timeAxis.push_back(startPos + i);
            } else break;
        }
        file.close();
        
        // 创建TGraph绘制波形
        TGraph* graph = new TGraph(waveform.size());
        for (size_t i = 0; i < waveform.size(); i++) {
            graph->SetPoint(i, timeAxis[i], waveform[i]);
        }
    
        TString canvasTitle = "c" + TString::Itoa(idx, 10);
        TCanvas* c1 = new TCanvas(canvasTitle, canvasTitle, 800, 600);
        graph->SetTitle( Form("MaxPos=%lld;Time (ms);ADC Value;", maxPos) );
        graph->SetLineColor(kBlue);
        graph->SetLineWidth(1);
        graph->Draw("AL");
    
    }
    
}

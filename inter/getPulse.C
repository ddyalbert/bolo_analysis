#include "TFile.h"
#include "TString.h"
#include <iostream>
#include <fstream>
#include <vector>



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

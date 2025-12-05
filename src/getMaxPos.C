#include <iostream>
#include "TStyle.h"
#include "TFile.h"
#include "TTree.h"
#include "TParameter.h"
#include <filesystem>

#include "getMaxPos.h"

std::vector<Long64_t>* rawMaxPos(TString folderName, std::vector<UInt_t> indices){

        TFile *f1 = new TFile(folderName + "TriggerEvent.root","READ");
        TTree *T1 = (TTree*) f1->Get("tree1");
        Long64_t MaxPos;
        T1->SetBranchAddress("MaxPos", &MaxPos);

        std::vector<Long64_t> *maxPosVec = new std::vector<Long64_t>();
        for (size_t idx = 0; idx < indices.size(); idx++) {
            UInt_t index = indices[idx];
            if (index >= (UInt_t)T1->GetEntries()) {
                std::cerr << "Index " << index << " out of range!" << std::endl;
                continue;
            }
            T1->GetEntry(index);
            maxPosVec->push_back(MaxPos);
        }
        return maxPosVec;

}

std::vector<Long64_t>* cutMaxPos(TString folderName, std::vector<UInt_t> indices){    
    TFile *f1 = new TFile(folderName + "../cutTree.root","READ"); 
    TTree *T1 = (TTree*) f1->Get("cutTree"); 
    double T_min;
    T1->SetBranchAddress("T_min", &T_min);

    TFile *paraFile = new TFile(folderName + "../dataInfo.root", "READ");
	Int_t sampling = ((TParameter<Int_t>*)paraFile->Get("sampling"))->GetVal();
	paraFile->Close();

    std::vector<Long64_t> *maxPosVec = new std::vector<Long64_t>();
    for (size_t idx = 0; idx < indices.size(); idx++) {
        UInt_t index = indices[idx];
        if (index >= (UInt_t)T1->GetEntries()) {
            std::cerr << "Index " << index << " out of range!" << std::endl;
            continue;
        }
        T1->GetEntry(index);
        Long64_t maxPos = Long64_t(T_min * 60 * sampling) ;
        maxPosVec->push_back(maxPos);
    }
    return maxPosVec;
}

std::vector<std::string>* findFilesExt(std::string folder, std::string ext)
{
    std::vector<std::string>* result = new std::vector<std::string>();

    if (!std::filesystem::exists(folder)) {
        std::cerr << "Folder " << folder << " does not exist!" << std::endl;
        return result;
    }

    for (const auto& entry : std::filesystem::directory_iterator(folder)) {
        if (entry.is_regular_file()) {
            if (entry.path().extension().string() == ext) {

                result->push_back(folder + entry.path().filename().string());
            }
        }
    }
    return result;
}
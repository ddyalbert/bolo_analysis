#pragma once
#include "TObject.h"
#include "TString.h"
#include "TTree.h"

#include <vector>

class cutCondition;

class triggerData : public TObject
{
public:
    triggerData() {}
    triggerData(TString folderName); // Constructor


    ~triggerData() {}

    TString folderName;
    Int_t sampling = 5000;
    Float_t time_h = 0;
    TString BINFile;

    // OF ==========================================
    int16_t winLength = 5000; // Point
    int16_t maxPos = 2000; // Point
    std::vector<Short_t> baseRange = {0, 1000}; // Point
    
    
    // Trees ======================================
    TTree *cutTree = nullptr;
    TTree *rawTree = nullptr;
    TTree *preE = nullptr;
    TTree *stabE = nullptr;
    TTree *calibE = nullptr;

    // After process ============================
    Float_t E_stardard = 1;
    Float_t preCalibCoff = 1;
    std::vector<Double_t> stabCoff = {0, 1, 0}; // E = stabCoff[0] + stabCoff[1] * B + stabCoff[2] * B^2
    std::vector<Double_t> calibCoff = {0, 1, 0}; // E = calibCoff[0] + calibCoff[1] * A + calibCoff[2] * A^2



    // Functions ==================================
    void initObj(TString folderName); // Initialize objects
    void saveObj(); // Save objects to folderName

    ClassDef(triggerData, 1);
};

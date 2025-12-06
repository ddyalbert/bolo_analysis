#pragma once
#include "TObject.h"
#include "TString.h"
#include "TTree.h"
#include "TGraph.h"
#include "TH1.h"   

#include <vector>
#include <map>

#include "cuts.hh"

class cuts;

class events : public TObject
{
public:
    events();
    events(TString folderName); // Constructor

    ~events();

    TString folderName;
    TString BINFileName;
    TString objFileName;


    Int_t sampling = 5000;
    Float_t time_h = 0;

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

    // Cut Conditions ==============================
    std::map<TString, cuts*> rawCutPara = {};
    std::map<TString, cuts*> cutCutPara = {};

    // graphs ======================================
    std::map<TString, TGraph*> rawFigure;
    std::map<TString, TGraph*> cutFigure;
    std::map<TString, TH1*> EnergyHist;
    std::map<TString, TH1*> otherHist;

    TGraph *stabFit = nullptr;
    TGraph *calibFit = nullptr;

    // After process ============================
    Float_t E_stardard = 1;
    Float_t preCalibCoff = 1;
    std::vector<Double_t> stabCoff = {0, 1, 0}; // E = stabCoff[0] + stabCoff[1] * B + stabCoff[2] * B^2
    std::vector<Double_t> calibCoff = {0, 1, 0}; // E = calibCoff[0] + calibCoff[1] * A + calibCoff[2] * A^2




    // Functions ==================================
    void initObj(TString folderName); // Initialize objects
    TTree* &getTree(TString treeName);

    void loadObj(); 
    void loadObj(TString objFileName); 
    void saveObj(); 
    void saveObj(TString objFileName); 



    // void setCutPara();

    ClassDef(events, 1);
};

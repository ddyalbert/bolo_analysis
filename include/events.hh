#pragma once
#include "TObject.h"
#include "TString.h"
#include "TTree.h"
#include "TFile.h"
#include "TGraph.h"
#include "TH1.h"

#include <vector>
#include <map>

class cuts;
struct plotParas
{
    Short_t DTmax = 30;
    Short_t RTmax = 20;
    Short_t DTmin = 0; 
    Short_t RTmin = 0; 
    Float_t bin_time = 0.5;

    Float_t BL_slope_min = -10;
    Float_t BL_slope_max = 10;
    Float_t bin_BLslope = 0.05;

    Float_t BL_RMS_max = 10;
    Float_t bin_BLRMS = 0.1;

    Short_t Vmax = 5;
    Float_t bin_V = 0.005;
    Short_t Emax = 8;
    Float_t bin_E = 0.01;

};



class events : public TObject
{
public:
    events();
    events(TString folderName, Int_t sampling = 5000, Double_t ADC2Volt = 20.0 / pow(2, 24)); // Constructor

    ~events();

    TString folderName  = "";
    TString BINFileName = "";
    TString objFileName = "";

    TFile *objFile = nullptr;

    Int_t sampling = 5000;
    Float_t time_h = 0;
    Double_t ADC2Volt = 20.0 / pow(2, 24); // V

    // OF ==============================================================================
    int16_t winLength = 5000; // Point.q
    int16_t maxPos = 2000; // Point
    std::vector<Short_t> baseRange = {0, 1000}; // Point
    
    
    // Trees ==========================================================================
    Int_t ADC_range = 5E6;
    Float_t E_range = 8;

    std::map<TString, TTree*> trees = {
        {"rawTree", nullptr},
        {"cutTree", nullptr},
        {"stabE",   nullptr},
        {"calibE",  nullptr}
    };


    // Cut Conditions =================================================================
    std::map<TString, cuts*> rawCutPara = {};
    Bool_t isSetRawBranch = false;
    std::map<TString, cuts*> cutCutPara = {};
    Bool_t isSetCutBranch = false;

    // graphs ==========================================================================
    plotParas plotP;

    std::map<TString, TGraph*> rawGraphs;
    std::map<TString, TGraph*> cutGraphs;
    std::map<TString, TH1*> rawHists;
    std::map<TString, TH1*> cutHists;
    std::map<TString, TH1*> energyHists;

    TGraph *stabFit = nullptr;
    TGraph *calibFit = nullptr;

    // After process ===================================================================
    Float_t E_stardard = 1;
    Float_t preCalibCoff = 1;
    std::vector<Double_t> stabCoff = {0, 1, 0}; // E = stabCoff[0] + stabCoff[1] * B + stabCoff[2] * B^2
    std::vector<Double_t> calibCoff = {0, 1, 0}; // E = calibCoff[0] + calibCoff[1] * A + calibCoff[2] * A^2

    // Functions ====================================================================================================
    void initObj(TString folderName, Int_t sampling = 5000, Double_t ADC2Volt = 20.0 / pow(2, 24));

    // create trees ==================================================================
    void createRawTree(Bool_t isSave = false);
    void createCutTree(Bool_t isSave = false);
    void setBranch(TString treeName = "rawTree");
    static void printCut(std::map<TString, cuts*> &cutPara);
    void getEntries(Int_t i);
    static Bool_t isPass(std::map<TString, cuts*> &cutPara);

    // IO ==============================================================================
    void openFile(); // Open file
    void openFile(TString objFileName); // Open file
    void closeFile(); // Close file
    
    void cd(TString dirName = "/");

    void loadObj();
    void loadTrees();
    void loadFigures();

    void saveObj(Bool_t isSaveAll = false); 
    void saveTree(TString treeName = "rawTree"); 
    void saveFigGroup(TString figureName = "raw");

    events* copyNullObj();

    // Plot ===========================================================================
    void clearFigGroup(TString figureName = "raw");

    void plotFigGroup(TString figureName = "raw");

    

    // void setCutPara();

    ClassDef(events, 1);
};

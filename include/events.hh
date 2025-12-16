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

    Float_t BL_slope_max = 10;
    Float_t bin_BLslope = 0.02;

    Float_t BL_RMS_max = 10;
    Float_t bin_BLRMS = 0.02;

    Short_t Vmax = 5;
    Float_t bin_V = 0.005;
    Short_t Emax = 8;
    Float_t bin_E = 0.01;

    Float_t BLmax = 5;
    Float_t BLmin = -5;
};

struct stablizeParas
{
    Double_t E_stardard = 1;
    Double_t E_min = 0;
    Double_t E_max = 8;
    Double_t dE = - 1;
};




class events : public TObject
{
public:
    events();
    events(TString folderName, Int_t sampling = 5000, Double_t ADC2Volt = 20.0 / pow(2, 24)); // Constructor
    void initObj(TString folderName, Int_t sampling = 5000, Double_t ADC2Volt = 20.0 / pow(2, 24));
    static events* LoadFile(TString fileName);
    
    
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
    std::map<TString, TTree*> trees = {
        {"rawTree", nullptr},
        {"cutTree", nullptr},
        {"stabTree", nullptr},
        {"calibTree", nullptr}
    };


    // Cut Conditions =================================================================
    std::map<TString, cuts*> rawCutPara = {}; bool isSetBranchRaw = false;
    std::map<TString, cuts*> cutCutPara = {}; bool isSetBranchCut = false;

    // graphs ==========================================================================
    plotParas plotP;

    std::map<TString, TGraph*> rawGraphs;
    std::map<TString, TGraph*> cutGraphs;
    std::map<TString, TGraph*> stabGraphs;
    std::map<TString, TGraph*> calibGraphs;
    
    std::map<TString, TH1*> rawHists;
    std::map<TString, TH1*> cutHists;
    std::map<TString, TH1*> energyHists;


    // After process ===================================================================
    Float_t preCalibCoff = -1;
    stablizeParas stabP;
    std::vector<Double_t> stabCoff = {1, 0}; // E = stabCoff[0] + stabCoff[1] * B + stabCoff[2] * B^2
    std::vector<Double_t> calibCoff = {0, 1, 0}; // E = calibCoff[0] + calibCoff[1] * A + calibCoff[2] * A^2

    // Functions =====================================================================================================================
    // ===============================================================================================================================

    template <typename T> 
    static void addMapObj(std::map<TString, T*> &map, TString key, T* obj = nullptr);

    // create trees ==================================================================
    void createRawTree(Bool_t isSave = false);
    void createRawFigs(Bool_t isSave = false, Double_t preCalibCoff = -1);
    void createCutTree(Bool_t isSave = false);

    void stabilize(Bool_t isSave = false, const stablizeParas* stabP = nullptr);

    void setBranch(TString treeName = "rawTree");
    static void printCut(std::map<TString, cuts*> &cutPara);
    static Bool_t isPass(std::map<TString, cuts*> &cutPara);
    static void cancelCut(std::map<TString, cuts*> &cutPara);
    

    // IO ==============================================================================
    void openFile(); // Open file
    void openFile(TString objFileName); // Open file
    void closeFile(); // Close file
    
    void cd(TString dirName = "/");

    // save and load ===================================================================

    void loadObj();
    void loadTrees();
    void loadFigures();

    void saveObj(Bool_t isSaveAll = false); 
    void saveTree(TString treeName = "rawTree"); 
    void saveFigGroup(TString groupName = "raw");

    void saveCuts();

    events* copyNullObj();

    // Plot ===========================================================================
    void initFigGroup(TString groupName = "raw");

    void plotFigGroup(TString groupName = "raw");
    void plotE_hist(TString E_name = "V_calib", Bool_t isLogy = true);
    void plotSomeFigs(TString groupName = "raw", TString figs = "");
    

    // void setCutPara();

    ClassDef(events, 1);
};

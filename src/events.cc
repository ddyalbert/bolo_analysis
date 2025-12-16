#include "events.hh"
#include "cuts.hh"

#include <iostream>
#include <fstream>

#include "TFile.h"
#include "TCanvas.h"
#include "TDictionary.h"
#include "TH2D.h"
#include "TObjString.h"
#include "TF1.h"


ClassImp(events);


// Constructor ============================================================
events::events()
{
    this->rawCutPara["V"]            = new cuts("V", "rawTree");
    this->rawCutPara["Minutes"]      = new cuts("Minutes", "rawTree"); 
    this->rawCutPara["BL"]           = new cuts("BL", "rawTree");       // V
    this->rawCutPara["V_raw"]        = new cuts("V_raw", "rawTree");
    this->rawCutPara["V_fil"]        = new cuts("V_fil", "rawTree");
    this->rawCutPara["RT"]           = new cuts("RT", "rawTree");       // ms
    this->rawCutPara["DT"]           = new cuts("DT", "rawTree");       // ms
    this->rawCutPara["TVL"]          = new cuts("TVL", "rawTree");       
    this->rawCutPara["TVR"]          = new cuts("TVR", "rawTree");
    this->rawCutPara["Chi2raw"]      = new cuts("Chi2raw", "rawTree");
    this->rawCutPara["Chi2fil"]      = new cuts("Chi2fil", "rawTree");
    this->rawCutPara["V_rawfit"]     = new cuts("V_rawfit", "rawTree");
    this->rawCutPara["V_filfit"]     = new cuts("V_filfit", "rawTree");
    this->rawCutPara["BL_RMS"]       = new cuts("BL_RMS", "rawTree");   // mV
    this->rawCutPara["BL_slope"]     = new cuts("BL_slope", "rawTree"); // mV/s
    this->rawCutPara["Corr"]         = new cuts("Corr", "rawTree");

    this->cutCutPara["E_pre"]        = new cuts("E_pre", "cutTree");
    this->cutCutPara["BL"]           = new cuts("BL", "cutTree");
    this->cutCutPara["Minutes"]      = new cuts("Minutes", "cutTree");
    this->cutCutPara["DT"]           = new cuts("DT", "cutTree");
    this->cutCutPara["RT"]           = new cuts("RT", "cutTree");
    this->cutCutPara["BL_RMS"]       = new cuts("BL_RMS", "cutTree");
    this->cutCutPara["Corr"]         = new cuts("Corr", "cutTree");
    this->cutCutPara["Chi2"]         = new cuts("Chi2", "cutTree");
    this->cutCutPara["BL_slope"]     = new cuts("BL_slope", "cutTree");

    this->rawGraphs["Time-Baseline"] = nullptr;
    this->rawGraphs["TVL-TVR"]       = nullptr;
    this->rawGraphs["V-RT"]          = nullptr;
    this->rawGraphs["V-DT"]          = nullptr;
    this->rawGraphs["V-Correction"]  = nullptr;
    this->rawGraphs["V-Chi2raw"]     = nullptr; 
    this->rawGraphs["V-Chi2fil"]     = nullptr;
    this->rawGraphs["V-BL_slope"]    = nullptr;
    this->rawGraphs["Baseline-V"]    = nullptr;
    this->rawGraphs["Baseline-RT"]   = nullptr;
    this->rawGraphs["Baseline-DT"]   = nullptr;
    this->rawGraphs["Time-V"]        = nullptr;
    this->rawGraphs["V_fil-V_raw"]   = nullptr;
    this->rawGraphs["V-V_filfit"]    = nullptr;
    
    this->cutGraphs["Time-Baseline"]    = nullptr;
    this->cutGraphs["E_pre-RT"]         = nullptr;
    this->cutGraphs["E_pre-DT"]         = nullptr;
    this->cutGraphs["E_pre-Correction"] = nullptr;
    this->cutGraphs["E_pre-Chi2raw"]    = nullptr; 
    this->cutGraphs["E_pre-Chi2fil"]    = nullptr;
    this->cutGraphs["Baseline-E_pre"]   = nullptr;
    this->cutGraphs["Time-E_pre"]       = nullptr;
    this->cutGraphs["V_fil-V_raw"]      = nullptr;
    this->cutGraphs["E_pre-V_filfit"]   = nullptr;
    this->cutGraphs["Baseline-RT"]      = nullptr;
    this->cutGraphs["Baseline-DT"]      = nullptr;

    this->stabGraphs["stab_fit"]          = nullptr;
    this->stabGraphs["E_stab-RT"]         = nullptr;
    this->stabGraphs["E_stab-DT"]         = nullptr;
    this->stabGraphs["E_stab-Correction"] = nullptr;
    this->stabGraphs["E_stab-Chi2"]       = nullptr;
    this->stabGraphs["Baseline-E_stab"]   = nullptr;
    this->stabGraphs["BL_slope-E_stab"]   = nullptr;
    this->stabGraphs["BL_RMS-E_stab"]   = nullptr;
    this->stabGraphs["Time-E_stab"]       = nullptr;

    this->energyHists["V_hist"]        = nullptr;
    this->energyHists["E_pre_hist"]    = nullptr;
    this->energyHists["E_stab_hist"]   = nullptr;
    this->energyHists["E_calib_hist"]  = nullptr;

    this->rawHists["BL_slope_hist"] = nullptr;
    this->rawHists["BL_RMS_hist"] = nullptr;
    this->rawHists["DT-RT_2Dhist"] = nullptr;

    this->cutHists["BL_slope_hist"] = nullptr;
    this->cutHists["BL_RMS_hist"] = nullptr;
    this->cutHists["DT-RT_2Dhist"] = nullptr;

}

template <typename T>
void events::addMapObj(std::map<TString, T*> &map, TString key, T* obj){
    map[key] = obj;
}
events::events(TString folderName, Int_t sampling, Double_t ADC2Volt) : events()
{
    this->initObj(folderName, sampling, ADC2Volt);
}

events::~events()
{
    for(auto& [name, tree] : this->trees) delete tree;
    for(auto& [name, cut] : this->rawCutPara) delete cut;
    for(auto& [name, cut] : this->cutCutPara) delete cut;
    for(auto& [name, figure] : this->rawGraphs) delete figure;
    for(auto& [name, figure] : this->cutGraphs) delete figure;
    for(auto& [name, figure] : this->stabGraphs) delete figure;
    for(auto& [name, figure] : this->calibGraphs) delete figure;
    for(auto& [name, hist] : this->rawHists) if(hist) delete hist;
    for(auto& [name, hist] : this->cutHists) if(hist) delete hist;
    for(auto& [name, hist] : this->energyHists) if(hist) delete hist;

    this->closeFile();
}



events* events::copyNullObj()
{
    events *newEvents = new events(*this);
    
    newEvents->objFile = nullptr;
    for(auto& [name, tree] : newEvents->trees) tree = nullptr;
    for(auto& [name, cut] : newEvents->rawCutPara) cut = nullptr;
    for(auto& [name, cut] : newEvents->cutCutPara) cut = nullptr;
    for(auto& [name, figure] : newEvents->rawGraphs) figure = nullptr;
    for(auto& [name, figure] : newEvents->cutGraphs) figure = nullptr;
    for(auto& [name, figure] : newEvents->stabGraphs) figure = nullptr;
    for(auto& [name, figure] : newEvents->calibGraphs) figure = nullptr;
    for(auto& [name, hist] : newEvents->rawHists) hist = nullptr;
    for(auto& [name, hist] : newEvents->cutHists) hist = nullptr;
    for(auto& [name, hist] : newEvents->energyHists) hist = nullptr;

    return newEvents;
}

// Initialize object ======================================================
void events::initObj(TString folderName, Int_t sampling, Double_t ADC2Volt)
{
    this->folderName = folderName;
    this->objFileName = folderName + "../objData.root";
    this->sampling = sampling;
    this->ADC2Volt = ADC2Volt;

    std::ifstream paraFile(folderName + "paralist.txt", std::ios::in);

    std::string dummy;
    getline(paraFile, dummy);
    getline(paraFile, dummy);

    this->BINFileName = dummy;
    paraFile >> this->winLength >> this->sampling >> this->maxPos >> this->baseRange[0] >> this->baseRange[1];

    paraFile.close();
}

// Load file =============================================================
events* events::LoadFile(TString fileName)
{
    std::cout << "Loading file ... " << fileName << std::endl;
    TFile *f1 = new TFile(fileName, "UPDATE");
    events *myEvents = (events*)f1->Get("obj");
    if(!myEvents) {
        std::cerr << "myError: events object is not found in file " << fileName << std::endl;
        return nullptr;
    }
    // f1->Close();
    // delete f1;
    myEvents->objFile = f1;
    myEvents->loadObj();
    std::cout << "File loaded" << std::endl;
    return myEvents;
}

// Open file =============================================================
void events::openFile()
{
    if(!this->objFile) this->objFile = new TFile(this->objFileName, "UPDATE");
    objFile->cd();
}

void events::openFile(TString objFileName){
    if(this->objFile) {
        std::cout << "Warning: file " << this->objFileName << " is already open" << std::endl;  
        std::cout << "Can't open new file: " << objFileName << std::endl;
        return;
    }
    this->objFileName = objFileName;
    this->openFile();
}
void events::cd(TString dirName)
{
    if(!this->objFile) {
        std::cout << "Please open file first" << std::endl;
        return;
    }
    this->objFile->cd("/");
    if(dirName != "/"){
        TDirectory *dir = objFile->GetDirectory(dirName);
        if(!dir) dir = objFile->mkdir(dirName);
        this->objFile->cd(dirName);
    }
    
}
void events::closeFile()
{
    if(this->objFile) this->objFile->Close();
    delete this->objFile;
    this->objFile = nullptr;
}
// Save and Load Object ===================================================================================


void events::saveObj(Bool_t isSaveAll)
{
    this->saveCuts();

    if(isSaveAll){
        this->saveTree("rawTree");
        this->saveTree("cutTree");
        this->saveFigGroup("raw");
        this->saveFigGroup("cut");
        this->saveFigGroup("stab");
    }
    
    events* newEvents = this->copyNullObj();
    this->cd();
    newEvents->Write("obj", TObject::kOverwrite);
    delete newEvents;

    std::cout << "myInfo: object has saved" << std::endl;
}

void events::saveTree(TString treeName)
{
    if(!this->trees[treeName]){
        std::cout << "myWarning: Tree " << treeName << " is not created" << std::endl;
        return;
    }
    this->openFile();
    this->cd("trees");
    this->trees[treeName]->Write(treeName, TObject::kOverwrite);
    std::cout << "myInfo: " << treeName << " has saved" << std::endl;
    this->cd();
}

void events::saveCuts()
{
    this->openFile();
    this->cd("cuts/");
    this->cd("cuts/rawCutPara");
    for (const auto &[name, cut] : this->rawCutPara) {
        cuts* ccut = cut->copy();
        ccut->Write(name,TObject::kOverwrite);
        delete ccut;
    }
    this->cd("cuts/cutCutPara");
    for (const auto &[name, cut] : this->cutCutPara) {
        cuts* ccut = cut->copy();
        ccut->Write(name,TObject::kOverwrite);
        delete ccut;
    }
    this->isSetBranchRaw = false;
    this->isSetBranchCut = false;
    std::cout << "myInfo: cuts has saved" << std::endl;
    this->cd();
}


void events::saveFigGroup(TString figureName)
{   
    this->openFile();
    this->cd("figures/");
    if(figureName == "raw"){
        this->cd("figures/rawGraphs");
        for(auto& [name, figure] : this->rawGraphs){ if(figure) {
            figure->SetLineWidth(0);
            figure->Write(name,TObject::kOverwrite);
        }}
        this->cd("figures/rawHists");
        for(auto& [name, figure] : this->rawHists) if(figure) figure->Write(name,TObject::kOverwrite);
        
        this->cd("figures/energyHists");
        auto& fig1 = this->energyHists["V_hist"];
        if(fig1) fig1->Write("V_hist", TObject::kOverwrite);
    }else if(figureName == "cut"){
        this->cd("figures/cutGraphs");
        for(auto& [name, figure] : this->cutGraphs){ if(figure) {
            figure->SetLineWidth(0);
            figure->Write(name,TObject::kOverwrite);
        }}
        this->cd("figures/cutHists");
        for(auto& [name, figure] : this->cutHists) if(figure) figure->Write(name,TObject::kOverwrite);
       
        this->cd("figures/energyHists");
        auto& fig2 = this->energyHists["E_pre_hist"];
        if(fig2) fig2->Write("E_pre_hist", TObject::kOverwrite);
    }else if(figureName == "stab"){
        this->cd("figures/stabGraphs");
        for(auto& [name, figure] : this->stabGraphs){ if(figure) {
            figure->SetLineWidth(0);
            figure->Write(name,TObject::kOverwrite);
        }}
        this->cd("figures/energyHists");
        auto& fig3 = this->energyHists["E_stab_hist"];
        if(fig3) fig3->Write("E_stab_hist", TObject::kOverwrite);
    }else{
        std::cout << "myWarning: figureName should be 'raw', 'cut', or 'stab'" << std::endl;
        this->cd();
        return;
    }
    std::cout << "myInfo: figGroup-" << figureName << " has saved" << std::endl;
}


void events::loadObj()
{
    std::cout << "Loading Trees, Cuts, and Figures ... " << std::endl;
    this->openFile();
    this->cd();
    for (auto& [name, cut] : this->rawCutPara)
    {
        if(!cut) cut = (cuts*)this->objFile->Get("cuts/rawCutPara/" + name);
        if(!cut) cut = new cuts(name,"rawTree");
    }
    for (auto& [name, cut] : this->cutCutPara)
    {
        if(!cut) cut = (cuts*)this->objFile->Get("cuts/cutCutPara/" + name);
        if(!cut) cut = new cuts(name,"cutTree");
    }
    this->loadFigures();
    this->loadTrees();
    if(this->trees["rawTree"]) this->setBranch("rawTree");
    if(this->trees["cutTree"]) this->setBranch("cutTree");
    std::cout << "Trees, Cuts, and Figures loaded" << std::endl;
}
void events::loadTrees()
{
    for(auto& [name, tree] : this->trees){
        if(!tree) tree = (TTree*)this->objFile->Get("trees/" + name);
        if(!tree) tree = nullptr;
    }
}

void events::loadFigures()
{
    for(auto& [name, figure] : this->rawGraphs){
        if(!figure) figure = (TGraph*)this->objFile->Get("figures/rawGraphs/" + name);
        if(!figure) figure = nullptr;
    }
    for(auto& [name, figure] : this->cutGraphs){
        figure = (TGraph*)this->objFile->Get("figures/cutGraphs/" + name);
        if(!figure) figure = nullptr;
    }
    for(auto& [name, figure] : this->stabGraphs){
        figure = (TGraph*)this->objFile->Get("figures/stabGraphs/" + name);
        if(!figure) figure = nullptr;
    }
    for(auto& [name, figure] : this->rawHists){
        if(!figure) figure = (TH1*)this->objFile->Get("figures/rawHists/" + name);
        if(!figure) figure = nullptr;
    }
    for(auto& [name, figure] : this->cutHists){
        if(!figure) figure = (TH1*)this->objFile->Get("figures/cutHists/" + name);
        if(!figure) figure = nullptr;
    }
    for(auto& [name, figure] : this->energyHists){
        if(!figure) figure = (TH1*)this->objFile->Get("figures/energyHists/" + name);
        if(!figure) figure = nullptr;
    }
}
// Figure ==============================================================================
void events::initFigGroup(TString figureName)
{
    plotParas &pP = this->plotP;
    
    if(figureName == "raw"){
        for(auto& [name, figure] : this->rawHists) if(figure) delete figure;
        for(auto& [name, figure] : this->rawGraphs){
            if(figure) delete figure;
            figure = new TGraph();
        } 

        if(this->energyHists["V_hist"]) delete this->energyHists["V_hist"];
        this->energyHists["V_hist"] = new TH1D("V_hist",";V(Volt);Counts",
            static_cast<Int_t>(pP.Vmax/pP.bin_V),0,pP.Vmax);
        this->rawHists["BL_slope_hist"] = new TH1D("BL_slope_hist",";Baseline Slope(V/s);Counts",
            static_cast<Int_t>(2 * pP.BL_slope_max/pP.bin_BLslope), -pP.BL_slope_max, pP.BL_slope_max);
        this->rawHists["BL_RMS_hist"] = new TH1D("BL_RMS_hist",";Baseline RMS(mV);Counts",
            static_cast<Int_t>(pP.BL_RMS_max/pP.bin_BLRMS),0,pP.BL_RMS_max);
        this->rawHists["DT-RT_2Dhist"] = new TH2D("DT-RT_2Dhist",";DecayTime(ms);RiseTime(ms)",
            static_cast<Int_t>(pP.DTmax/pP.bin_time),pP.DTmin,pP.DTmax, 
            static_cast<Int_t>(pP.RTmax/pP.bin_time),pP.RTmin,pP.RTmax);

    }else if(figureName == "cut"){
        for(auto& [name, figure] : this->cutHists) if(figure) delete figure;
        for(auto& [name, figure] : this->cutGraphs){
            if(figure) delete figure;
            figure = new TGraph();
        } 

        if(this->energyHists["E_pre_hist"]) delete this->energyHists["E_pre_hist"];
        this->energyHists["E_pre_hist"] = new TH1D("E_pre_hist",";Energy(MeV);Counts",
            static_cast<Int_t>(pP.Emax/pP.bin_E),0,pP.Emax);
        this->cutHists["BL_slope_hist"] = new TH1D("BL_slope_hist",";Baseline Slope(V/s);Counts",
            static_cast<Int_t>(2 * pP.BL_slope_max/pP.bin_BLslope), -pP.BL_slope_max, pP.BL_slope_max);
        this->cutHists["BL_RMS_hist"] = new TH1D("BL_RMS_hist",";Baseline RMS(mV);Counts",
            static_cast<Int_t>(pP.BL_RMS_max/pP.bin_BLRMS),0,pP.BL_RMS_max);
        this->cutHists["DT-RT_2Dhist"] = new TH2D("DT-RT_2Dhist",";DecayTime(ms);RiseTime(ms)",
            static_cast<Int_t>(pP.DTmax/pP.bin_time),pP.DTmin,pP.DTmax, 
            static_cast<Int_t>(pP.RTmax/pP.bin_time),pP.RTmin,pP.RTmax);

    }else if(figureName == "stab"){
        for(auto& [name, figure] : this->stabGraphs){
            if(figure) delete figure;
            figure = new TGraph();
        } 
        if(this->energyHists["E_stab_hist"]) delete this->energyHists["E_stab_hist"];
        this->energyHists["E_stab_hist"] = new TH1D("E_stab_hist",";Energy(MeV);Counts",
            static_cast<Int_t>(pP.Emax/pP.bin_E),0,pP.Emax);

    }else{
        std::cout << "myWarning: figureName should be 'raw', 'cut', or 'stab'" << std::endl;
        return;
    }
    std::cout << "myInfo: figures-" << figureName << " has been initialized" << std::endl;
}
void events::plotE_hist(TString E_name, Bool_t isLogy)
{
    bool isFind = false;
    for(auto& [name, figure] : this->energyHists){
        if(name.Contains(E_name) && figure) {
            TCanvas *cc = new TCanvas(name + "_canvas", name, 0, 0, 1000, 600);
            figure->Draw("SAME");
            if(isLogy) cc->SetLogy();
            isFind = true;
        }
    }
    if(!isFind) std::cout << "myWarning: Hist of " << E_name << " is not found" << std::endl;
}

void events::plotFigGroup(TString figureName){


    if(figureName == "raw"){

        for(auto& [name, figure] : this->rawGraphs) {
            TCanvas* cc = new TCanvas(name + "_canvas", name, 0, 0, 800, 600);
            if(figure) figure->Draw("AP");
        }
        for(auto& [name, figure] : this->rawHists) {
            TCanvas* cc = new TCanvas(name + "_canvas", name, 0, 0, 900, 600);
            if(figure){
                if(name.EndsWith("2Dhist")) {figure->SetStats(0); figure->Draw("COLZ");}
                else figure->Draw("SAME");
            }
        }
        this->plotE_hist("V_hist");

    }else if(figureName == "cut"){
        for(auto& [name, figure] : this->cutGraphs) {
            TCanvas* cc = new TCanvas(name + "_canvas", name, 0, 0, 800, 600);
            if(figure) figure->Draw("AP");
        }
        for(auto& [name, figure] : this->cutHists) {
            TCanvas* cc = new TCanvas(name + "_canvas", name, 0, 0, 900, 600);
            if(figure){
                if(name.EndsWith("2Dhist")) {figure->SetStats(0); figure->Draw("COLZ");}
                else figure->Draw("SAME");
            } 
        }
        this->plotE_hist("E_pre_hist");
        
    }else if(figureName == "stab"){
        for(auto& [name, figure] : this->stabGraphs) {
            TCanvas* cc = new TCanvas(name + "_canvas", name, 0, 0, 800, 600);
            if(figure) figure->Draw("AP");
        }
        this->plotE_hist("E_stab_hist");
    }else{
        std::cout << "myWarning: figureName should be 'raw' or 'cut'" << std::endl;
    }


}

void events::plotSomeFigs(TString figureName, TString figs){
    if(figs == ""){
        this->plotFigGroup(figureName);
    }
    if(figureName != "raw" && figureName != "cut" && figureName != "stab"){
        std::cout << "myWarning: figureName should be 'raw', 'cut', or 'stab'" << std::endl;
        return;
    }

    TObjArray *tokens = figs.Tokenize(" ");   // 按空格切分    
    for (int i = 0; i < tokens->GetEntriesFast(); i++) {
        TString figname = ((TObjString*)tokens->At(i))->String();

        if(figureName == "raw"){

            for(auto& [name, figure] : this->rawGraphs) {
                if(!name.Contains(figname)) continue;
                TCanvas* cc = new TCanvas(name + "_canvas", name, 0, 0, 800, 600);
                if(figure) figure->Draw("AP");
            }
            for(auto& [name, figure] : this->rawHists) {
                if(!name.Contains(figname)) continue;
                TCanvas* cc = new TCanvas(name + "_canvas", name, 0, 0, 900, 600);
                if(figure){
                    if(name.EndsWith("2Dhist")) {figure->SetStats(0); figure->Draw("COLZ");}
                    else figure->Draw("SAME");
                }
            }
            this->plotE_hist("V_hist");

        }else if(figureName == "cut"){
            for(auto& [name, figure] : this->cutGraphs) {
                if(!name.Contains(figname)) continue;
                TCanvas* cc = new TCanvas(name + "_canvas", name, 0, 0, 800, 600);
                if(figure) figure->Draw("AP");
            }
            for(auto& [name, figure] : this->cutHists) {
                if(!name.Contains(figname)) continue;
                TCanvas* cc = new TCanvas(name + "_canvas", name, 0, 0, 900, 600);
                if(figure){
                    if(name.EndsWith("2Dhist")) {figure->SetStats(0); figure->Draw("COLZ");}
                    else figure->Draw("SAME");
                } 
            }
            this->plotE_hist("E_pre_hist");
        }else if(figureName == "stab"){
            for(auto& [name, figure] : this->stabGraphs) {
                if(!name.Contains(figname)) continue;
                TCanvas* cc = new TCanvas(name + "_canvas", name, 0, 0, 800, 600);
                if(figure) figure->Draw("AP");
            }
            this->plotE_hist("E_stab_hist");
        }
    }

    delete tokens;
}


// create trees ==================================================================
void events::  setBranch(TString treeName)
{
    if(!this->trees[treeName]){
        std::cout << "myWarning: Tree " << treeName << " is not created" << std::endl;
        return;
    }
    if(treeName == "rawTree"){
        if(this->isSetBranchRaw) return;
        for(auto& [name, cut] : this->rawCutPara){
            cut->setBranch(this);
        }
        this->isSetBranchRaw = true;
    }else if(treeName == "cutTree"){
        if(this->isSetBranchCut) return;
        for(auto& [name, cut] : this->cutCutPara){
            cut->setBranch(this);
        }
        this->isSetBranchCut = true;
    }else{
        std::cout << "myWarning: treeName should be 'rawTree' or 'cutTree'" << std::endl;
        return;
    }
    std::cout << "myInfo: branch of " << treeName << " has set" << std::endl;
}

void events::printCut(std::map<TString, cuts*> &RCP)
{
    for(auto& [name, cut] : RCP) cut->printCut();
}

Bool_t events::isPass(std::map<TString, cuts*> &RCP)
{
    for(auto& [name, cut] : RCP){
        if(!cut->isPass()) return false;
    }
    return true;
}

void events::cancelCut(std::map<TString, cuts*> &RCP)
{
    for(auto& [name, cut] : RCP) cut->cancelCut();

}



// rawTree ----------------------------------------------------------------------------------
void events::createRawTree(Bool_t isSave)
{
    std::cout << "myInfo: start creating rawTree ... " << std::endl;

    Long64_t        MaxPos;             Double_t Minutes;
    Double_t        Baseline;           Double_t BL;
    Double_t        Amp_raw;            Double_t V_raw;
    Float_t         Amp_filtered;       Double_t V_fil;
    Long64_t        RiseTime;           Double_t RT;
    Long64_t        DecayTime;          Double_t DT;
    Double_t        TVLx;               Double_t TVL;
    Double_t        TVRx;               Double_t TVR;
    Double_t        Chi2rawx;           Double_t Chi2raw;
    Double_t        Chi2filtered;       Double_t Chi2fil;
    Double_t        amp_filterfit;      Double_t V_filfit;
    Double_t        bl_RMS;             Double_t BL_RMS;
    Double_t        bl_slope;           Double_t BL_slope;
    Double_t        correlation;        Double_t Corr;
    Double_t        amp_rawfit;         
    
    TFile *f1 = new TFile(this->folderName + "TriggerEvent.root","READ"); 
    TTree *T1 = (TTree*) f1->Get("tree1"); 
    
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

    Double_t V;
    this->cd("trees");

    if(this->trees["rawTree"]) delete this->trees["rawTree"];
    this->isSetBranchRaw = false;
    this->trees["rawTree"] = new TTree("rawTree", "Raw Data");

    this->trees["rawTree"]->Branch("V", &V);
    this->trees["rawTree"]->Branch("Minutes", &Minutes);
    this->trees["rawTree"]->Branch("BL", &BL);
    this->trees["rawTree"]->Branch("V_raw", &V_raw);
    this->trees["rawTree"]->Branch("V_fil", &V_fil);
    this->trees["rawTree"]->Branch("RT", &RT);
    this->trees["rawTree"]->Branch("DT", &DT);
    this->trees["rawTree"]->Branch("TVL", &TVL);
    this->trees["rawTree"]->Branch("TVR", &TVR);
    this->trees["rawTree"]->Branch("Chi2raw", &Chi2raw);
    this->trees["rawTree"]->Branch("Chi2fil", &Chi2fil);
    this->trees["rawTree"]->Branch("V_filfit", &V_filfit);
    this->trees["rawTree"]->Branch("BL_RMS", &BL_RMS);
    this->trees["rawTree"]->Branch("BL_slope", &BL_slope);
    this->trees["rawTree"]->Branch("Corr", &Corr);

    
	Double_t time = 0;
    Double_t RTmax = 0;             Double_t DTmax = 0;
    Double_t DTmin = 1E100;         Double_t RTmin = 1E100;
    Double_t Vmax = 0;
    Double_t BL_slope_max = 0;
    Double_t BL_RMS_max = 0;

    int n = T1->GetEntries();
	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);
		if(Amp_raw < 0 || Amp_filtered < 0 || amp_filterfit < 0 || amp_rawfit < 0) continue;
		if(RiseTime <= 0 || DecayTime <= 0) continue;

        TVL = TVLx;
        TVR = TVRx;
        Chi2raw = Chi2rawx;
        Chi2fil = Chi2filtered;
        Corr = correlation;
        V_filfit = amp_filterfit;

        V_raw = Amp_raw * this->ADC2Volt;
        V_fil = Amp_filtered * this->ADC2Volt;
        V = V_fil * amp_filterfit;

        BL = Baseline * this->ADC2Volt - 10;
        BL_RMS = bl_RMS * this->ADC2Volt * 1000;
        BL_slope = bl_slope * this->ADC2Volt * this->sampling;

        Minutes = 1.0 * MaxPos / this->sampling / 60;
        RT = 1000.0 * RiseTime/ this->sampling;
        DT = 1000.0 * DecayTime/ this->sampling; 

        this->trees["rawTree"]->Fill();

        if(RT > RTmax) RTmax = RT;
        if(DT > DTmax) DTmax = DT;
        if(RT < RTmin) RTmin = RT;
        if(DT < DTmin) DTmin = DT;
        if(V > Vmax) Vmax = V;
        if(abs(BL_slope) > BL_slope_max) BL_slope_max = abs(BL_slope);
        if(BL_RMS > BL_RMS_max) BL_RMS_max = BL_RMS;
		if(time < Minutes) time = Minutes;
	}
    f1->Close();

    this->plotP.DTmax = static_cast<Short_t>(std::ceil(DTmax/10) * 10);
    this->plotP.RTmax = static_cast<Short_t>(std::ceil(RTmax/10) * 10);
    this->plotP.DTmin = static_cast<Short_t>(std::floor(DTmin/10) * 10);
    this->plotP.RTmin = static_cast<Short_t>(std::floor(RTmin/10) * 10);
    this->plotP.Vmax  = static_cast<Short_t>(std::ceil(Vmax));
    this->plotP.BL_slope_max = static_cast<Float_t>(std::ceil(BL_slope_max));
    this->plotP.BL_RMS_max = static_cast<Float_t>(std::ceil(BL_RMS_max));
    this->plotP.bin_time = static_cast<Float_t>(1000.0/this->sampling);
    
    this->time_h = Minutes / 60;

    std::cout << "myInfo: rawTree created." << std::endl;

    TObjArray* branches = this->trees["rawTree"]->GetListOfBranches();
    for (Int_t i = 0; i < branches->GetEntriesFast(); i++) {
        TBranch* br = (TBranch*)branches->At(i);
        br->SetAddress(nullptr);
    }

    if(isSave) {
        this->saveTree("rawTree");
    }
    
}
// create raw figure ------------------------------------------------------------------------

void events::createRawFigs(Bool_t isSave, Double_t preCalibCoff)
{
    std::cout << "myInfo: start creating rawFigures ... " << std::endl;

    // this->loadTrees();
    if(!this->trees["rawTree"]){
        std::cerr << "myError: Can't read rawTree, please create rawTree first." << std::endl;
        return;
    }

    if(isSave){
        if(preCalibCoff > 0) this->preCalibCoff = preCalibCoff;
        else if(this->preCalibCoff < 0){
            std::cerr << "myError: preCalibCoff is not set !!!, please change this argument." << std::endl;
            return;
        }
    }

    this->initFigGroup("raw");
    this->setBranch("rawTree");
    std::map<TString,cuts*> &cuts = this->rawCutPara;

	int n = this->trees["rawTree"]->GetEntries();
	for(int i = 0;i < n;i ++){
		this->trees["rawTree"]->GetEntry(i);
        this->energyHists["V_hist"]->Fill(cuts["V"]->getVal());
		this->rawHists["BL_slope_hist"]->Fill(cuts["BL_slope"]->getVal());
		this->rawHists["BL_RMS_hist"]->Fill(cuts["BL_RMS"]->getVal());
		this->rawHists["DT-RT_2Dhist"]->Fill(cuts["DT"]->getVal(),cuts["RT"]->getVal());

		this->rawGraphs["Time-Baseline"]->AddPoint(cuts["Minutes"]->getVal(), cuts["BL"]->getVal());
        this->rawGraphs["TVL-TVR"]      ->AddPoint(cuts["TVL"]->getVal(), cuts["TVR"]->getVal());
		this->rawGraphs["V-RT"]         ->AddPoint(cuts["V"]->getVal(), cuts["RT"]->getVal());
		this->rawGraphs["V-DT"]         ->AddPoint(cuts["V"]->getVal(), cuts["DT"]->getVal());
		this->rawGraphs["V-Correction"] ->AddPoint(cuts["V"]->getVal(), cuts["Corr"]->getVal());
        this->rawGraphs["V-Chi2raw"]    ->AddPoint(cuts["V"]->getVal(), cuts["Chi2raw"]->getVal());
		this->rawGraphs["V-Chi2fil"]    ->AddPoint(cuts["V"]->getVal(), cuts["Chi2fil"]->getVal());
        this->rawGraphs["V-BL_slope"]   ->AddPoint(cuts["V"]->getVal(), cuts["BL_slope"]->getVal());
		this->rawGraphs["Baseline-V"]   ->AddPoint(cuts["BL"]->getVal(), cuts["V"]->getVal());
        this->rawGraphs["Baseline-RT"]  ->AddPoint(cuts["BL"]->getVal(), cuts["RT"]->getVal());
        this->rawGraphs["Baseline-DT"]  ->AddPoint(cuts["BL"]->getVal(), cuts["DT"]->getVal());
        this->rawGraphs["Time-V"]       ->AddPoint(cuts["Minutes"]->getVal(), cuts["V"]->getVal());
		this->rawGraphs["V_fil-V_raw"]  ->AddPoint(cuts["V_fil"]->getVal(), cuts["V_raw"]->getVal());
		this->rawGraphs["V-V_filfit"]   ->AddPoint(cuts["V"]->getVal(), cuts["V_filfit"]->getVal());

	}

    this->rawGraphs["Time-Baseline"]->SetTitle(";Time(min);Baseline(Volt)");
    this->rawGraphs["V-RT"]->SetTitle(";V(Volt);RiseTime(ms)");
    this->rawGraphs["V-DT"]->SetTitle(";V(Volt);DecayTime(ms)");
    this->rawGraphs["V-Correction"]->SetTitle(";V(Volt);Correlation");
    this->rawGraphs["V-Chi2raw"]->SetTitle(";V(Volt);Chi2raw");
    this->rawGraphs["V-Chi2fil"]->SetTitle(";V(Volt);Chi2fil");
    this->rawGraphs["Baseline-V"]->SetTitle(";Baseline(Volt);V(Volt)");
    this->rawGraphs["Time-V"]->SetTitle(";Time(min);V(Volt)");
    this->rawGraphs["V_fil-V_raw"]->SetTitle(";V_fil(Volt);V_raw(Volt)");
    this->rawGraphs["V-V_filfit"]->SetTitle(";V(Volt);V_filfit");
    this->rawGraphs["Baseline-RT"]->SetTitle(";Baseline(Volt);RiseTime(ms)");
    this->rawGraphs["Baseline-DT"]->SetTitle(";Baseline(Volt);DecayTime(ms)");

    Double_t stand_dev;
    stand_dev = this->rawHists["BL_slope_hist"]->GetStdDev();
    this->plotP.BL_slope_max = static_cast<Float_t>(std::ceil(stand_dev * 5));
    stand_dev = this->rawHists["BL_RMS_hist"]->GetStdDev();
    this->plotP.BL_RMS_max = static_cast<Float_t>(std::ceil(stand_dev * 10));

    std::cout << "myInfo: rawFigures created." << std::endl;

    if(isSave) this->saveFigGroup("raw");    
    
}

// cutTree ----------------------------------------------------------------------------------
void events::createCutTree(Bool_t isSave)
{
    std::cout << "myInfo: start creating cutTree ... " << std::endl;

    this->loadTrees();
    if(!this->trees["rawTree"]){
        std::cout << "myError: Can't read rawTree, please create rawTree first." << std::endl;
        return;
    }

    if(this->preCalibCoff < 0){
        std::cerr << "myError: preCalibCoff is not set, please run createRawFigs first." << std::endl;
        return;
    }
    this->setBranch("rawTree");
    this->initFigGroup("cut");

    Double_t E;
    std::map<TString, cuts*> &RCP = this->rawCutPara;
   
    if(isSave) {
        this->cd("trees");
        if(this->trees["cutTree"]) delete this->trees["cutTree"];
        this->trees["cutTree"] = new TTree("cutTree", "Cut Data");
        this->isSetBranchCut = false;
        this->trees["cutTree"]->Branch("E_pre", &E);
        this->trees["cutTree"]->Branch("Minutes",   RCP["Minutes"]->getAddress());
        this->trees["cutTree"]->Branch("RT",        RCP["RT"]->getAddress());
        this->trees["cutTree"]->Branch("DT",        RCP["DT"]->getAddress());
        
        this->trees["cutTree"]->Branch("Chi2",      RCP["Chi2fil"]->getAddress());
        this->trees["cutTree"]->Branch("Corr",      RCP["Corr"]->getAddress());
        this->trees["cutTree"]->Branch("BL",        RCP["BL"]->getAddress());
        this->trees["cutTree"]->Branch("BL_slope",  RCP["BL_slope"]->getAddress());
        this->trees["cutTree"]->Branch("BL_RMS",    RCP["BL_RMS"]->getAddress());
    }


	int n = this->trees["rawTree"]->GetEntries();
	int k = 0;
	for(int i = 0;i < n;i ++){

		this->trees["rawTree"]->GetEntry(i);
        if(!events::isPass(RCP)) continue;

        E = this->preCalibCoff * (RCP["V"]->getVal());

		this->energyHists["E_pre_hist"]->Fill(E);
		this->cutHists["BL_slope_hist"]->Fill(RCP["BL_slope"]->getVal());
		this->cutHists["BL_RMS_hist"]->Fill(RCP["BL_RMS"]->getVal());
		this->cutHists["DT-RT_2Dhist"]->Fill(RCP["DT"]->getVal(),RCP["RT"]->getVal());


		this->cutGraphs["Time-Baseline"]->AddPoint(RCP["Minutes"]->getVal(), RCP["BL"]->getVal());
		this->cutGraphs["E_pre-RT"]->AddPoint(E, RCP["RT"]->getVal());
		this->cutGraphs["E_pre-DT"]->AddPoint(E, RCP["DT"]->getVal());
		this->cutGraphs["E_pre-Correction"]->AddPoint(E, RCP["Corr"]->getVal());
        this->cutGraphs["E_pre-Chi2raw"]->AddPoint(E, RCP["Chi2raw"]->getVal());
		this->cutGraphs["E_pre-Chi2fil"]->AddPoint(E, RCP["Chi2fil"]->getVal());
		this->cutGraphs["Baseline-E_pre"]->AddPoint(RCP["BL"]->getVal(), E);
        this->cutGraphs["Time-E_pre"]->AddPoint(RCP["Minutes"]->getVal(), E);
		this->cutGraphs["V_fil-V_raw"]->AddPoint(RCP["V_fil"]->getVal(), RCP["V_raw"]->getVal());
		this->cutGraphs["E_pre-V_filfit"]->AddPoint(E, RCP["V_filfit"]->getVal());
        this->cutGraphs["Baseline-RT"]->AddPoint(RCP["BL"]->getVal(), RCP["RT"]->getVal());
        this->cutGraphs["Baseline-DT"]->AddPoint(RCP["BL"]->getVal(), RCP["DT"]->getVal());

		if(isSave) this->trees["cutTree"]->Fill();
		
		k++;
	}

    this->cutGraphs["Time-Baseline"]->SetTitle(";Time(min);Baseline(Volt)");
    this->cutGraphs["E_pre-RT"]->SetTitle(";Energy(MeV);RiseTime(ms)");
    this->cutGraphs["E_pre-DT"]->SetTitle(";Energy(MeV);DecayTime(ms)");
    this->cutGraphs["E_pre-Correction"]->SetTitle(";Energy(MeV);Correlation");
    this->cutGraphs["E_pre-Chi2raw"]->SetTitle(";Energy(MeV);Chi2raw");
    this->cutGraphs["E_pre-Chi2fil"]->SetTitle(";Energy(MeV);Chi2fil");
    this->cutGraphs["Baseline-E_pre"]->SetTitle(";Baseline(Volt);Energy(MeV)");
    this->cutGraphs["Time-E_pre"]->SetTitle(";Time(min);Energy(MeV)");
    this->cutGraphs["V_fil-V_raw"]->SetTitle(";V_fil(Volt);V_raw(Volt)");
    this->cutGraphs["E_pre-V_filfit"]->SetTitle(";Energy(MeV);V_filfit");
    this->cutGraphs["Baseline-RT"]->SetTitle(";Baseline(Volt);RiseTime(ms)");
    this->cutGraphs["Baseline-DT"]->SetTitle(";Baseline(Volt);DecayTime(ms)");

    events::printCut(RCP);
    std::cout << "myInfo: " << n << " events in rawTree." << std::endl;
    std::cout << "myInfo: " << k << " events pass cut." << std::endl;

    std::cout << "myInfo: cutTree created." << std::endl;

    if(isSave) {
        this->saveTree("cutTree");
        this->saveFigGroup("cut");
    }



}

void events::stabilize(Bool_t isSave, const stablizeParas* stabP){

    if(!stabP) stabP = &(this->stabP);
    else this->stabP = *stabP;

    std::cout << "myInfo: start stabilizing ... " << std::endl;

    this->loadTrees();
    if(!this->trees["cutTree"]){
        std::cout << "myError: Can't read cutTree, please create cutTree first." << std::endl;
        return;
    }

    this->setBranch("cutTree");
    this->initFigGroup("stab");

    Double_t Es;
    if(isSave) {
        this->cd("trees");
        if(this->trees["stabTree"]) delete this->trees["stabTree"];
        this->trees["stabTree"] = new TTree("stabTree", "stablized Energy");
        this->trees["stabTree"]->Branch("E_stab", &Es);
    }

    std::map<TString, cuts*> &RCP = this->cutCutPara;

	int n = this->trees["cutTree"]->GetEntries();
	for(int i = 0;i < n;i ++){
		this->trees["cutTree"]->GetEntry(i);
        if(!events::isPass(RCP)) continue;

        Es = RCP["E_pre"]->getVal() / (this->stabCoff[0] + this->stabCoff[1] * (RCP["BL"]->getVal()) );

        if(isSave) this->trees["stabTree"]->Fill();
        this->energyHists["E_stab_hist"]->Fill(Es);
        this->stabGraphs["E_stab-RT"]->AddPoint(Es, RCP["RT"]->getVal());
        this->stabGraphs["E_stab-DT"]->AddPoint(Es, RCP["DT"]->getVal());
        this->stabGraphs["E_stab-Correction"]->AddPoint(Es, RCP["Corr"]->getVal());
        this->stabGraphs["E_stab-Chi2"]->AddPoint(Es, RCP["Chi2"]->getVal());
        this->stabGraphs["Baseline-E_stab"]->AddPoint(RCP["BL"]->getVal(), Es);
        this->stabGraphs["BL_slope-E_stab"]->AddPoint(RCP["BL_slope"]->getVal(), Es);
        this->stabGraphs["Time-E_stab"]->AddPoint(RCP["Minutes"]->getVal(), Es);
        this->stabGraphs["BL_RMS-E_stab"]->AddPoint(RCP["BL_RMS"]->getVal(), Es);
        

        if(RCP["E_pre"]->getVal() < stabP->E_min) continue;
        if(RCP["E_pre"]->getVal() > stabP->E_max) continue;
        if(stabP->dE > 0){
            if(RCP["E_pre"]->getVal() + stabP->dE < ( this->stabCoff[0] + this->stabCoff[1] * RCP["BL"]->getVal() ) * stabP->E_stardard ) continue;
            if(RCP["E_pre"]->getVal() - stabP->dE > ( this->stabCoff[0] + this->stabCoff[1] * RCP["BL"]->getVal() ) * stabP->E_stardard ) continue;
        }
        this->stabGraphs["stab_fit"]->AddPoint(RCP["BL"]->getVal(), RCP["E_pre"]->getVal());
	}

    this->stabGraphs["stab_fit"]->SetTitle(";Baseline(Volt);Energy(MeV)");
    this->stabGraphs["stab_fit"]->SetMarkerStyle(20);
    this->stabGraphs["stab_fit"]->SetMarkerSize(0.5);

    TF1 *fstab = new TF1("Linear Law","[0] + [1] * x", -2.5 , -2.5);	
    this->stabGraphs["stab_fit"]->Fit(fstab,"R");
    this->stabCoff[0] = fstab->GetParameter(0) / stabP->E_stardard;
    this->stabCoff[1] = fstab->GetParameter(1) / stabP->E_stardard;

    if(!isSave){
        
        TCanvas *c = new TCanvas("c","c");
        this->stabGraphs["stab_fit"]->Draw("AP");
    }


    this->stabGraphs["E_stab-RT"]->SetTitle(";Energy(MeV);RiseTime(ms)");
    this->stabGraphs["E_stab-DT"]->SetTitle(";Energy(MeV);DecayTime(ms)");
    this->stabGraphs["E_stab-Correction"]->SetTitle(";Energy(MeV);Correlation");
    this->stabGraphs["E_stab-Chi2"]->SetTitle(";Energy(MeV);Chi2");
    this->stabGraphs["Baseline-E_stab"]->SetTitle(";Baseline(Volt);Energy(MeV)");
    this->stabGraphs["Time-E_stab"]->SetTitle(";Time(min);Energy(MeV)");
    this->stabGraphs["BL_slope-E_stab"]->SetTitle(";BL_slope(Volt/ms);Energy(MeV)");
    this->stabGraphs["BL_RMS-E_stab"]->SetTitle(";BL_RMS(Volt);Energy(MeV)");



    if(isSave){
        this->saveTree("stabTree");
        this->saveFigGroup("stab");
    }


}

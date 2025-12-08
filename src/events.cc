#include "events.hh"
#include "cuts.hh"

#include <iostream>
#include <fstream>

#include "TFile.h"
#include "TCanvas.h"
#include "TDictionary.h"
#include "TH2D.h"


ClassImp(events);


// Constructor ============================================================
events::events()
{
    this->rawCutPara["V"]           = new cuts("V", "rawTree");
    this->rawCutPara["Minutes"]     = new cuts("Minutes", "rawTree"); 
    this->rawCutPara["BL"]          = new cuts("BL", "rawTree");       // V
    this->rawCutPara["V_raw"]       = new cuts("V_raw", "rawTree");
    this->rawCutPara["V_fil"]       = new cuts("V_fil", "rawTree");
    this->rawCutPara["RT"]          = new cuts("RT", "rawTree");       // ms
    this->rawCutPara["DT"]          = new cuts("DT", "rawTree");       // ms
    this->rawCutPara["TVL"]         = new cuts("TVL", "rawTree");       
    this->rawCutPara["TVR"]         = new cuts("TVR", "rawTree");
    this->rawCutPara["Chi2raw"]     = new cuts("Chi2raw", "rawTree");
    this->rawCutPara["Chi2fil"]     = new cuts("Chi2fil", "rawTree");
    this->rawCutPara["V_rawfit"]    = new cuts("V_rawfit", "rawTree");
    this->rawCutPara["V_filfit"]    = new cuts("V_filfit", "rawTree");
    this->rawCutPara["BL_RMS"]      = new cuts("BL_RMS", "rawTree");   // mV
    this->rawCutPara["BL_slope"]    = new cuts("BL_slope", "rawTree"); // mV/s
    this->rawCutPara["Corr"]        = new cuts("Corr", "rawTree");

    this->cutCutPara["E"]               = new cuts("E", "cutTree");
    this->cutCutPara["BL"]              = new cuts("BL", "cutTree");
    this->cutCutPara["Minutes"]         = new cuts("Minutes", "cutTree");
    this->cutCutPara["DT"]              = new cuts("DT", "cutTree");
    this->cutCutPara["RT"]              = new cuts("RT", "cutTree");
    this->cutCutPara["BL_RMS"]          = new cuts("BL_RMS", "cutTree");
    this->cutCutPara["Corr"]            = new cuts("Corr", "cutTree");
    this->cutCutPara["chi2"]            = new cuts("chi2", "cutTree");
    this->cutCutPara["BL_slope"]        = new cuts("BL_slope", "cutTree");

    this->rawGraphs["Time-Baseline"] = new TGraph();
    this->rawGraphs["E-RT"]          = new TGraph();
    this->rawGraphs["E-DT"]          = new TGraph();
    this->rawGraphs["E-Corr"]        = new TGraph();
    this->rawGraphs["E-Chi2raw"]     = new TGraph(); 
    this->rawGraphs["E-Chi2fil"]     = new TGraph();
    this->rawGraphs["Baseline-E"]    = new TGraph();
    this->rawGraphs["Minutes-E"]     = new TGraph();
    this->rawGraphs["V_fil-V_raw"]   = new TGraph();
    this->rawGraphs["E-V_filfit"]    = new TGraph();
    this->rawGraphs["Baseline-RT"]   = new TGraph();
    this->rawGraphs["Baseline-DT"]   = new TGraph();

    this->energyHists["V_hist"] = nullptr;
    this->energyHists["E_pre_hist"] = nullptr;
    this->energyHists["E_stab_hist"] = nullptr;
    this->energyHists["E_calib_hist"] = nullptr;

    this->rawHists["BL_slope_hist"] = nullptr;
    this->rawHists["BL_RMS_hist"] = nullptr;
    this->rawHists["DT-RT_2Dhist"] = nullptr;

    this->cutHists["BL_slope_hist"] = nullptr;
    this->cutHists["BL_RMS_hist"] = nullptr;
    this->cutHists["DT-RT_2Dhist"] = nullptr;

}

events::events(TString folderName, Int_t sampling, Double_t ADC2Volt) : events()
{
    this->initObj(folderName, sampling, ADC2Volt);
}

// Initialize object ======================================================
void events::initObj(TString folderName, Int_t sampling, Double_t ADC2Volt)
{
    this->folderName = folderName;
    this->objFileName = folderName + "../objData.root";
    this->sampling = sampling;
    this->ADC2Volt = ADC2Volt;

    std::ifstream paraFile(folderName + "paralist.txt", std::ios::in);
    if(!paraFile.is_open())
    {
        std::cerr << "Error: cannot open file " << folderName + "paralist.txt" << std::endl;
        return;
    }

    std::string dummy;
    getline(paraFile, dummy);
    getline(paraFile, dummy);

    this->BINFileName = dummy;
    paraFile >> this->winLength >> this->sampling >> this->maxPos >> this->baseRange[0] >> this->baseRange[1];

    paraFile.close();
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
void events::closeFile()
{
    if(this->objFile) this->objFile->Close();
    delete this->objFile;
    this->objFile = nullptr;
}

// Destructor ===================================================================================
events::~events()
{
    for(auto& [name, tree] : this->trees) delete tree;
    for(auto& [name, cut] : this->rawCutPara) delete cut;
    for(auto& [name, cut] : this->cutCutPara) delete cut;
    for(auto& [name, figure] : this->rawGraphs) delete figure;
    for(auto& [name, figure] : this->cutGraphs) delete figure;
    for(auto& [name, hist] : this->rawHists) delete hist;
    for(auto& [name, hist] : this->cutHists) delete hist;
    for(auto& [name, hist] : this->energyHists) delete hist;
    // if(this->stabFit) delete this->stabFit;
    // if(this->calibFit) delete this->calibFit;

    this->closeFile();
}


// Save and Load Object ===================================================================================
void events::cd(TString dirName)
{
    if(!this->objFile) {
        std::cout << "Please open file first" << std::endl;
        return;
    }
    if(dirName != "/"){
        TDirectory *dir = objFile->GetDirectory(dirName);
        if(!dir) dir = objFile->mkdir(dirName);
    }
    this->objFile->cd(dirName);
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
    for(auto& [name, hist] : newEvents->rawHists) hist = nullptr;
    for(auto& [name, hist] : newEvents->cutHists) hist = nullptr;
    for(auto& [name, hist] : newEvents->energyHists) hist = nullptr;

    newEvents->isSetRawBranch = false;
    newEvents->isSetCutBranch = false;

    newEvents->stabFit = nullptr;
    newEvents->calibFit = nullptr;

    return newEvents;
}

void events::saveObj(Bool_t isSaveAll)
{
    this->openFile();
    this->cd("cuts/rawCutPara");
    for (const auto& [name, cut] : this->rawCutPara) cut->Write(name,TObject::kOverwrite);
    this->cd("cuts/cutCutPara");
    for (const auto& [name, cut] : this->cutCutPara) cut->Write(name,TObject::kOverwrite);

    if(isSaveAll){
        if(this->trees["rawTree"]) this->saveTree("rawTree");
        if(this->trees["cutTree"]) this->saveTree("cutTree");
        if(this->energyHists["V_hist"]) this->saveFigGroup("raw");
        if(this->energyHists["E_stab_hist"]) this->saveFigGroup("cut");
    }
    
    events* newEvents = this->copyNullObj();
    this->cd();
    newEvents->Write("obj", TObject::kOverwrite);
    delete newEvents;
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
}

void events::saveFigGroup(TString figureName)
{   
    this->openFile();
    this->cd("figures/");
    if(figureName == "raw"){
        this->cd("rawGraphs");
        for(auto& [name, figure] : this->rawGraphs) if(figure) figure->Write(name,TObject::kOverwrite);
        this->cd("rawHists");
        for(auto& [name, figure] : this->rawHists)  if(figure) figure->Write(name,TObject::kOverwrite);
        this->cd("energyHists");
        auto& fig1 = this->energyHists["V_hist"];
        if(fig1) fig1->Write("V_hist", TObject::kOverwrite);
        auto& fig2 = this->energyHists["E_pre_hist"];
        if(fig2) fig2->Write("E_pre_hist", TObject::kOverwrite);
        
    }else if(figureName == "cut"){
        this->cd("cutGraphs");
        for(auto& [name, figure] : this->cutGraphs) {
            if(!figure) delete figure;
            else figure = new TGraph();
        }
        this->cd("cutHists");
        for(auto& [name, figure] : this->cutHists) {
            if(!figure) delete figure;
            else figure = nullptr;
        }
        this->cd("energyHists");
        auto& fig3 = this->energyHists["E_stab_hist"];
        if(fig3) fig3->Write("E_stab_hist", TObject::kOverwrite);
    }else{
        std::cout << "myWarning: figureName should be 'raw' or 'cut'" << std::endl;
    }
}


void events::loadObj()
{
    this->openFile();
    this->cd();
    for (auto& [name, cut] : this->rawCutPara)
    {
        cut = (cuts*)this->objFile->Get("cuts/rawCutPara/" + name);
        if(!cut) cut = new cuts(name,"rawTree");
    }
    for (auto& [name, cut] : this->cutCutPara)
    {
        cut = (cuts*)this->objFile->Get("cuts/cutCutPara/" + name);
        if(!cut) cut = new cuts(name,"cutTree");
    }
    this->loadFigures();
    this->loadTrees();
    if(this->trees["rawTree"]) this->setBranch("rawTree");
    if(this->trees["cutTree"]) this->setBranch("cutTree");

}
void events::loadTrees()
{
    for(auto& [name, tree] : this->trees){
        tree = (TTree*)this->objFile->Get("trees/" + name);
        if(!tree) tree = nullptr;
    }
}

void events::loadFigures()
{
    for(auto& [name, figure] : this->rawGraphs){
        figure = (TGraph*)this->objFile->Get("figures/rawGraphs/" + name);
        if(!figure) figure = nullptr;
    }
    for(auto& [name, figure] : this->cutGraphs){
        figure = (TGraph*)this->objFile->Get("figures/cutGraphs/" + name);
        if(!figure) figure = nullptr;
    }
    for(auto& [name, figure] : this->rawHists){
        figure = (TH1*)this->objFile->Get("figures/rawHists/" + name);
        if(!figure) figure = nullptr;
    }
    for(auto& [name, figure] : this->cutHists){
        figure = (TH1*)this->objFile->Get("figures/cutHists/" + name);
        if(!figure) figure = nullptr;
    }
    for(auto& [name, figure] : this->energyHists){
        figure = (TH1*)this->objFile->Get("figures/energyHists/" + name);
        if(!figure) figure = nullptr;
    }
}
// Figure ==============================================================================
void events::clearFigGroup(TString figureName)
{
    if(figureName == "raw"){
        for(auto& [name, figure] : this->rawGraphs) {
            if(figure) delete figure; figure = new TGraph();
        }
        for(auto& [name, figure] : this->rawHists) {
            if(figure) delete figure; figure = nullptr;
        }
        auto& fig1 = this->energyHists["V_hist"];     if(fig1) delete fig1; fig1 = nullptr;
        auto& fig2 = this->energyHists["E_pre_hist"]; if(fig2) delete fig2; fig2 = nullptr;
    }else if(figureName == "cut"){
        for(auto& [name, figure] : this->cutGraphs) {
            if(figure) delete figure; figure = new TGraph();
        }
        for(auto& [name, figure] : this->cutHists) {
            if(figure) delete figure; figure = nullptr;
        }
        auto& fig = this->energyHists["E_stab_hist"]; if(fig) delete fig; fig = nullptr;
    }else{
        std::cout << "myWarning: figureName should be 'raw' or 'cut'" << std::endl;
    }
}

void events::plotFigGroup(TString figureName){

    if(figureName == "raw"){
        for(auto& [name, figure] : this->rawGraphs) {
            TCanvas *cc = new TCanvas(name + "_canvas", name, 0, 0, 800, 600);
            if(figure) figure->Draw("AP");
        }
        for(auto& [name, figure] : this->rawHists) {
            TCanvas *cc = new TCanvas(name + "_canvas", name, 0, 0, 900, 600);
            if(figure){
                if(name.EndsWith("2Dhist")) figure->Draw("COLZ");
                else figure->Draw("SAME");
            }
        }
        TCanvas *c1 = new TCanvas("V_hist_canvas", "V_hist", 0, 0,1000, 600);
        this->energyHists["V_hist"]-> Draw("SAME");
        c1->SetLogy();
        TCanvas *c2 = new TCanvas("E_pre_hist_canvas", "E_pre_hist", 0, 0,1000, 600);
        this->energyHists["E_pre_hist"]-> Draw("SAME");
        c2->SetLogy();
    }else if(figureName == "cut"){
        for(auto& [name, figure] : this->cutGraphs) {
            TCanvas *cc = new TCanvas(name + "_canvas", name, 0, 0, 800, 600);
            if(figure) figure->Draw("AP");
        }
        for(auto& [name, figure] : this->cutHists) {
            TCanvas *cc = new TCanvas(name + "_canvas", name, 0, 0, 900, 600);
            if(figure){
                if(name.EndsWith("2Dhist")) figure->Draw("COLZ");
                else figure->Draw("SAME");
            } 
        }
        TCanvas *c1 = new TCanvas("E_stab_hist_canvas", "E_stab_hist", 0, 0,1000, 600);
        this->energyHists["E_stab_hist"]-> Draw("SAME");
        c1->SetLogy();
    }else{
        std::cout << "myWarning: figureName should be 'raw' or 'cut'" << std::endl;
    }

}


// create trees ==================================================================
void events::setBranch(TString treeName)
{
    if(!this->trees[treeName]){
        std::cout << "myWarning: Tree " << treeName << " is not created" << std::endl;
        return;
    }
    if(treeName == "rawTree"){
        if(this->isSetRawBranch) return;
        for(auto& [name, cut] : this->rawCutPara){
            cut->setBranch(this);
        }
        this->isSetRawBranch = true;
    }else if(treeName == "cutTree"){
        if(this->isSetCutBranch) return;
        for(auto& [name, cut] : this->cutCutPara){
            cut->setBranch(this);
        }
        this->isSetCutBranch = true;
    }else{
        std::cout << "myWarning: treeName should be 'rawTree' or 'cutTree'" << std::endl;
    }
}

void events::printCut(std::map<TString, cuts*> &cutPara)
{
    for(auto& [name, cut] : cutPara) cut->printCut();
}

Bool_t events::isPass(std::map<TString, cuts*> &cutPara)
{
    for(auto& [name, cut] : cutPara){
        if(!cut->isPass()) return false;
    }
    return true;
}

// rawTree ----------------------------------------------------------------------------------
void events::createRawTree(Bool_t isSave)
{

    Long64_t        MaxPos;             Double_t Minutes;
    Double_t        Baseline;           Double_t BL;
    Double_t        Amp_raw;            Double_t V_raw;
    Float_t         Amp_filtered;       Double_t V_fil;
    Long64_t        RiseTime;           Double_t RT;
    Long64_t        DecayTime;          Double_t DT;
    Double_t        TVL;    
    Double_t        TVR; 
    Double_t        Chi2raw;            
    Double_t        Chi2filtered;       
    Double_t        amp_rawfit;         
    Double_t        bl_rawfit;          
    Double_t        lstsq_rawfit; 
    Double_t        amp_filterfit;      
    Double_t        bl_filterfit;       
    Double_t        lstsq_filterfit; 
    Double_t        bl_RMS;             Double_t BL_RMS;
    Double_t        bl_slope;           Double_t BL_slope;
    Double_t        bl_chi2;            
    Double_t        correlation;    
    
    TFile *f1 = new TFile(this->folderName + "TriggerEvent.root","READ"); 
    TTree *T1 = (TTree*) f1->Get("tree1"); 
    
    T1->SetBranchAddress("MaxPos", &MaxPos); 
    T1->SetBranchAddress("Baseline", &Baseline); 
    T1->SetBranchAddress("Amp_raw", &Amp_raw); 
    T1->SetBranchAddress("Amp_filtered", &Amp_filtered); 
    T1->SetBranchAddress("RiseTime", &RiseTime); 
    T1->SetBranchAddress("DecayTime", &DecayTime); 
    T1->SetBranchAddress("TVL", &TVL); 
    T1->SetBranchAddress("TVR", &TVR); 
    T1->SetBranchAddress("Chi2raw", &Chi2raw); 
    T1->SetBranchAddress("Chi2filtered", &Chi2filtered); 
    T1->SetBranchAddress("amp_rawfit", &amp_rawfit); 
    T1->SetBranchAddress("bl_rawfit", &bl_rawfit); 
    T1->SetBranchAddress("lstsq_rawfit", &lstsq_rawfit); 
    T1->SetBranchAddress("amp_filterfit", &amp_filterfit); 
    T1->SetBranchAddress("bl_filterfit", &bl_filterfit); 
    T1->SetBranchAddress("lstsq_filterfit", &lstsq_filterfit); 
    T1->SetBranchAddress("bl_RMS", &bl_RMS); 
    T1->SetBranchAddress("bl_slope", &bl_slope); 
    T1->SetBranchAddress("bl_chi2", &bl_chi2); 
    T1->SetBranchAddress("correlation", &correlation);

    Double_t V;
    this->cd("trees");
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
    this->trees["rawTree"]->Branch("Chi2fil", &Chi2filtered);
    this->trees["rawTree"]->Branch("V_rawfit", &amp_rawfit);
    this->trees["rawTree"]->Branch("V_filfit", &amp_filterfit);
    this->trees["rawTree"]->Branch("BL_RMS", &bl_RMS);
    this->trees["rawTree"]->Branch("BL_slope", &bl_slope);
    this->trees["rawTree"]->Branch("Corr", &correlation);


    int n = T1->GetEntries();
	Double_t time = 0;
    Double_t RTmax = 0;             Double_t DTmax = 0;
    Double_t DTmin = 1E100;         Double_t RTmin = 1E100;
    Double_t Vmax = 0;
    Double_t BL_slope_max = - 1E100; Double_t BL_slope_min = 1E100;
    Double_t BL_RMS_max = 0;

	for(int i = 0;i < n;i ++){
		T1->GetEntry(i);
		if(Amp_raw < 0 || Amp_filtered < 0 || amp_filterfit < 0 || amp_rawfit < 0) continue;
		if(RiseTime <= 0 || DecayTime <= 0) continue;

        V_raw = Amp_raw * this->ADC2Volt;
        V_fil = Amp_filtered * this->ADC2Volt;
        V = V_fil * amp_filterfit;

        BL = Baseline * this->ADC2Volt - 10;
        BL_RMS = bl_RMS * this->ADC2Volt * 1000;
        BL_slope = bl_slope * this->ADC2Volt * this->sampling;

        Minutes = 1.0 * MaxPos / this->sampling / 60;
        RT = 1.0 * RiseTime/this->sampling;
        DT = 1.0 * DecayTime/this->sampling; 

        this->trees["rawTree"]->Fill();

        if(RT > RTmax) RTmax = RT;
        if(DT > DTmax) DTmax = DT;
        if(RT < RTmin) RTmin = RT;
        if(DT < DTmin) DTmin = DT;
        if(V > Vmax) Vmax = V;
        if(BL_slope > BL_slope_max) BL_slope_max = BL_slope;
        if(BL_slope < BL_slope_min) BL_slope_min = BL_slope;
        if(BL_RMS > BL_RMS_max) BL_RMS_max = BL_RMS;
		if(time < Minutes) time = Minutes;
	}

    this->plotP.DTmax = static_cast<Short_t>(std::ceil(DTmax/10) * 10);
    this->plotP.RTmax = static_cast<Short_t>(std::ceil(RTmax/10) * 10);
    this->plotP.DTmin = static_cast<Short_t>(std::floor(DTmin/10) * 10);
    this->plotP.RTmin = static_cast<Short_t>(std::floor(RTmin/10) * 10);
    this->plotP.Vmax  = static_cast<Short_t>(std::ceil(Vmax));
    this->plotP.BL_slope_max = static_cast<Float_t>(std::ceil(BL_slope_max));
    this->plotP.BL_slope_min = static_cast<Float_t>(std::floor(BL_slope_min));
    this->plotP.BL_RMS_max = static_cast<Float_t>(std::ceil(BL_RMS_max));

    this->plotP.bin_time = static_cast<Float_t>(1000.0/this->sampling);


    this->time_h = Minutes / 60;
    if(isSave) {
        this->saveTree("rawTree");
    }

}

// cutTree ----------------------------------------------------------------------------------
void events::createCutTree(Bool_t isSave)
{
    this->loadTrees();
    if(!this->trees["rawTree"]){
        std::cout << "myError: Can't read rawTree, please create rawTree first." << std::endl;
        return;
    }
    this->setBranch("rawTree");
    
    Double_t E;
    std::map<TString, cuts*> &cutPara = this->rawCutPara;
    if(isSave) {
        this->cd("trees");
        this->trees["cutTree"] = new TTree("cutTree", "Cut Data");
        this->trees["cutTree"]->Branch("E", &E);
        this->trees["cutTree"]->Branch("Minutes",   cutPara["Minutes"]->getAddress());
        this->trees["cutTree"]->Branch("RT",        cutPara["RT"]->getAddress());
        this->trees["cutTree"]->Branch("DT",        cutPara["DT"]->getAddress());
        
        this->trees["cutTree"]->Branch("Chi2",      cutPara["Chi2fil"]->getAddress());
        this->trees["cutTree"]->Branch("Corr",      cutPara["Corr"]->getAddress());
        this->trees["cutTree"]->Branch("BL",        cutPara["BL"]->getAddress());
        this->trees["cutTree"]->Branch("BL_slope",  cutPara["BL_slope"]->getAddress());
        this->trees["cutTree"]->Branch("BL_RMS",    cutPara["BL_RMS"]->getAddress());
    }

    plotParas &pP = this->plotP;
    this->clearFigGroup("raw");
    this->energyHists["V_hist"] = new TH1D("V_hist",";V(Volt);Counts",
        static_cast<Int_t>(pP.Vmax/pP.bin_V),0,pP.Vmax);
    this->energyHists["E_pre_hist"] = new TH1D("E_pre_hist",";Energy(MeV);Counts",
        static_cast<Int_t>(pP.Emax/pP.bin_E),0,pP.Emax);
    this->rawHists["BL_slope_hist"] = new TH1D("BL_slope_hist",";Baseline Slope(V/s);Counts",
        static_cast<Int_t>((pP.BL_slope_max-pP.BL_slope_min)/pP.bin_BLslope), pP.BL_slope_min, pP.BL_slope_max);
    this->rawHists["BL_RMS_hist"] = new TH1D("BL_RMS_hist",";Baseline RMS(mV);Counts",
        static_cast<Int_t>(pP.BL_RMS_max/pP.bin_BLRMS),0,pP.BL_RMS_max);
    this->rawHists["DT-RT_2Dhist"] = new TH2D("DT-RT_2Dhist",";DecayTime(ms);RiseTime(ms)",
        static_cast<Int_t>(pP.DTmax/pP.bin_time),pP.DTmin,pP.DTmax, 
        static_cast<Int_t>(pP.RTmax/pP.bin_time),pP.RTmin,pP.RTmax);

	int n = this->trees["rawTree"]->GetEntries();
	int k = 0;
	for(int i = 0;i < n;i ++){

		this->trees["rawTree"]->GetEntry(i);
        if(!events::isPass(cutPara)) continue;

        E = this->preCalibCoff * (cutPara["V"]->getVal());

        this->energyHists["V_hist"]->Fill(cutPara["V"]->getVal());
		this->energyHists["E_pre_hist"]->Fill(E);
		this->rawHists["BL_slope_hist"]->Fill(cutPara["BL_slope"]->getVal());
		this->rawHists["BL_RMS_hist"]->Fill(cutPara["BL_RMS"]->getVal());
		this->rawHists["DT-RT_2Dhist"]->Fill(cutPara["DT"]->getVal(),cutPara["RT"]->getVal());


		this->rawGraphs["Time-Baseline"]->AddPoint(cutPara["Minutes"]->getVal(), cutPara["BL"]->getVal());
		this->rawGraphs["E-RT"]->AddPoint(E, cutPara["RT"]->getVal());
		this->rawGraphs["E-DT"]->AddPoint(E, cutPara["DT"]->getVal());
		this->rawGraphs["E-Corr"]->AddPoint(E, cutPara["Corr"]->getVal());
        this->rawGraphs["E-Chi2raw"]->AddPoint(E, cutPara["Chi2raw"]->getVal());
		this->rawGraphs["E-Chi2fil"]->AddPoint(E, cutPara["Chi2fil"]->getVal());
		this->rawGraphs["Baseline-E"]->AddPoint(cutPara["BL"]->getVal(), E);
        this->rawGraphs["Minutes-E"]->AddPoint(cutPara["Minutes"]->getVal(), E);
		this->rawGraphs["V_fil-V_raw"]->AddPoint(cutPara["V_fil"]->getVal(), cutPara["V_raw"]->getVal());
		this->rawGraphs["E-V_filfit"]->AddPoint(E, cutPara["V_filfit"]->getVal());
        this->rawGraphs["Baseline-RT"]->AddPoint(cutPara["BL"]->getVal(), cutPara["RT"]->getVal());
        this->rawGraphs["Baseline-DT"]->AddPoint(cutPara["BL"]->getVal(), cutPara["DT"]->getVal());

		if(isSave) this->trees["cutTree"]->Fill();
		
		k++;
	}

    this->rawGraphs["Time-Baseline"]->SetTitle(";Time(h);Baseline(Volt)");
    this->rawGraphs["E-RT"]->SetTitle(";Energy(MeV);RiseTime(ms)");
    this->rawGraphs["E-DT"]->SetTitle(";Energy(MeV);DecayTime(ms)");
    this->rawGraphs["E-Corr"]->SetTitle(";Energy(MeV);Correlation");
    this->rawGraphs["E-Chi2raw"]->SetTitle(";Energy(MeV);Chi2raw");
    this->rawGraphs["E-Chi2fil"]->SetTitle(";Energy(MeV);Chi2fil");
    this->rawGraphs["Baseline-E"]->SetTitle(";Baseline(Volt);Energy(MeV)");
    this->rawGraphs["Minutes-E"]->SetTitle(";Time(h);Energy(MeV)");
    this->rawGraphs["V_fil-V_raw"]->SetTitle(";V_fil(Volt);V_raw(Volt)");
    this->rawGraphs["E-V_filfit"]->SetTitle(";Energy(MeV);V_filfit");
    this->rawGraphs["Baseline-RT"]->SetTitle(";Baseline(Volt);RiseTime(ms)");
    this->rawGraphs["Baseline-DT"]->SetTitle(";Baseline(Volt);DecayTime(ms)");


    if(isSave) {
        this->saveTree("cutTree");
        this->saveFigGroup("raw");
    }

    events::printCut(cutPara);
    std::cout << "myInfo: " << n << " events in rawTree." << std::endl;
    std::cout << "myInfo: " << k << " events pass cut." << std::endl;
    
}

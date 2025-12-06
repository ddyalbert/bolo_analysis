#include "events.hh"

#include <iostream>
#include <fstream>
#include "TFile.h"

ClassImp(events);


// Constructor ===================================================================================
events::events()
{

    // this->rawCutPara["MaxPos"]          = new cutPara<Long64_t>("MaxPos", "rawTree");
    // this->rawCutPara["Baseline"]        = new cutPara<Double_t>("Baseline", "rawTree");
    // this->rawCutPara["Amp_raw"]         = new cutPara<Double_t>("Amp_raw", "rawTree");
    // this->rawCutPara["Amp_filtered"]    = new cutPara<Float_t>("Amp_filtered", "rawTree");
    // this->rawCutPara["RiseTime"]        = new cutPara<Short_t>("RiseTime", "rawTree");
    // this->rawCutPara["DecayTime"]       = new cutPara<Short_t>("DecayTime", "rawTree");
    // this->rawCutPara["TVL"]             = new cutPara<Double_t>("TVL", "rawTree");
    // this->rawCutPara["TVR"]             = new cutPara<Double_t>("TVR", "rawTree");
    // this->rawCutPara["Chi2raw"]         = new cutPara<Double_t>("Chi2raw", "rawTree");
    // this->rawCutPara["Chi2filtered"]    = new cutPara<Double_t>("Chi2filtered", "rawTree");
    // this->rawCutPara["amp_rawfit"]      = new cutPara<Double_t>("amp_rawfit", "rawTree");    
    // this->rawCutPara["bl_rawfit"]       = new cutPara<Double_t>("bl_rawfit", "rawTree");
    // this->rawCutPara["lstsq_rawfit"]    = new cutPara<Double_t>("lstsq_rawfit", "rawTree");
    // this->rawCutPara["amp_filterfit"]   = new cutPara<Double_t>("amp_filterfit", "rawTree");
    // this->rawCutPara["bl_filterfit"]    = new cutPara<Double_t>("bl_filterfit", "rawTree");
    // this->rawCutPara["lstsq_filterfit"] = new cutPara<Double_t>("lstsq_filterfit", "rawTree");
    // this->rawCutPara["bl_RMS"]          = new cutPara<Double_t>("bl_RMS", "rawTree");
    // this->rawCutPara["bl_slope"]        = new cutPara<Double_t>("bl_slope", "rawTree");
    // this->rawCutPara["bl_chi2"]         = new cutPara<Double_t>("bl_chi2", "rawTree");
    // this->rawCutPara["correlation"]     = new cutPara<Double_t>("correlation", "rawTree");

    // this->cutCutPara["BL_V"]            = new cutPara<Double_t>("BL_V", "cutTree");
    // this->cutCutPara["T_min"]           = new cutPara<Double_t>("T_min", "cutTree");
    // this->cutCutPara["DT"]              = new cutPara<Double_t>("DT", "cutTree");
    // this->cutCutPara["RT"]              = new cutPara<Double_t>("RT", "cutTree");
    // this->cutCutPara["BL_RMS"]          = new cutPara<Double_t>("BL_RMS", "cutTree");
    // this->cutCutPara["correlation"]     = new cutPara<Double_t>("correlation", "cutTree");
    // this->cutCutPara["chi2"]            = new cutPara<Double_t>("chi2", "cutTree");
    // this->cutCutPara["BL_slope"]        = new cutPara<Double_t>("BL_slope", "cutTree");

}

events::events(TString folderName) : events()
{
    this->initObj(folderName);
    
}

// Initialize object ===================================
void events::initObj(TString folderName)
{
    this->folderName = folderName;

    std::ifstream paraFile(folderName + "paralist.txt", std::ios::in);
    if(!paraFile.is_open())
    {
        std::cerr << "Error: cannot open file " << folderName + "paralist.txt" << std::endl;
        return;
    }

    std::string dummy;
    getline(paraFile, dummy);
    getline(paraFile, dummy);

    this->BINFile = dummy;
    paraFile >> this->winLength >> this->sampling >> this->maxPos >> this->baseRange[0] >> this->baseRange[1];

    paraFile.close();

}

TTree* &events::getTree(TString treeName)
{

    if( treeName == "rawTree") return this->rawTree;
    if( treeName == "cutTree") return this->cutTree;
    if( treeName == "preE") return this->preE;
    if( treeName == "stabE") return this->stabE;
    if( treeName == "calibE") return this->calibE;

    std::cerr << "Error: tree name " << treeName << " not found" << std::endl;
    return this->rawTree;

}




// Destructor ===================================================================================
events::~events()
{
    for(auto it : this->rawCutPara) delete it.second;
    for(auto it : this->cutCutPara) delete it.second;

}




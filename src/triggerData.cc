#include "triggerData.hh"

#include <iostream>
#include <fstream>
#include "TFile.h"

ClassImp(triggerData);

triggerData::triggerData(TString folderName)
{
    this->initObj(folderName);
}

// Initialize object ===================================
void triggerData::initObj(TString folderName)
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









// Save object =========================================
void triggerData::saveObj()
{
    TFile *objFile = new TFile("./objInfo.root", "RECREATE");
    objFile->WriteObject(this, "triggerData");
    objFile->Close();
}




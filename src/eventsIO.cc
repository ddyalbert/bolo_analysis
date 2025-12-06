#include "events.hh"

#include "TFile.h"
#include "TDictionary.h"

ClassImp(events);

void events::saveObj()
{
    TFile *objFile = new TFile(this->objFileName, "UPDATE"); 
    TDirectory *dir = objFile->GetDirectory("rawCutPara");
    if (!dir) dir = objFile->mkdir("rawCutPara");
    objFile->cd("rawCutPara");
    for (const auto& [name, cut] : this->rawCutPara)
    {
        cut->Write();
    }
    

}


// void events::loadObj()
// {
//     TFile *objFile = new TFile(this->folderName + "../objInfo.root", "READ");
//     objFile->Close();
// }

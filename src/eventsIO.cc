#include "events.hh"

#include "TFile.h"

ClassImp(events);



void events::saveObj()
{
    TFile *objFile = new TFile(this->folderName + "../objInfo.root", "UPDATE");
    objFile->WriteObject(this, "events");
    objFile->Close();
}


void events::loadObj()
{
    TFile *objFile = new TFile(this->folderName + "../objInfo.root", "READ");
    objFile->Close();
}

#include "events.hh"
// #include "cuts.hh"
#include "TFile.h"
#include "TDictionary.h"


#ifndef MYFOLDERNAME

// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_CS_1116/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_WTh_CS_1115/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/Background_CS/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_ustcBox_1118/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_OS_1123/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_1101/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN19/Background_biasCorr_0412/data/" 	
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/" 
#define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1202_4days/data/"
#endif



void tt()
{
    TFile *f = new TFile("./objInfo.root", "UPDATE");

    TDirectory *dir = f->GetDirectory("rawCutPara");

     // TFile *f = new TFile("test.root", "recreate");
    // td.rawTree->Write();
    // f->Close();
}
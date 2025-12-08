#include "events.hh"
#include "cuts.hh"
#include "TFile.h"
#include "TDictionary.h"
#include <iostream>
#include "TCanvas.h"


#ifndef MYFOLDERNAME

static events* myEvents;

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


#ifndef READOBJ
#define READOBJ\

#endif
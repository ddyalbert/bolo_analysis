#include "events.hh"
#include "cuts.hh"
#include "Efit.hh"
#include "TFile.h"
#include <iostream>
#include "TParameter.h"


#ifndef __funcs__
#define __funcs__

void saveAddress(events* ev)
{
    TFile f(".address.root", "RECREATE");
    Long64_t addr = reinterpret_cast<Long64_t>(ev);
    TParameter<Long64_t> p("eventsAddress", addr);
    p.Write();
    f.Close();

}

events* loadAddress() {
    TFile f(".address.root");
    if (f.IsZombie()) return nullptr;

    TParameter<Long64_t>* p = (TParameter<Long64_t>*)f.Get("eventsAddress");
    if (!p) return nullptr;

    Long64_t addr = p->GetVal();
    events* ptr = reinterpret_cast<events*>(addr);
    f.Close();
    return ptr;
}

// static const TString rootFile = "WTh_CS_WP_ustcBox_1121";
// static const TString rootFile = "NTD_CS_1116";
// static const TString rootFile = "NTD_WTh_CS_1115";
// static const TString rootFile = "WTh_CS_ustcBox_1118";
// static const TString rootFile = "WTh_CS_WP_ustcBox_1202_2k_1210";
// static const TString rootFile = "WTh_CS_WP_ustcBox_1202_5k_1211";
static const TString rootFile = "WTh_CS_WP_ustcBox_1121";

// static const TString rootFile = "WTh_CS_WP_ustcBox_1202_4days";

static const TString folderName = "/mnt/wsl/disk/bolometer/Data/RUN33/" + rootFile + "/data/";

static events* ee;


#endif






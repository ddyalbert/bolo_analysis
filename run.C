#include "setting.h"
#include "TROOT.h"

bool eventsLoaded = false;

void changeCut(std::map<TString, cuts*>& cuts);
void run()
{

    if(!eventsLoaded)
    {
        TFile *f1 = new TFile("./tt.root","READ");
        myEvents = (events*)f1->Get("obj");
        f1->Close();
        delete f1;
        myEvents->loadObj();
        std::cout << "Events loaded" <<std::endl;
        eventsLoaded = true;
    }






    changeCut(myEvents->rawCutPara);
    myEvents->createCutTree(false);
    
    TCanvas *c1 = new TCanvas("c1","c1",1000,600);
    myEvents->energyHists["V_hist"]->Draw();
    c1->SetLogy();



}

void changeCut(std::map<TString, cuts*>& cuts)
{
    cuts["DT"]->setCut(0,1000);
    cuts["RT"]->setCut(0,1000);
}

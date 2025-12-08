#include "setting.h"




void verify()
{
    TFile *f1 = new TFile("./tt.root","READ"); 
    myEvents = (events*)f1->Get("obj");
    f1->Close();

    myEvents->loadObj();
}

void tt()
{
    TFile *f1 = new TFile("./tt.root","READ"); 
    myEvents = (events*)f1->Get("obj");
    f1->Close();

    myEvents->loadObj();

}
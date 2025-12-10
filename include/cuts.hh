#pragma once
#include "TObject.h"
#include "TString.h"

class events;
class cuts : public TObject
{
public:
    cuts() {}
    cuts(const cuts& cut);
    cuts(TString valueName);
    cuts(TString valueName, Double_t min, Double_t max);
    cuts(TString valueName, TString treeName);
    cuts(TString valueName, TString treeName, Double_t min, Double_t max);
    cuts(TString valueName, Double_t limit, TString isMin);
    cuts(TString valueName, TString treeName, Double_t limit, TString isMin);

    ~cuts() {}

    TString valueName = "";
    TString treeName = "rawTree";
    Double_t value = 0;
    Double_t min = 0; Bool_t minEnable = false;
    Double_t max = 0; Bool_t maxEnable = false;

    void cancelCut();
    void setCut(Double_t min, Double_t max);
    void setCut(Double_t limit, TString isMin);


    Bool_t isPass() const;
    void setBranch(events* td);
    void cancelBranch(events* td);
    Double_t* getAddress();

    cuts* copy() const;
    
    Double_t getVal() const;
    void printCut() const;

    ClassDef(cuts, 1);

};
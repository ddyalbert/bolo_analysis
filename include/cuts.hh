#pragma once
#include "TObject.h"
#include "events.hh"

class events;

class cuts : public TObject
{
public:
    cuts() {}
    virtual ~cuts() {}

    TString valueName = "";
    TString treeName = "rawTree";

    virtual Bool_t isPass(events* td) const = 0;
    virtual void printCut() const = 0;
    virtual void setBranch(events* td) = 0;
    virtual void cancelCut() = 0;

    virtual Double_t getValue() const = 0;

    ClassDef(cuts, 1 );
};



template <typename T>
class cutPara : public cuts
{
public:
    cutPara() {}
    cutPara(TString valueName);
    cutPara(TString valueName, T min, T max);
    cutPara(TString valueName, TString treeName);
    cutPara(TString valueName, TString treeName, T min, T max);
    cutPara(T limit, Bool_t isMin, TString valueName);
    cutPara(T limit, Bool_t isMin,TString valueName, TString treeName);



    ~cutPara() {}

    T value;
    T min; bool minEnable = false;
    T max; bool maxEnable = false;

    Bool_t isPass(events* td) const override;
    void setBranch(events* td) override;
    
    void cancelCut() override;

    Double_t getValue() const override;
    void printCut() const override;

    ClassDefOverride(cutPara, 1);


};

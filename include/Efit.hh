#pragma once
#include "TObject.h"
#include "TH1.h"
#include "TF1.h"
#include "TString.h"

class Efit : public TObject
{
public:

    Efit(){}
    Efit(Double_t E, std::function<Double_t(Double_t*, Double_t*)> f = expGaus);
    Efit(Double_t E, Double_t min, Double_t max, std::function<Double_t(Double_t*, Double_t*)> f = expGaus);
    Efit(Double_t E, Double_t min, Double_t max, Double_t bin, std::function<Double_t(Double_t*, Double_t*)> f = expGaus);

    ~Efit();


    Double_t E;
    Double_t sigma = 0.005;

    std::function<Double_t(Double_t*, Double_t*)> f = expGaus;
    Double_t min; Double_t mean;
    Double_t max; Double_t length;
    Double_t bin = 0.002;

    TH1D *hist = nullptr;
    TF1 *fitFunc = nullptr;

    void setFitFunc(std::function<Double_t(Double_t*, Double_t*)> f = expGaus);
    void setRange(Double_t min, Double_t max, Double_t EE = -1);
    void initHist(Double_t bin = -1);

    
    void fit();
    void Fill(Double_t E);


    static Double_t expGaus(Double_t* x, Double_t* para);
    static Double_t lineGaus(Double_t* x, Double_t* para);
    static Double_t baseGaus(Double_t* x, Double_t* para);
    static Double_t normalGaus(Double_t* x, Double_t* para);



    ClassDef(Efit, 1);
};

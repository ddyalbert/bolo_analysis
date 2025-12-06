#include "cuts.hh"
#include <iostream>

// ClassImp(cuts);

ClassImp(cutPara<Long64_t>);
ClassImp(cutPara<Short_t>);
ClassImp(cutPara<Double_t>);
ClassImp(cutPara<Float_t>);

template <typename T>
cutPara<T>::cutPara(TString valueName)
{
    this->valueName = valueName;
}
template <typename T>
cutPara<T>::cutPara(TString valueName, TString treeName) 
: cutPara<T>(valueName)
{
    this->treeName = treeName;
}

template <typename T>
cutPara<T>::cutPara(TString valueName, T min, T max) 
: cutPara<T>(valueName)
{
    this->min = min;
    this->max = max;
    this->minEnable = true;
    this->maxEnable = true;
}

template <typename T>
cutPara<T>::cutPara(TString valueName, TString treeName, T min, T max) 
: cutPara<T>(valueName, min, max)
{
    this->treeName = treeName;
}

template <typename T>
cutPara<T>::cutPara(T limit, Bool_t isMin, TString valueName) 
: cutPara<T>(valueName)
{
    if (isMin)
    {
        this->min = limit;
        this->minEnable = true;
    }
    else
    {
        this->max = limit;
        this->maxEnable = true;
    }
}

template <typename T>
cutPara<T>::cutPara(T limit, Bool_t isMin, TString valueName, TString treeName)
: cutPara<T>(limit, isMin, valueName)
{
    this->treeName = treeName;
}

// ================================================================================
template <typename T>
void cutPara<T>::setBranch(events* td)
{
    TTree* &treeX = td->getTree(this->treeName);
    treeX->SetBranchAddress(this->valueName, &this->value);
}

template <typename T>
Bool_t cutPara<T>::isPass(events* td) const
{
    if (this->minEnable && this->value < this->min) return false;
    if (this->maxEnable && this->value > this->max) return false;
    return true;
}

// ================================================================================
template <typename T>
void cutPara<T>::setCut() {
    this->minEnable = false;
    this->maxEnable = false;
}


template <typename T>
void cutPara<T>::setCut(T min, T max)
{
    this->min = min;
    this->max = max;
    this->minEnable = true;
    this->maxEnable = true;
}

// template <typename T>
// void cutPara<T>::setCut(T limit, Bool_t isMin)
// {

//     if (isMin){
//         this->min = limit;
//         this->minEnable = true;
//         this->maxEnable = false;
//     }
//     else{
//         this->max = limit;
//         this->minEnable = false;
//         this->maxEnable = true;
//     }
// }


template <typename T>
void cutPara<T>::printCut() const
{
    std::cout << "Cut: " ; 
    if (this->minEnable) std::cout << this->min << " < ";
    std::cout << this->valueName << "";
    if (this->maxEnable) std::cout << " < " << this->max;
    std::cout << " ;" << std::endl;
}



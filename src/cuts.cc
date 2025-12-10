#include "cuts.hh"
#include <iostream>
#include "events.hh"

ClassImp(cuts);

cuts::cuts(TString valueName)
{
    this->valueName = valueName;
}

cuts::cuts(TString valueName, TString treeName) : cuts(valueName)
{
    this->treeName = treeName;
}


cuts::cuts(TString valueName, Double_t min, Double_t max) : cuts(valueName)
{
    this->min = min;
    this->max = max;
    this->minEnable = true;
    this->maxEnable = true;
}

cuts::cuts(TString valueName, TString treeName, Double_t min, Double_t max) : cuts(valueName, min, max)
{
    this->treeName = treeName;
}

cuts::cuts(TString valueName, Double_t limit, TString isMin) : cuts(valueName)
{
    if (isMin == "min") {
        this->min = limit;
        this->minEnable = true;
    }
    else if (isMin == "max") {
        this->max = limit;
        this->maxEnable = true;
    }
    else {
        std::cerr << "Error: isMin should be 'min' or 'max'" << std::endl;
    }
}

cuts::cuts(TString valueName, TString treeName, Double_t limit, TString isMin) : cuts(valueName, limit, isMin)
{
    this->treeName = treeName;
}


// set cut ================================================================================
void cuts::cancelCut() {
    this->minEnable = false;
    this->maxEnable = false;
}
void cuts::setCut(Double_t min, Double_t max)
{
    this->min = min;
    this->max = max;
    this->minEnable = true;
    this->maxEnable = true;
}
void cuts::setCut(Double_t limit, TString isMin)
{
    this->cancelCut();
    if (isMin == "min") {
        this->min = limit;
        this->minEnable = true;
    }
    else if (isMin == "max") {
        this->max = limit;
        this->maxEnable = true;
    }
    else {
        std::cerr << "Error: isMin should be 'min' or 'max'" << std::endl;
    }
}

// ==================================================================================

void cuts::setBranch(events* td)
{
    TBranch* bb = td->trees[this->treeName]->GetBranch(this->valueName);
    if(!bb) return;
    bb->SetAddress(&this->value);
}

void cuts::cancelBranch(events* td)
{

    TBranch* bb = td->trees[this->treeName]->GetBranch(this->valueName);
    if(!bb) return;
    bb->SetAddress(nullptr);

}



Double_t* cuts::getAddress()
{
    return &(this->value);
}

cuts* cuts::copy() const
{
    cuts* cut = new cuts(this->valueName, this->treeName);
    cut->min = this->min;
    cut->max = this->max;
    cut->minEnable = this->minEnable;
    cut->maxEnable = this->maxEnable;
    return cut;

}



Bool_t cuts::isPass() const
{
    if (this->minEnable && this->value < this->min) return false;
    if (this->maxEnable && this->value > this->max) return false;
    return true;
}

// ================================================================================
Double_t cuts::getVal() const
{
    return static_cast<Double_t>(this->value);
}

void cuts::printCut() const
{
    if(this->minEnable){
        if(this->maxEnable) std::cout << "--- myCut: " << this->min << " < " << this->valueName << " < " << this->max << " ;" << std::endl;
        else std::cout << "--- myCut: " << this->valueName << " > " << this->min << " ;" << std::endl;
    }else if(this->maxEnable) std::cout << "--- myCut: " << this->valueName << " < " << this->max << " ;" << std::endl;
    
}

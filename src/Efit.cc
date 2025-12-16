#include "Efit.hh"
#include "TMath.h"
#include "TCanvas.h"

ClassImp(Efit);	


Efit::Efit( Double_t E, std::function<Double_t(Double_t*, Double_t*)> f ){

	this->E = E;
	this->f = f;

	this->setRange(E - 0.01, E + 0.01);
	this->initHist();

}

Efit::Efit( Double_t E, Double_t min, Double_t max, std::function<Double_t(Double_t*, Double_t*)> f ){

	this->E = E;
	this->f = f;
	this->min = min;
	this->max = max;
	this->setRange(this->min, this->max);
	this->initHist();

}

Efit::Efit( Double_t E, Double_t min, Double_t max, Double_t bin, std::function<Double_t(Double_t*, Double_t*)> f ){

	this->E = E;
	this->f = f;

	this->setRange(min, max);
	this->initHist(bin);

}

void Efit::setRange(Double_t min, Double_t max, Double_t EE){
	
	if(EE > 0) this->E = EE;
	if(this->fitFunc) delete this->fitFunc;
	this->min = min;
	this->max = max;
	this->length = max - min;
	this->mean = (this->min + this->max) / 2.0;

	this->fitFunc = new TF1("fitFunc", this->f, this->min, this->max, 5);
	this->fitFunc->SetParNames("p0", "p1", "E", "sigma", "A");

}

void Efit::fit(){

	if(!this->hist) return;
	if(!this->fitFunc) return;

	TCanvas* fitC = new TCanvas("fitC", "fitC", 800, 600);
	this->hist->Draw();
	this->fitFunc->SetParameters(0, 0, this->E, this->sigma, 10);
	this->hist->Fit(this->fitFunc, "SR+");
	fitC->Update();

	this->E = this->fitFunc->GetParameter("E");
	this->sigma = this->fitFunc->GetParameter("sigma");

}

void Efit::Fill(Double_t E){

	if(!this->hist) {std::cerr << "myError: hist is not initialized" << std::endl; return;}
	if( abs(E - this->mean) > this->length ) return;
	this->hist->Fill(E);

}

void Efit::initHist(Double_t bin){

	if(this->hist) delete this->hist;
	if(bin > 0) this->bin = bin;

	Double_t maxHist = this->mean + this->length;
	Double_t minHist = this->mean - this->length;
	Short_t nbin = 2 * std::ceil(this->length / this->bin) ;

	this->hist = new TH1D("hist", "hist", nbin, minHist, maxHist);

}

void Efit::setFitFunc(std::function<Double_t(Double_t*, Double_t*)> f ){
		
	this->f = f;

	this->fitFunc = new TF1("fitFunc", f, this->min, this->max, 5);
	this->fitFunc->SetParNames("p0", "p1", "E", "sigma", "A");

}



Efit::~Efit(){

	if(fitFunc) delete fitFunc;
	if(hist) delete hist;

}


// 定义拟合函数 ====================================================================================

Double_t Efit::expGaus(Double_t* x, Double_t* para){

	Double_t xx = x[0];
	return para[1] * TMath::Exp(- xx * para[0]) + para[4] * TMath::Gaus(xx, para[2], para[3]);

}

Double_t Efit::lineGaus(Double_t* x, Double_t* para){

	Double_t xx = x[0];
	return para[1] - xx * para[0] + para[4] * TMath::Gaus(xx, para[2], para[3]);
}

Double_t Efit::baseGaus(Double_t* x, Double_t* para){

	Double_t xx = x[0];
	return para[1] + para[4] * TMath::Gaus(xx, para[2], para[3]);
}

Double_t Efit::normalGaus(Double_t* x, Double_t* para){
	
	Double_t xx = x[0];
	return para[4] * TMath::Gaus(xx, para[2], para[3]);

}
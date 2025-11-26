#include "fitFunc.h"

using namespace TMath;

Double_t expGaus(Double_t* x, Double_t* para){

	Double_t xx = x[0];
	return para[1] * Exp(- xx * para[0]) + para[4] * Gaus(xx, para[2], para[3]);

}

Double_t lineGaus(Double_t* x, Double_t* para){

	Double_t xx = x[0];
	return para[1] - xx * para[0] + para[4] * Gaus(xx, para[2], para[3]);
}

Double_t baseGaus(Double_t* x, Double_t* para){

	Double_t xx = x[0];
	return para[1] + para[4] * Gaus(xx, para[2], para[3]);
}

Double_t normalGaus(Double_t* x, Double_t* para){
	
	Double_t xx = x[0];
	return para[4] * Gaus(xx, para[2], para[3]);

}


// Double_t vbias(Double_t t)
// {
// 	// 单位为 minute
// 	// offset = 0 时，time以当天凌晨为基点（4/11 00:00)
	
// 	Double_t offset = 9 * 60 + 8; // 4/11 9:08
// 	// Double_t offset = 36 * 60 + 45.5; // 4/12 12:45
// 	Double_t y = + 2.223e-12 * pow(t + offset , 2) - 2.1599e-6 * ( t + offset ) + 5.0928;
	
// 	return y;

// }

// Double_t baseFit(Double_t* t, Double_t* p)
// {

// 	Double_t y = vbias(*t);
// 	Double_t vOut = p[0] * y + p[1];
	
// 	return vOut;

// }
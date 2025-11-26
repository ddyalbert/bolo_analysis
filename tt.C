#include "TMath.h"
#include "TCanvas.h"
#include "TF1.h"
#include "TH1.h"
#include "TH1D.h"
#include "TTree.h"
#include "TFile.h"
#include "TMath.h"
#include "TGraph.h"
# include "TRandom.h"


using namespace TMath; 


double ff(int i, int sampling);

void tt(){

	TH1D *hamp1 = new TH1D("hamp1","",100, -5 , 5);


    for (int i = 0; i < 100000000; i++){
        hamp1->Fill( ff(i,5000) );
    }

    TCanvas *ch1 = new TCanvas("ch1", "", 0, 0, 1000, 600);
    hamp1->Draw();

}

double ff(int i, int sampling){
    return 2 * sin( 1.0 * i / sampling * 2 * Pi() * 5 ) + 0 * gRandom->Gaus(0,0.5);
}
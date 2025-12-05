#include "TF1.h"
#include "TFile.h"
#include "TH1.h"
#include "TCanvas.h"
#include "TGraph.h"
#include "TTree.h"
#include "TVectorD.h"
#include "TH2.h"

#include "myMacros.h"
#include "fitFunc.h"

struct coinStatus{
    int index_L;
    bool isCoin;
};

coinStatus coinLight(TTree *lightTree,double timeDelay, int istart, double& T_L, double T_H, int nL);

void coincidence()
{
    double timeDelay = 20.0/ 1000/ 60;

    TString folderName = MYFOLDERNAME; 
	READ_CUT_TREE
    TString folderName_L = folderName + "../../light/data/";
    READ_LIGHT_TREE

    TH1D *hist_E = new TH1D("Energy",";Energy(MeV);Counts",2000, 0, 8); 
    TH1D *hist_Eraw = new TH1D("Energy",";Energy(MeV);Counts",2000, 0, 8); 


    //

    //-------------------------------------------------------------------------

    coinStatus status;

    int nL = lightTree->GetEntries();
    int n = cutTree->GetEntries();
    int iL = 0;
    int kk = 0;

    for(int i = 0;i < n;i ++){
        cutTree->GetEntry(i);
        stablizeTree->GetEntry(i);
        hist_Eraw->Fill(E);
        if (iL != -1){
            status = coinLight(lightTree, timeDelay, iL, T_min_L, T_min, nL);
            iL = status.index_L;
        }

        if (status.isCoin){
            kk ++;
            continue;
        }
        
        hist_E->Fill(E);
    }

    std::cout << "Light tree entries: " << nL << std::endl;
    std::cout << "Total events: " << n << std::endl;
    std::cout << "Total coincidence events: " << kk << std::endl;

    TCanvas *ch0 = new TCanvas("Energy_hist", "", 0, 0, 1000, 600);
    // ch0->SetLogy();
    hist_E->Draw();
    hist_Eraw->Draw("SAME");
    hist_E->SetLineColor(kRed);



}




coinStatus coinLight(TTree *lightTree,double timeDelay, int istart, double& T_L, double T_H , int nL){

    coinStatus result{-1,false};

    for(int i = istart; i < nL; i ++){
        lightTree->GetEntry(i);
        if(T_L <= T_H){
            if(T_L + timeDelay >= T_H){
                result.index_L = i;
                result.isCoin = true;
                // printf("T_L: %f, T_H: %f, timeDelay: %f\n", T_L, T_H, timeDelay);
                return result;
            }
            continue;
        }else{
            result.index_L = i;
            return result;
        }
        
    }
    printf("No more light events.\n");
    return result;



}



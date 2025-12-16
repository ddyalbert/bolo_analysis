#include "setting.h"
#include "TStyle.h"

static Efit* ef;

void calibration(){

    ee = loadAddress();
    
    if (!ee) {
        ee = events::LoadFile("./rootFile/" + rootFile + ".root");
        saveAddress(ee);
    } else {
        std::cout << "Events already loaded (address from file)" << std::endl;
    }


    Double_t E;
    Double_t pp[3] = {0.000701571 ,0.905426, 0.01081};
    
    TTree* tree = ee->trees["stabTree"];
    tree->SetBranchAddress("E_stab", &E);
    tree->SetBranchAddress("E", &E);

    ef = new Efit(1.5,0,3,0.002);

    // ef = new Efit(5.407,5.395,5.43,0.001);
    // ef = new Efit(0.253,0.245,0.27,0.0015);
    // ef = new Efit(0.549,0.54,0.57,0.0015);
    // ef = new Efit(0.62,0.62,0.64,0.0015);
    // ef = new Efit(0.785,0.77,0.80,0.003);
    // ef = new Efit(0.99,0.98,1.005,0.002);
    // ef = new Efit(1.725,1.725,1.75,0.003);
    // ef = new Efit(2.795,2.78,2.82,0.002);

    // ef = new Efit(5.23,5.18,5.25,-1);
    // ef = new Efit(0.253,0.25,0.27,0.001);
    // ef = new Efit(0.511,0.502,0.52,0.0015);
    // ef = new Efit(0.627,0.63,0.65,0.001);
    // ef = new Efit(0.8,0.79,0.81,0.0015);
    // ef = new Efit(1,0.99,1.01,0.001);
    // ef = new Efit(1.065,1.04,1.08,0.0015);
    // ef = new Efit(1.735,1.73,1.75,0.002);
    // ef = new Efit(2.615,2.61,2.635,0.002);





    
    int n = tree->GetEntries();
    for (int i = 0; i < n; i++)
    {
        tree->GetEntry(i);
        ef->Fill(E);
        // ef->Fill(pp[0] + pp[1] * E + pp[2] * E * E);
    }
    gStyle->SetOptFit(1111);

    ef->fit();

    TFile *f = new TFile("tt.root","UPDATE");
    ef->Write("",TObject::kOverwrite);
    ef->hist->Write("",TObject::kOverwrite);
    f->Close();

}
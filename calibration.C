#include "setting.h"

static Efit* ef = new Efit(5.407,5.36,5.46,-1);

void calibration(){

    ee = loadAddress();
    if (!ee) {
        ee = events::LoadFile("./rootFile/" + rootFile + ".root");
        saveAddress(ee);
    } else {
        std::cout << "Events already loaded (address from file)" << std::endl;
    }

    Double_t E;
    

    TTree* tree = ee->trees["stabTree"];
    tree->SetBranchAddress("E_stab", &E);
    // tree->SetBranchAddress("E", &E);

    int n = tree->GetEntries();
    for (int i = 0; i < n; i++)
    {
        tree->GetEntry(i);
        ef->Fill(E);
    }
    ef->fit();

    TFile *f = new TFile("tt.root","UPDATE");
    ef->Write("",TObject::kOverwrite);
    ef->hist->Write("",TObject::kOverwrite);
    f->Close();

    ee->closeFile();
}
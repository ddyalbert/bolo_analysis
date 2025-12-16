#include "setting.h"

void changeCut_stab(std::map<TString, cuts*>& cuts);

void stabilize(bool isSave = false)
{
    ee = loadAddress();
    if (!ee) {
        ee = events::LoadFile("./rootFile/" + rootFile + ".root");
        saveAddress(ee);
    } else {
        std::cout << "Events already loaded (address from file)" << std::endl;
    }

    if(isSave){
        ee->stabilize(true);
        ee->saveObj();
        ee->plotSomeFigs("stab","BL Time Baseline");
    }else{
        stablizeParas stabP;
        stabP.E_stardard = 5.407;
        stabP.E_min = 4.9;
        stabP.E_max = 5.8;
        stabP.dE = 0.05;

        ee->stabilize(false,&stabP);
    }
    // 



}

void changeCut_stab(std::map<TString, cuts*>& cuts)
{

}

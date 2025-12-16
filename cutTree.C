#include "setting.h"

void changecut_cutTree(std::map<TString, cuts*>& cuts);

void cutTree(bool isSave = false)
{
    ee = loadAddress();
    if (!ee) {
        ee = events::LoadFile("./rootFile/" + rootFile + ".root");
        saveAddress(ee);
    } else {
        std::cout << "Events already loaded (address from file)" << std::endl;
    }

    if(isSave){
        ee->createCutTree(true);
        ee->saveObj();
    }else{
        changecut_cutTree(ee->rawCutPara);
        ee->createCutTree(false);
        ee->plotSomeFigs("cut","DT RT Chi2 Corr hist");
    }
    ee->saveTree("cutTree");
    ee->saveFigGroup("cut");

}

void changecut_cutTree(std::map<TString, cuts*>& cuts){

    events::cancelCut(cuts);
    cuts["Corr"]->setCut(0.98, "min");
    cuts["DT"]->setCut(9.5,12);
    cuts["RT"]->setCut(4,6.5);
    cuts["Chi2fil"]->setCut(0.72, 0.78);
    cuts["BL_RMS"]->setCut(3, "max");
    cuts["BL_slope"]->setCut(-0.5,0.5);

}





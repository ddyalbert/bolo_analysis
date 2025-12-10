#include "setting.h"
void init()
{
    events* ee = loadAddress();

    if(!ee)
    {
        ee = new events(folderName, 2000);
        ee->openFile("./rootFile/" + rootFile + ".root");
        ee->createRawTree(true);
        ee->createRawFigs(false,-1);
        ee->plotE_hist("V_hist", true);
        saveAddress(ee);
    }else{
        std::cout << "Events already loaded (address from file)" << std::endl;
        ee->createRawFigs(true,5.407/3.149);
        ee->saveObj();
    }


}
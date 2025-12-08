#include "setting.h"

void init()
{
    myEvents = new events(MYFOLDERNAME);
    myEvents->openFile("./tt.root");
    myEvents->createRawTree(true);
    myEvents->saveObj();
    myEvents->closeFile();
}
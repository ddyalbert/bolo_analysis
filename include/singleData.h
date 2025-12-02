#pragma once
#include "TString.h"
#include "TH1D.h"

void singleData(TString folderName, TH1D *hamp1);
void singleData(TString folderName, TH1D *hamp1, double *pp, bool isWriteTree = false);

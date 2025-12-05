#pragma once

#include <vector>
#include "TString.h"

std::vector<Long64_t>* rawMaxPos(TString folderName, std::vector<UInt_t> indices);

std::vector<Long64_t>* cutMaxPos(TString folderName, std::vector<UInt_t> indices);

std::vector<std::string>* findFilesExt(std::string folder, std::string ext = ".BIN2");

#include "TTree.h"
#include "TFile.h"

#ifndef MYFOLDERNAME

// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_CS_1116/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_WTh_CS_1115/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/Background_CS/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_ustcBox_1118/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/NTD_OS_1123/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_1101/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN19/Background_biasCorr_0412/data/" 	
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1121/data/" 
#define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1202_4days/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/WTh_CS_WP_ustcBox_1202_fitTemp/data/" 
// #define MYFOLDERNAME "/mnt/wsl/disk/bolometer/Data/RUN33/uHfL_WTh_CS/heat/data/" 

#endif

# ifndef READ_RAW_TREE
# define READ_RAW_TREE	\
	Long64_t        MaxPos; \
    Double_t        Baseline; \
    Double_t        Amp_raw; \
    Float_t         Amp_filtered; \
    Long64_t        RiseTime; \
    Long64_t        DecayTime; \
    Double_t        TVL; \
    Double_t        TVR; \
    Double_t        Chi2raw; \
    Double_t        Chi2filtered; \
    Double_t        amp_rawfit; \
    Double_t        bl_rawfit; \
    Double_t        lstsq_rawfit; \
    Double_t        amp_filterfit; \
    Double_t        bl_filterfit; \
    Double_t        lstsq_filterfit; \
    Double_t        bl_RMS; \
    Double_t        bl_slope; \
    Double_t        bl_chi2; \
    Double_t        correlation; \
    \
    TFile *f1 = new TFile(folderName + "TriggerEvent.root","READ"); \
    TTree *T1 = (TTree*) f1->Get("tree1"); \
    \
    T1->SetBranchAddress("MaxPos", &MaxPos); \
    T1->SetBranchAddress("Baseline", &Baseline); \
    T1->SetBranchAddress("Amp_raw", &Amp_raw); \
    T1->SetBranchAddress("Amp_filtered", &Amp_filtered); \
    T1->SetBranchAddress("RiseTime", &RiseTime); \
    T1->SetBranchAddress("DecayTime", &DecayTime); \
    T1->SetBranchAddress("TVL", &TVL); \
    T1->SetBranchAddress("TVR", &TVR); \
    T1->SetBranchAddress("Chi2raw", &Chi2raw); \
    T1->SetBranchAddress("Chi2filtered", &Chi2filtered); \
    T1->SetBranchAddress("amp_rawfit", &amp_rawfit); \
    T1->SetBranchAddress("bl_rawfit", &bl_rawfit); \
    T1->SetBranchAddress("lstsq_rawfit", &lstsq_rawfit); \
    T1->SetBranchAddress("amp_filterfit", &amp_filterfit); \
    T1->SetBranchAddress("bl_filterfit", &bl_filterfit); \
    T1->SetBranchAddress("lstsq_filterfit", &lstsq_filterfit); \
    T1->SetBranchAddress("bl_RMS", &bl_RMS); \
    T1->SetBranchAddress("bl_slope", &bl_slope); \
    T1->SetBranchAddress("bl_chi2", &bl_chi2); \
    T1->SetBranchAddress("correlation", &correlation);

#endif


#ifndef READ_CUT_TREE
#define READ_CUT_TREE \
	Double_t E_pre, E; \
	Double_t BL_V, T_min, DT, RT, BL_RMS, correlation, chi2, BL_slope;\
    \
	TFile *cutFile = new TFile(folderName + "../cutTree.root","READ");\
	if(!cutFile->IsOpen()){\
		std::cout << "Cannot open cutTree file!" << std::endl;\
		return;\
	}\
	TTree *cutTree = (TTree*) cutFile->Get("cutTree");\
	cutTree->SetBranchAddress("E", &E_pre);\
	cutTree->SetBranchAddress("BL_V", &BL_V);\
	cutTree->SetBranchAddress("T_min", &T_min);\
	cutTree->SetBranchAddress("DT", &DT);\
	cutTree->SetBranchAddress("RT", &RT);\
	cutTree->SetBranchAddress("BL_RMS", &BL_RMS);\
	cutTree->SetBranchAddress("correlation", &correlation);\
	cutTree->SetBranchAddress("chi2", &chi2);\
	cutTree->SetBranchAddress("BL_slope", &BL_slope);\
    \
    TFile *calibFile = new TFile(folderName + "../calibration.root", "READ");\
    TTree *calibTree = NULL;\
    TFile *stablizeFile = new TFile(folderName + "../stablize.root","READ"); \
    TTree *stablizeTree = NULL; \
	if(!calibFile->IsOpen()){\
		std::cout << "Cannot open calibration file!" << std::endl;\
        if(!stablizeFile->IsOpen()){ \
            std::cout << "Cannot open stablize file!" << std::endl;\
            stablizeTree = cutTree; \
        }else stablizeTree = (TTree*) stablizeFile->Get("stablizeTree"); \
        calibTree = stablizeTree;\
	}else calibTree = (TTree*) calibFile->Get("calibTree");\
    calibTree->SetBranchAddress("E", &E);




#endif


#ifndef READ_LIGHT_TREE
#define READ_LIGHT_TREE \
	Double_t E_L; \
	Double_t T_min_L, DT_L, RT_L, BL_RMS_L, correlation_L, chi2_L;\
    \
	TFile *lightFile = new TFile(folderName_L + "../cutTree.root","READ");\
	if(!lightFile->IsOpen()){\
		std::cout << "Cannot open light file!" << std::endl;\
		return;\
	}\
	TTree *lightTree = (TTree*) lightFile->Get("cutTree");\
	lightTree->SetBranchAddress("E", &E_L);\
	lightTree->SetBranchAddress("T_min", &T_min_L);\
	lightTree->SetBranchAddress("DT", &DT_L);\
	lightTree->SetBranchAddress("RT", &RT_L);\
	lightTree->SetBranchAddress("BL_RMS", &BL_RMS_L);\
	lightTree->SetBranchAddress("correlation", &correlation_L);\
	lightTree->SetBranchAddress("chi2", &chi2_L);

#endif
#include "TTree.h"
#include "TFile.h"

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

#ifndef READ_UNSTABLE_TREE
#define READ_UNSTABLE_TREE(FOLDER)	\
	Double_t        Amp; \
    Double_t        E_pre; \
    Double_t        BL_V; \
    Double_t        BL_RMS; \
    Double_t        T_min; \
    Double_t        DT; \
    Double_t        RT; \
    Double_t        correlation; \
    \
    TString folderName = FOLDER; \
    \
    TFile *f1 = new TFile(folderName + "../cutTree.root","READ"); \
    TTree *T1 = (TTree*) f1->Get("cutTree"); \
    \
    T1->SetBranchAddress("Amp", &Amp); \
    T1->SetBranchAddress("E_pre", &E_pre); \
    T1->SetBranchAddress("BL_V", &BL_V); \
    T1->SetBranchAddress("BL_RMS", &BL_RMS); \
    T1->SetBranchAddress("T_min", &T_min); \
    T1->SetBranchAddress("DT", &DT); \

#endif



#ifndef READ_CUT_TREE
#define READ_CUT_TREE(FOLDER)	\


#endif
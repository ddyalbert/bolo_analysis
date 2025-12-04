#include "TF1.h"
#include "TFile.h"
#include "TH1.h"
#include "TCanvas.h"
#include "TGraph.h"
#include "TTree.h"
#include "TVectorD.h"
#include "TH2.h"
#include "TPad.h"
#include "TExec.h"
#include "TList.h"
#include "TObject.h"
#include "TROOT.h"
#include "TLatex.h"

#include "myMacros.h"
#include "settingMacros.h"
#include "fitFunc.h"

// 添加全局变量来存储 MaxPos 信息
std::vector<Long64_t> gMaxPosValues; // 存储每个点对应的 MaxPos 值

// 处理鼠标点击事件的函数
void DisplayMaxPosOnGraph(Int_t event, Int_t px, Int_t py, TObject *selected) {
    if (event != 11) return; // 只处理鼠标左键点击事件
    
    // 获取当前画布
    TCanvas *canvas = (TCanvas*)gROOT->GetSelectedPad()->GetCanvas();
    
    // 查找画布中的 TGraph 对象
    TIter next(canvas->GetListOfPrimitives());
    TObject *obj;
    TGraph *graph = nullptr;
    
    while ((obj = next())) {
        if (obj->InheritsFrom(TGraph::Class())) {
            graph = (TGraph*)obj;
            break;
        }
    }
    
    if (!graph) return;
    
    // 找到最近的点
    Int_t closestPoint = -1;
    Double_t minDist = 1e9;
    Double_t mx = gROOT->GetSelectedPad()->AbsPixeltoX(px);
    Double_t my = gROOT->GetSelectedPad()->AbsPixeltoY(py);
    
    for (Int_t i = 0; i < graph->GetN(); i++) {
        Double_t x, y;
        graph->GetPoint(i, x, y);
        Double_t dist = TMath::Sqrt((x-mx)*(x-mx) + (y-my)*(y-my));
        if (dist < minDist) {
            minDist = dist;
            closestPoint = i;
        }
    }
    
    if (closestPoint >= 0 && closestPoint < (Int_t)gMaxPosValues.size()) {
        Double_t x, y;
        graph->GetPoint(closestPoint, x, y);
        double T_min = gMaxPosValues[closestPoint];
        
        // 显示信息
        printf("Point (%.3f, %.3f) has T_min = %lld\n", x, y, T_min);
        
        // 也可以在画布上显示文本
        TLatex *latex = new TLatex(x, y, Form("Time(min)=%.8f", T_min));
        latex->SetTextSize(0.03);
        latex->SetTextColor(kRed);
        latex->Draw();
        canvas->Update();
    }
}

void anaCut_FindTime(){

	TString folderName = MYFOLDERNAME; 
	READ_CUT_TREE

	TH1D *hist_E = new TH1D("Energy",";Energy(MeV);Counts",50, 5.39, 5.43);

	TH1D *hist_BL_slope = new TH1D("BL_slope",";BL_slope(V/s);Counts",100, -1, 1);
	TH1D *hist_BL_RMS = new TH1D("BL_RMS",";BL_RMS(mV);Counts",100, 0, 10);	

	TGraph *g21 = new TGraph();
	TGraph *g22 = new TGraph();
	TGraph *g23 = new TGraph();
	TGraph *g24 = new TGraph();
	TGraph *g25 = new TGraph();

    // 清空 MaxPos 值向量
    gMaxPosValues.clear();

    int n = cutTree->GetEntries();
	for(int i = 0;i < n;i ++){
		cutTree->GetEntry(i);
		stablizeTree->GetEntry(i);

		// if(correlation < 0.999) continue;
		// if (E < 5.39 || E > 5.43) continue;
		// if (BL_slope < -0.1 || BL_slope > 0.1) continue;

		hist_E->Fill(E);
		hist_BL_slope->Fill(BL_slope);
		hist_BL_RMS->Fill(BL_RMS);

		g21->AddPoint(E, RT);
		g22->AddPoint(E, DT);
		g23->AddPoint(E, chi2);
		g24->AddPoint(E, correlation);
		g25->AddPoint(E, E_pre);

        // 存储每个点对应的 T_min 值
        gMaxPosValues.push_back(T_min);
	}

	TCanvas *ch0 = new TCanvas("Energy_hist", "", 0, 0, 1000, 600);
	// ch0->SetLogy();
	hist_E->Draw();

	TF1 *gausFit = new TF1("gausFit", lineGaus, 5.35, 5.43, 5);
	gausFit->SetParameters(0.0, 0.0, 5.407, 0.01, 100 );
	hist_E->Fit(gausFit, "R+");

	TCanvas *ch1 = new TCanvas("BL_slope_hist", "", 0, 0, 900, 600);
	hist_BL_slope->Draw();
	TCanvas *ch2 = new TCanvas("BL_RMS_hist", "", 0, 0, 900, 600);
	hist_BL_RMS->Draw();

	TCanvas *c21 = new TCanvas("Energy-RiseTime", "c21", 0, 0, 800, 600);
    c21->SetEditable(kTRUE); // 使画布可编辑以支持交互
	g21->Draw("AP");
	g21->SetTitle(";Energy(MeV);RiseTime(ms)");
    
    // 添加执行器来处理鼠标事件
    TExec *exe = new TExec("exe", "DisplayMaxPosOnGraph(gPad->GetEvent(), gPad->GetEventX(), gPad->GetEventY(), gPad->GetSelected());");
    exe->Draw();
    
	TCanvas *c22 = new TCanvas("Energy-DecayTime", "c22", 0, 0, 800, 600);
    c22->SetEditable(kTRUE);
	g22->Draw("AP");	
	g22->SetTitle(";Energy(MeV);DecayTime(ms)");
    
    // 为每个画布添加执行器
    TExec *exe2 = new TExec("exe2", "DisplayMaxPosOnGraph(gPad->GetEvent(), gPad->GetEventX(), gPad->GetEventY(), gPad->GetSelected());");
    exe2->Draw();
    
	TCanvas *c23 = new TCanvas("Energy-chi2", "c23", 0, 0, 800, 600);
    c23->SetEditable(kTRUE);
	g23->Draw("AP");	
	g23->SetTitle(";Energy(MeV);chi2");
    
    TExec *exe3 = new TExec("exe3", "DisplayMaxPosOnGraph(gPad->GetEvent(), gPad->GetEventX(), gPad->GetEventY(), gPad->GetSelected());");
    exe3->Draw();
    
	TCanvas *c24 = new TCanvas("Energy-correlation", "c24", 0, 0, 800, 600);
    c24->SetEditable(kTRUE);
	g24->Draw("AP");	
	g24->SetTitle(";Energy(MeV);correlation");
    
    TExec *exe4 = new TExec("exe4", "DisplayMaxPosOnGraph(gPad->GetEvent(), gPad->GetEventX(), gPad->GetEventY(), gPad->GetSelected());");
    exe4->Draw();
    
	TCanvas *c25 = new TCanvas("Energy-E_pre", "c25", 0, 0, 800, 600);
    c25->SetEditable(kTRUE);
	g25->Draw("AP");	
	g25->SetTitle(";Energy(MeV);Energy_pre(MeV)");
    
    TExec *exe5 = new TExec("exe5", "DisplayMaxPosOnGraph(gPad->GetEvent(), gPad->GetEventX(), gPad->GetEventY(), gPad->GetSelected());");
    exe5->Draw();
}
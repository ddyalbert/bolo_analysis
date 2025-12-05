#include <iostream>
#include <vector>
#include "TCanvas.h"
#include "TGraph.h"
#include "TLatex.h"
#include "TMath.h"
#include "TROOT.h"

#include "InteractFunc.h"

void DisplayIndexRightClick(Int_t event, Int_t px, Int_t py) {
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
    
    if (closestPoint >= 0 && closestPoint < (Int_t)gIndex.size()) {
        Double_t x, y;
        graph->GetPoint(closestPoint, x, y);
        UInt_t index = gIndex[closestPoint];
        
        // 显示信息
        printf("Point (%.5f, %.5f) has index = %u\n", x, y, index);
        
        // 也可以在画布上显示文本
        TLatex *latex = new TLatex(x, y, Form("k=%u", index));
        latex->SetTextSize(0.03);
        latex->SetTextColor(kRed);
        latex->Draw();
        canvas->Update();
    }
}
#pragma once
#include "TObject.h"


class baseCutCondition : public TObject
{
public:
    baseCutCondition() {}
    virtual ~baseCutCondition() {}

    // 让所有 cutCondition 都必须实现这个判断函数
    virtual Bool_t isPass() const = 0;

    ClassDef(baseCutCondition, 1);
};

ClassImp(baseCutCondition);


template <typename T>
class cutCondition : public baseCutCondition
{
public:
    cutCondition(T& value, T min, T max) : value(value), min(min), max(max) {}
    ~baseCutCondition() {}


    T& value;
    T min;
    T max;

    Bool_t isPass() const override  
    { return value >= min && value <= max; }

};

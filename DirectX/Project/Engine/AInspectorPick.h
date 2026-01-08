#pragma once
#include "AComputeShader.h"
#include "StructuredBuffer.h"

class AInspectorPick :
    public AComputeShader
{
private:
    Ptr<StructuredBuffer>   IDBuffer;

private:
    virtual int Binding() override;
    virtual void CalcGroupCount() override;
    virtual void Clear() override;

public:
    Ptr<GameObject> PickObject(Vec2 _pos);
public:
    AInspectorPick();
    virtual ~AInspectorPick();
};


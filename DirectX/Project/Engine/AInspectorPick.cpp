#include "pch.h"
#include "AInspectorPick.h"
#include "Device.h"
#include "LevelMgr.h"
AInspectorPick::AInspectorPick()
{
	CreateComputeShader(L"HLSL\\Pick.fx", "CS_GetId");

	// 그룹당 스레드수 기록
	m_ThreadPerGroupX = 1;
	m_ThreadPerGroupY = 1;
	m_ThreadPerGroupZ = 1;

	IDBuffer = new StructuredBuffer;
	IDBuffer->Create(sizeof(unsigned int), 1, SB_TYPE::SRV_UAV, true);
}

AInspectorPick::~AInspectorPick()
{
}

int AInspectorPick::Binding()
{
	if (nullptr == IDBuffer || nullptr == IDBuffer->GetUAV())
		return E_FAIL;

	Ptr<ATexture> TargetTex = FIND(ATexture, L"DataTargetTex");
	TargetTex->Binding_CS_SRV(0);
	IDBuffer->Binding_CS_UAV(0);

	return S_OK;
}

void AInspectorPick::CalcGroupCount()
{
	m_GroupX = 1;
	m_GroupY = 1;
	m_GroupZ = 1;
}

void AInspectorPick::Clear()
{
	Ptr<ATexture> TargetTex = FIND(ATexture, L"DataTargetTex");
	TargetTex->Clear_CS_SRV();
	IDBuffer->Clear_CS_UAV();
	
}

Ptr<GameObject> AInspectorPick::PickObject(Vec2 _pos)
{
	m_Const.v2Arr[0] = _pos;
	Execute();
	unsigned int a = 0;
	IDBuffer->GetData(&a, sizeof(unsigned int));
	if (a == 0) return nullptr;
	Ptr<GameObject> obj = LevelMgr::GetInst()->FindObjectById(a);
	return obj;
}

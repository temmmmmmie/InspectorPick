#include "pch.h"
#include "CLight3D.h"

#include "CTransform.h"
#include "RenderMgr.h"

CLight3D::CLight3D()
	: Component(COMPONENT_TYPE::LIGHT3D)
	, m_LightIdx(-1)
{
}

CLight3D::~CLight3D()
{
}

void CLight3D::FinalTick()
{
	// 광원 위치정보 갱신
	m_Info.WorldPos = Transform()->GetWorldPos();

	// 광원의 방향정보 갱신
	m_Info.Direction = Transform()->GetWorldDir(DIR::FRONT);

	// 광원의 영향 범위를 Debuerendering 으로 표시해줌
	if (m_Info.Type == LIGHT_TYPE::POINT)
	{
		DrawDebugSphere(Transform()->GetWorldPos()
			, m_Info.Radius, Vec4(0.2f, 0.8f, 0.2f, 1.f), true, 0.f);
	}	

	// 광원 등록
	m_LightIdx = RenderMgr::GetInst()->RegisterLight3D(this);
}

void CLight3D::Render()
{	
	if (m_Info.Type == LIGHT_TYPE::POINT)
	{
		Transform()->Binding();
	}

	m_LightMtrl->SetScalar(INT_0, m_LightIdx);
	m_LightMtrl->Binding();
	m_VolumeMesh->Render();
}

void CLight3D::SetLightType(LIGHT_TYPE _Type)
{
	m_Info.Type = _Type;

	if (LIGHT_TYPE::DIRECTIONAL == m_Info.Type)
	{
		m_VolumeMesh = FIND(AMesh, L"RectMesh");
		m_LightMtrl = FIND(AMaterial, L"DirLightMtrl");
	}
	else if (LIGHT_TYPE::POINT == m_Info.Type)
	{
		m_VolumeMesh = FIND(AMesh, L"SphereMesh");
		m_LightMtrl = FIND(AMaterial, L"PointLightMtrl");
	}
	else if (LIGHT_TYPE::SPOT == m_Info.Type)
	{
		m_VolumeMesh = FIND(AMesh, L"ConeMesh");
	}
}

void CLight3D::SetRadius(float _Radius)
{
	m_Info.Radius = _Radius;
	Transform()->SetRelativeScale(Vec3(_Radius * 2.f, _Radius * 2.f, _Radius * 2.f));
}



void CLight3D::SaveToLevelFile(FILE* _File)
{
	fwrite(&m_Info, sizeof(tLightInfo), 1, _File);
}

void CLight3D::LoadFromLevelFile(FILE* _File)
{
	fread(&m_Info, sizeof(tLightInfo), 1, _File);
}
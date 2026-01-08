#include "pch.h"
#include "CMeshRender.h"

CMeshRender::CMeshRender()
	: CRenderComponent(COMPONENT_TYPE::MESHRENDER)
{
}

CMeshRender::~CMeshRender()
{
}

void CMeshRender::FinalTick()
{
}

void CMeshRender::Render()
{
	GetMaterial()->SetScalar(FLOAT_0, (float)GetOwner()->GetID());
	GetMaterial()->Binding();

	GetMesh()->Render();
}
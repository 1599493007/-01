#include "Mirror.h"
#include "Mirror_idle.h"

void CMirror::Init()
{
	m_Active = true;

	CAct* act;
	act = new CMirror_idle;
	act->SetTag(this);
	act->Init();
	m_ActMap.insert(std::pair<const char*, CAct*>("mirror_idle", act));
	m_curAct = act;
}

void CMirror::Damage()
{
	m_Active = false;
}

void CMirror::SetNextScene(const char* nextScene)
{
	m_nextScene = nextScene;
}

const char* CMirror::GetNextScene()
{
	return m_nextScene;
}

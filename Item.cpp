#include "Item.h"
#include "ActionItem.h"

void CItem::Init()
{
}

void CItem::Run()
{
	if (m_curAct)
		m_curAct->Run();
	if (m_next)
	{
		std::map<const char*, CAct*>::iterator it;
		it = m_ActMap.find(m_next);
		if (it != m_ActMap.end())
			m_curAct = it->second;
		m_next = 0;
	}
}

void CItem::End()
{
}

void CItem::SetNextAct(const char* key)
{
	m_next = key;
}

ISX* CItem::GetSX()
{
	return &m_sx;
}

CRect* CItem::GetRect()
{
	return &m_Rect;
}

FRAME* CItem::GetFrame()
{
	return m_curAct->GetFrame();
}

void CItem::Damage()
{
}

bool CItem::isAct()
{
	return m_Active;
}

const char* CItem::GetNextScene()
{
	return nullptr;
}

#include "Stone.h"
#include "Stone_move.h"
#include "Stone_damage.h"

void CStone::Init()
{
	m_Active = true;
	m_sx.speed = 4;

	CAct* act;
	act = new CStone_move;
	act->SetTag(this);
	act->Init();
	m_ActMap.insert(std::pair<const char*, CAct*>("stone_move", act));
	m_curAct = act;

	act = new CStone_damage;
	act->SetTag(this);
	act->Init();
	m_ActMap.insert(std::pair<const char*, CAct*>("stone_damage", act));
}

void CStone::Damage()
{
	m_Active = false;
}

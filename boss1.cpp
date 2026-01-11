#include "boss1.h"
#include "boss1_idle.h"
#include "boss1_damage.h"
#include "boss1_death.h"
#include "boss1_attack1.h"
#include "boss1_attack2.h"

void CBoss1::Init()
{
	isDead = false;
	m_Active = true;
	m_sx.dir = DIR_LEFT;
	m_sx.state = DIR_DOWN;
	m_sx.face = DIR_IDLE;
	m_sx.maxSpeed.x = 5;
	m_sx.maxSpeed.y = 20;
	m_sx.curSpeed.x = 0;
	m_sx.curSpeed.y = 20;
	m_sx.a = 24;
	m_sx.g = 300;
	m_sx.hp = 15;

	CAct* act;
	act = new CBoss1_idle;
	act->SetTag(this);
	act->Init();
	m_ActMap.insert(std::pair<const char*, CAct*>("boss_idle", act));
	m_curAct = act;

	act = new CBoss1_damage;
	act->SetTag(this);
	act->Init();
	m_ActMap.insert(std::pair<const char*, CAct*>("boss_damage", act));

	act = new CBoss1_attack1;
	act->SetTag(this);
	act->Init();
	m_ActMap.insert(std::pair<const char*, CAct*>("boss_attack1", act));

	act = new CBoss1_death;
	act->SetTag(this);
	act->Init();
	m_ActMap.insert(std::pair<const char*, CAct*>("boss_death", act));

	act = new CBoss1_attack2;
	act->SetTag(this);
	act->Init();
	m_ActMap.insert(std::pair<const char*, CAct*>("boss_attack2", act));
}

void CBoss1::Damage()
{
	m_Active = false;
}

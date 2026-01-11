#include "Mirror_idle.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Mirror.h"

CMirror_idle::CMirror_idle()
{
	m_Ani = 0;
	m_ALen = 0;
}

CMirror_idle::~CMirror_idle()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CMirror_idle::Init()
{
	m_curA = 0;
	if (m_Ani)
		return;
	m_ALen = 1;
	m_Ani = new CAni[m_ALen];
	for (int i = 0; i < m_ALen; ++i)
		m_Ani[i].Init();
	COutput* op = COutput::GetOP();
	char str1[128];
	char str2[128];

	for (int i = 0; i < 5; ++i)
	{
		sprintf_s(str1, 128, "pic\\bg\\lobby\\door_0%d.bmp", i);
		sprintf_s(str2, 128, "door%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("door0", "door0", 0, 0, 64, 128, 0x00FF00);
	op->AddPic("door1", "door1", 0, 0, 64, 128, 0x00FF00);
	op->AddPic("door2", "door2", 0, 0, 64, 128, 0x00FF00);
	op->AddPic("door3", "door3", 0, 0, 64, 128, 0x00FF00);
	op->AddPic("door4", "door4", 0, 0, 64, 128, 0x00FF00);

	m_Ani[0].AddFrame("door0", 0, -64, 8);
	m_Ani[0].AddFrame("door1", 0, -64, 8);
	m_Ani[0].AddFrame("door2", 0, -64, 8);
	m_Ani[0].AddFrame("door3", 0, -64, 8);
	m_Ani[0].AddFrame("door4", 0, -64, 8);
}

void CMirror_idle::Run()
{
	COutput* op = COutput::GetOP();
	CGameInput* gi = CGameInput::GetGI();
	ISX* isx = m_tag->GetSX();
	CRect* r = m_tag->GetRect();

	m_Ani[m_curA].SetPos(isx->pos.x, isx->pos.y);
	m_Ani[m_curA].Run();
	if (m_Ani[m_curA].GetState() == A_STOP)
	{
		m_Ani[m_curA].RePlay();
	}

	r->SetTag(&isx->pos.x, &isx->pos.y);	
	r->SetRect(0, -64, 64, 128);
	r->Update();

}

void CMirror_idle::End()
{
}

void CMirror_idle::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CMirror_idle::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}

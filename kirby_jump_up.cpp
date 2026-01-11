#include "kirby_jump_up.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "EnemyManager.h"
#include "EWManager.h"

CKirby_jumpup::CKirby_jumpup()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_jumpup::~CKirby_jumpup()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_jumpup::Init()
{
	m_curA = 0;
	if (m_Ani)
		return;
	m_ALen = 2;
	m_Ani = new CAni[m_ALen];
	for (int i = 0; i < m_ALen; ++i)
		m_Ani[i].Init();
	COutput* op = COutput::GetOP();
	char str1[128];
	char str2[128];

	for (int i = 0; i < 1; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_jump\\jump_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_jump%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("kirby_jump0", "kirby_jump0", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("-kirby_jump0", "-kirby_jump0", 0, 0, 88, 88, 0x00FF00);
	m_Ani[0].AddFrame("kirby_jump0", 0, -43, 4);
	m_Ani[1].AddFrame("-kirby_jump0", 0, -43, 4);
}

void CKirby_jumpup::Run()
{
	CGameInput* gi = CGameInput::GetGI();
	COutput* op = COutput::GetOP();
	SX* sx = m_tag->GetSX();
	CRect* r = m_tag->GetRect();
	CBM* bm = CBM::GetBM();

	//����ı�
	if (sx->dir == DIR_RIGHT)
		m_curA = 0;
	else if (sx->dir == DIR_LEFT)
		m_curA = 1;
	else if(sx->face == RIGHT)
		m_curA = 0;
	else if(sx->face == LEFT)
		m_curA = 1;

	m_Ani[m_curA].SetPos(sx->pos.x, sx->pos.y);
	m_Ani[m_curA].Run();
	if (m_Ani[m_curA].GetState() == A_STOP)
		m_Ani[m_curA].RePlay();

	//����hero����ײ����
	r->SetTag(&sx->pos.x, &sx->pos.y);	//�����ι�����hero������
	r->SetRect(0, -36, 80, 75);
	r->Update();

	//״̬�ĸı�
	//���Ƽ�
	if (gi->GetKeyDown(_GI_K_D))
	{
		sx->dir = DIR_RIGHT;
	}
	else if (gi->GetKeyDown(_GI_K_D) == false)
	{
		sx->dir = DIR_IDLE;
	}
	//���Ƽ�
	if (gi->GetKeyDown(_GI_K_A))
	{
		sx->dir = DIR_LEFT;
	}
	//��Ծ��
	if (gi->GetKeyDown(_GI_K_K))
	{
		sx->state = DIR_UP;
		if (gi->GetKeyState(_GI_K_K) == _KS_UC)
		{
			if (gi->GetKeyDown(_GI_K_K))
			{
				m_tag->SetNextAct("kirby_airstart");
				m_Ani[m_curA].RePlay();
			}
		}
		if (gi->GetKeyState(_GI_K_W) == _KS_DC)
		{
			m_tag->SetNextAct("kirby_airstart");
			m_Ani[m_curA].RePlay();
		}
	}
	else if (gi->GetKeyDown(_GI_K_K) == false)
	{
		sx->state = DIR_DOWN;
	}

	//ˮƽ״̬����Ϊ
	//����
	if (sx->dir == DIR_RIGHT)
	{
		m_curA = 0;
		sx->curSpeed.x += sx->a * CKJ::GetKJ()->GetDeltaTime();
		if (sx->curSpeed.x >= sx->maxSpeed.x)
			sx->curSpeed.x = sx->maxSpeed.x;
		sx->pos.x += sx->curSpeed.x;
		if (sx->curSpeed.x > 0)
		{
			sx->face = RIGHT;
		}
	}
	//����
	if (sx->dir == DIR_LEFT)
	{
		m_curA = 1;
		sx->curSpeed.x -= sx->a * CKJ::GetKJ()->GetDeltaTime();
		if (sx->curSpeed.x <= -sx->maxSpeed.x)
			sx->curSpeed.x = -sx->maxSpeed.x;
		sx->pos.x += sx->curSpeed.x;
		if (sx->curSpeed.x < 0)
		{
			sx->face = LEFT;
		}
	}
	//ֹͣ
	if (sx->dir == DIR_IDLE)
	{
		sx->curSpeed -= sx->a * CKJ::GetKJ()->GetDeltaTime();
		if (sx->curSpeed.x <= 0)
			sx->curSpeed.x = 0;
		if(sx->face == RIGHT)
			sx->pos.x += sx->curSpeed.x;
		else if(sx->face == LEFT)
			sx->pos.x -= sx->curSpeed.x;
	}
	//����ı�
	if (sx->dir == DIR_RIGHT)
		m_curA = 0;
	else if (sx->dir == DIR_LEFT)
		m_curA = 1;
	else if (sx->face == RIGHT)
		m_curA = 0;
	else if (sx->face == LEFT)
		m_curA = 1;

	//ˮƽ������ײ�ж�
	r->Update();
	if (bm->isCollision(r, sx->face))
	{
		sx->curSpeed.x = 0;
	}

	//��ֱ״̬����Ϊ
	//��Ծ
	if (sx->state == DIR_UP)
	{
		sx->curSpeed.y -= sx->g * CKJ::GetKJ()->GetDeltaTime();
		if (sx->curSpeed.y <= 0)
		{
			sx->curSpeed.y = 0;
			sx->state = DIR_DOWN;
		}
		sx->pos.y -= sx->curSpeed.y;
	}
	//�л��½�
	if (sx->state == DIR_DOWN)
	{
		sx->curSpeed.y = 0;
		m_tag->SetNextAct("kirby_jump_flip");
		m_Ani[m_curA].RePlay();
	}

	//��ֱ������ײ���
	r->Update();
	if (bm->isCollision(r, DIR_UP))
	{
		sx->state = DIR_DOWN;
		m_tag->SetNextAct("kirby_jump_flip");
		m_Ani[m_curA].RePlay();
	}

	//������
	CEM* em = CEM::GetEM();
	if (sx->invincibleFrames <= 0 && em->isDetected(r))
	{
		sx->hp -= 1;
		sx->invincibleFrames = 60;
		SetNext("kirby_damage");
		m_Ani[m_curA].RePlay();
	}

	//�������ӵ�
	CEWManager* ebm = CEWManager::GetEWManager();
	if (sx->invincibleFrames <= 0 && ebm->isDetected(r))
	{
		sx->hp -= 1;
		sx->invincibleFrames = 60;
		SetNext("kirby_damage");
		m_Ani[m_curA].RePlay();
	}
}

void CKirby_jumpup::End()
{
}

void CKirby_jumpup::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CKirby_jumpup::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}

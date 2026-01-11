#include "Enemy2_damageB.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy2.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "CutterItem.h"
#include "ItemManager.h"

// ���캯��
CEnemy2_DamageB::CEnemy2_DamageB()
{
    m_Ani = 0;
    m_ALen = 0;
}

// ��������
CEnemy2_DamageB::~CEnemy2_DamageB()
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;
        else
            delete[] m_Ani;
    }
}

// ��ʼ���˺�B�����������������˺���
void CEnemy2_DamageB::Init()
{
    m_curA = 0;

    if (m_Ani)
        return;

    m_ALen = 2;  // �������򶯻�
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();

    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];

    // �����˺�����ͼƬ����֡������
    for (int i = 0; i < 2; ++i)
    {
        sprintf_s(str1, 128, "pic\\enemy\\sir kibble\\damage_0%d.bmp", i);
        sprintf_s(str2, 128, "enemy2_damage%d", i);
        op->AddBmpAndMirror(str1, str2);
    }

    // ��������˺�֡
    op->AddPic("enemy2_damage0", "enemy2_damage0", 0, 0, 92, 96, 0x00FF00);
    op->AddPic("enemy2_damage1", "enemy2_damage1", 0, 0, 92, 96, 0x00FF00);

    // ��������˺�֡
    op->AddPic("-enemy2_damage0", "-enemy2_damage0", 0, 0, 92, 96, 0x00FF00);
    op->AddPic("-enemy2_damage1", "-enemy2_damage1", 0, 0, 92, 96, 0x00FF00);

    // ���������˺���������֡ѭ����
    m_Ani[0].AddFrame("enemy2_damage0", -1, -35, 4);
    m_Ani[0].AddFrame("enemy2_damage1", -1, -35, 4);

    // ���������˺���������֡ѭ����
    m_Ani[1].AddFrame("-enemy2_damage0", 1, -35, 4);
    m_Ani[1].AddFrame("-enemy2_damage1", 1, -35, 4);

    m_Ani[0].RePlay();
    m_Ani[1].RePlay();
}

// ���ж����߼����˺�B�����������к�Ļ���Ч����
void CEnemy2_DamageB::Run()
{
    COutput* op = COutput::GetOP();
    ESX* esx = m_tag->GetSX();
    CRect* r = m_tag->GetRect();
    CBM* bm = CBM::GetBM();
    CHero* hero = CHero::GetHero();
    SX* hsx = hero->GetSX();

    // ���ݷ���ѡ�񶯻�
    if (esx->dir == DIR_RIGHT)
        m_curA = 0;
    else if (esx->dir == DIR_LEFT)
        m_curA = 1;
    else if (esx->face == RIGHT)
        m_curA = 0;
    else if (esx->face == LEFT)
        m_curA = 1;

    // ���ö���λ�ò�����
    m_Ani[m_curA].SetPos(esx->pos.x, esx->pos.y);
    m_Ani[m_curA].Run();

    // ����������Ϻ���״̬�л�
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        // �������ֵ�ľ���λ�õ���2000����������
        if (esx->hp <= 0 && esx->pos.y > 2000)
        {
            m_tag->Damage();  // ���õ����˺�����
        }
        // �������ֵ�ľ����ո�����������ڣ�
        else if (esx->hp <= 0)
        {
            // ���������������
            CCutterItem* item = new CCutterItem;
            ISX* isx = item->GetSX();
            
            // ���õ���λ��Ϊ���˵�ǰλ��
            isx->pos.x = esx->pos.x;
            isx->pos.y = esx->pos.y - 30;  // ���Ե�ƫ��
            
            // ��ʼ������
            item->Init();
            
            // ���ӵ���������
            CIM* im = CIM::GetIM();
            im->AddItem(item);
            
            // ���ٵ���
            m_tag->Damage();
        }
        // �����������ֵ���л����ƶ�״̬
        else if (esx->hp > 0)
        {
            m_tag->SetNextAct("enemy2_move");
        }
        m_Ani[m_curA].RePlay();  // ���²��Ŷ���
    }

    // ��ֱ�ٶȴ������ϵ���Ч����
    esx->curSpeed.y -= 50 * CKJ::GetKJ()->GetDeltaTime();  // ����
    if (esx->curSpeed.y <= -esx->maxSpeed.y)  // ������������ٶ�
    {
        esx->curSpeed.y = -esx->maxSpeed.y;
    }
    esx->pos.y -= esx->curSpeed.y;  // ����Y��λ�ã������ƶ���

    // ˮƽ�ƶ�������Ӣ��������
    if (hsx->face == RIGHT)  // ���Ӣ�������ң����������ƶ�
        esx->pos.x += esx->maxSpeed.x;
    else                     // ���Ӣ�������󣬵��������ƶ�
        esx->pos.x -= esx->maxSpeed.x;

    r->Update();  // ������ײ����
}

void CEnemy2_DamageB::End()
{
    // �������������գ�
}

// ������һ������
void CEnemy2_DamageB::SetNext(const char* key)
{
    m_tag->SetNextAct(key);
}

// ��ȡ��ǰ֡��Ϣ
FRAME* CEnemy2_DamageB::GetFrame()
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
#include "Enemy2.h"
#include "Enemy2_move.h"
#include "Enemy2_attack.h"
#include "Enemy2_damageA.h"
#include "Enemy2_damageB.h"

// ��ʼ��Enemy2���ڶ��ֵ������ͣ�
void CEnemy2::Init()
{
    m_Active = true;           // ����Ϊ�״̬
    m_sx.dir = DIR_LEFT;       // ��ʼ��������
    m_sx.state = DIR_DOWN;     // ��ʼ״̬Ϊ����
    m_sx.face = DIR_IDLE;      // ��ʼ����Ϊ����
    m_sx.maxSpeed.x = 5;       // X������ٶ�
    m_sx.maxSpeed.y = 20;      // Y������ٶ�
    m_sx.curSpeed.x = 0;       // ��ǰX���ٶ�Ϊ0
    m_sx.curSpeed.y = 20;      // ��ǰY���ٶ�
    m_sx.a = 24;               // ˮƽ���ٶ�
    m_sx.g = 300;              // �������ٶ�
    m_sx.hp = 2;               // ����ֵΪ2����Enemy1��ͬ��

    CAct* act;

    // ��ʼ���ƶ�����
    act = new CEnemy2_Move;
    act->SetTag(this);         // ������ǰ���˶���
    act->Init();               // ��ʼ������
    m_ActMap.insert(std::pair<const char*, CAct*>("enemy2_move", act));
    m_curAct = act;            // ����Ϊ��ǰ����

    // ��ʼ��������������䷢���ɱ꣩
    act = new CEnemy2_Attack;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("enemy2_attack", act));

    // ��ʼ���˺�����A������������Ӵ��˺���
    act = new CEnemy2_DamageA;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("enemy2_damageA", act));

    // ��ʼ���˺�����B�����������������˺���
    act = new CEnemy2_DamageB;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("enemy2_damageB", act));
}

// Enemy2�ܵ��˺�
void CEnemy2::Damage()
{
    m_Active = false;  // ����Ϊ�ǻ״̬
}
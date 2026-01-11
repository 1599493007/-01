#include "Enemy3.h"
#include "Enemy3_move.h"
#include "Enemy3_damageA.h"
#include "Enemy3_damageB.h"
#include "Enemy3_attack.h"

// ��ʼ��Enemy3�������ֵ������ͣ�
void CEnemy3::Init()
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
    m_sx.hp = 2;               // ����ֵΪ2����Enemy1��Enemy2��ͬ��

    CAct* act;

    // 初始化移动动作
    act = new CEnemy3_Move;
    act->SetTag(this);         // 绑定到当前敌人对象
    act->Init();               // 初始化动作
    m_ActMap.insert(std::pair<const char*, CAct*>("enemy3_move", act));
    m_curAct = act;            // 设置为当前动作

    // 初始化攻击动作（放锁链）
    act = new CEnemy3_Attack;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("enemy3_attack", act));

    // 初始化受伤动作A（轻微受伤）
    act = new CEnemy3_DamageA;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("enemy3_damageA", act));

    // ��ʼ���˺�����B�����������������˺���
    act = new CEnemy3_DamageB;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("enemy3_damageB", act));
}

// Enemy3�ܵ��˺�
void CEnemy3::Damage()
{
    m_Active = false;  // ����Ϊ�ǻ״̬
}
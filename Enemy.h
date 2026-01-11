#pragma once

//方向宏
#define DIR_LEFT  4	//向左
#define DIR_RIGHT 6	//向右
#define DIR_UP    8	//向上
#define DIR_DOWN  2	//向下
#define DIR_IDLE  5	//停止
//面向宏
#define RIGHT 6
#define LEFT  4

#include <map>
#include "Rect.h"
#include "Vector2.h"
class CAct;
struct FRAME;

//英雄属性
struct ESX
{
	Vector2 pos;	//位置
	int dir;	//方向	4左 6右 5不动
	int state;	//状态	8上升 5接地 2下落
	int face;	//面向	-1左 1右
	Vector2 curSpeed;	//当前速度
	Vector2 maxSpeed;	//最大速度
	float a;	//水平加速度
	float g;	//重力加速度

	int hp;	//血量
};

class CEnemy
{
protected:
	ESX m_sx;	//属性
	std::map<const char*, CAct*> m_ActMap;	//行为树
	CAct* m_curAct;	//当前行为
	const char* m_next = 0;	//下一个行为
	CRect m_Rect;	//碰撞矩形
	bool m_Active;	//是否有效
public:
	virtual void Init();
	void Run();
	void End();

	void SetNextAct(const char* key);	//设置下一个行为
	ESX* GetSX();	//得到属性
	CRect* GetRect();	//得到矩形
	FRAME* GetFrame();	//得到当前帧

	virtual void Damage();	//受到伤害
	bool isAct();	//是否还有效
	bool isDead;
};
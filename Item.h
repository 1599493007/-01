#pragma once
#include <map>
#include "Rect.h"
#include "Vector2.h"
class CAct;
struct FRAME;

//物品属性
struct ISX
{
	Vector2 pos;	//位置
	int dir;	//方向	4左 6右 5不动
	int speed;
};

class CItem
{
protected:
	ISX m_sx;	//属性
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
	ISX* GetSX();	//得到属性
	CRect* GetRect();	//得到矩形
	FRAME* GetFrame();	//得到当前帧

	virtual void Damage();	//造成伤害
	bool isAct();	//是否还有效
	virtual const char* GetNextScene() = 0;
	virtual void SetNextScene(const char* nextScene) = 0;
};
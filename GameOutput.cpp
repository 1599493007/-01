#include "GameOutput.h"
#pragma comment(lib, "msimg32.lib")

COutput* COutput::p = 0;
_w64 long __stdcall WindowProc(HWND hWnd, unsigned int uMsg,	//消息类型
	_w64 unsigned int wParam, _w64 long lParam);

COutput::COutput()
{
	m_MainDC = 0;
	m_BackDC = 0;
	m_cw = 0;
	m_ch = 0;
	m_hWnd = 0;
}

COutput::COutput(const COutput& that)
{
}

inline void COutput::_drawLine(float x1, float y1, float x2, float y2, unsigned int c, int w)
{
	if (w < 1)
		w = 1;
	HPEN np = CreatePen(PS_SOLID, w, c);
	HPEN op = (HPEN)SelectObject(m_BackDC, np);

	MoveToEx(m_BackDC, x1, y1, 0);
	LineTo(m_BackDC, x2, y2);

	SelectObject(m_BackDC, op);
	DeleteObject(np);
}

COutput::~COutput()
{

}

COutput* COutput::GetOP()
{
	if (p == nullptr)
		p = new COutput;
	return p;
}

void COutput::Init(int w, int h, HWND hWnd)
{
	if (m_hWnd)
		return;
	m_cw = w;
	m_ch = h;
	m_hWnd = hWnd;
	
	m_MainDC = GetDC(hWnd);
	if (m_MainDC == nullptr)
		return;
	m_BackDC = CreateCompatibleDC(m_MainDC);
	HBITMAP hbmp = CreateCompatibleBitmap(m_MainDC, m_cw, m_ch);
	
	DeleteObject(SelectObject(m_BackDC, hbmp));
	DeleteObject(hbmp);
	hbmp = 0;
	//开启高级绘制模式
	SetGraphicsMode(m_BackDC, GM_ADVANCED);
}
	

void COutput::Begin()
{
	m_BG.clear();
	m_YJ3.clear();
	m_YJ2.clear();
	m_YJ1.clear();
	m_LG3.clear();
	m_LG2.clear();
	m_LG1.clear();
	m_JJ1.clear();
	m_JJ2.clear();
	m_JJ3.clear();
	m_TEST.clear();
	m_UI.clear();
	//清空后备设备为白色
	BitBlt(m_BackDC, 0, 0, m_cw, m_ch, 0, 0, 0, WHITENESS);
}

void COutput::End()
{
	int size;
	size = m_BG.size();
	for (int i = 0; i < size; ++i)
	{
		PIC* pic = m_BG[i].pic;
		TransparentBlt(m_BackDC, m_BG[i].m.eDx, m_BG[i].m.eDy, pic->w, pic->h,
			pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
	}
	size = m_YJ3.size();
	for (int i = 0; i < size; ++i)
	{
		PIC* pic = m_YJ3[i].pic;
		TransparentBlt(m_BackDC, m_YJ3[i].m.eDx, m_YJ3[i].m.eDy, pic->w, pic->h,
			pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
	}
	size = m_YJ2.size();
	for (int i = 0; i < size; ++i)
	{
		PIC* pic = m_YJ2[i].pic;
		TransparentBlt(m_BackDC, m_YJ2[i].m.eDx, m_YJ2[i].m.eDy, pic->w, pic->h,
			pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
	}
	size = m_YJ1.size();
	for (int i = 0; i < size; ++i)
	{
		PIC* pic = m_YJ1[i].pic;
		TransparentBlt(m_BackDC, m_YJ1[i].m.eDx, m_YJ1[i].m.eDy, pic->w, pic->h,
			pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
	}
	XFORM m2 = {};
	m2.eM11 = 1.0f;
	m2.eM22 = 1.0f;
	size = m_LG3.size();
	for (int i = 0; i < size; ++i)
	{
		PIC* pic = m_LG3[i].pic;
		SetWorldTransform(m_BackDC, &m_LG3[i].m);
		TransparentBlt(m_BackDC, -pic->w / 2, -pic->h / 2, pic->w, pic->h,
			pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
		SetWorldTransform(m_BackDC, &m2);
	}
	size = m_LG2.size();
	for (int i = 0; i < size; ++i)
	{
		PIC* pic = m_LG2[i].pic;
		SetWorldTransform(m_BackDC, &m_LG2[i].m);
		TransparentBlt(m_BackDC, -pic->w / 2, -pic->h / 2, pic->w, pic->h,
			pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
		SetWorldTransform(m_BackDC, &m2);
	}
	size = m_LG1.size();
	for (int i = 0; i < size; ++i)
	{
		PIC* pic = m_LG1[i].pic;
		SetWorldTransform(m_BackDC, &m_LG1[i].m);
		TransparentBlt(m_BackDC, -pic->w / 2, -pic->h / 2, pic->w, pic->h,
			pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
		SetWorldTransform(m_BackDC, &m2);
	}
	size = m_JJ1.size();
	for (int i = 0; i < size; ++i)
	{
		PIC* pic = m_JJ1[i].pic;
		SetWorldTransform(m_BackDC, &m_JJ1[i].m);
		TransparentBlt(m_BackDC, -pic->w / 2, -pic->h / 2, pic->w, pic->h,
			pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
		SetWorldTransform(m_BackDC, &m2);
	}
	size = m_JJ2.size();
	for (int i = 0; i < size; ++i)
	{
		PIC* pic = m_JJ2[i].pic;
		SetWorldTransform(m_BackDC, &m_JJ2[i].m);
		TransparentBlt(m_BackDC, -pic->w / 2, -pic->h / 2, pic->w, pic->h,
			pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
		SetWorldTransform(m_BackDC, &m2);
	}
	size = m_JJ3.size();
	for (int i = 0; i < size; ++i)
	{
		PIC* pic = m_JJ3[i].pic;
		SetWorldTransform(m_BackDC, &m_JJ3[i].m);
		TransparentBlt(m_BackDC, -pic->w / 2, -pic->h / 2, pic->w, pic->h,
			pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
		SetWorldTransform(m_BackDC, &m2);
	}
	size = m_UI.size();
	for (int i = 0; i < size; ++i)
	{
		PIC* pic = m_UI[i].pic;
		SetWorldTransform(m_BackDC, &m_UI[i].m);
		TransparentBlt(m_BackDC, -pic->w/2, -pic->h/2, pic->w, pic->h,
			pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
		SetWorldTransform(m_BackDC, &m2);
	}
	size = m_TEST.size();
	for (int i = 0; i < size; ++i)
	{
		_PG r = m_TEST[i];
		_drawLine(r.L, r.T, r.R, r.T, r.c, 1);
		_drawLine(r.R, r.B, r.R, r.T, r.c, 1);
		_drawLine(r.R, r.B, r.L, r.B, r.c, 1);
		_drawLine(r.L, r.T, r.L, r.B, r.c, 1);
	}
	BitBlt(m_MainDC, 0, 0, m_cw, m_ch, m_BackDC, 0, 0, SRCCOPY);
}

void COutput::SetPos(int x, int y)
{
	m_cx = x;
	m_cy = y;
}

bool COutput::AddBmp(const char* fn, const char* key)
{
	if (fn == 0 || key == 0)
		return 0;
	//检测key是否被用过
	std::map<std::string, HDC>::iterator it;
	
	it = m_DCMap.find(key);
	if (it != m_DCMap.end())
	{
		return 0;
	}
	
	// 尝试加载BMP文件
	HBITMAP hbmp = (HBITMAP)LoadImage(
		0,			//如果是外部加载数据 那么 此处填0  否则填 hInstance
		fn,	//位图文件的路径 此处是相对路径
		IMAGE_BITMAP,	//图片格式
		0,				//加载的起点位置 left  0 0 表示全部加载
		0,				//加载的起点位置 top
		LR_LOADFROMFILE);	//加载模式 表示从外部文件加载
	
	// 如果BMP加载失败，尝试加载PNG
	if(hbmp == 0)
	{
		// 构造PNG文件路径
		char pngfn[256];
		strcpy_s(pngfn, 256, fn);
		// 替换扩展名为.png
		int len = strlen(pngfn);
		if(len > 4)
		{
			strcpy_s(pngfn + len - 4, 256 - len + 4, ".png");
			hbmp = (HBITMAP)LoadImage(0, pngfn, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
		}
	}
	
	if(hbmp == 0)
		return false;
	HDC bmpdc;
	bmpdc = CreateCompatibleDC(m_MainDC);

	DeleteObject(SelectObject(bmpdc, hbmp));
	DeleteObject(hbmp);

	m_DCMap.insert(std::pair<std::string, HDC>(key, bmpdc));
	return true;
}

bool COutput::AddBmpAndMirror(const char* fn, const char* key)
{
	if (fn == 0 || key == 0)
		return 0;
	//检测key是否被用过
	std::map<std::string, HDC>::iterator it;

	it = m_DCMap.find(key);
	if (it != m_DCMap.end())
	{
		return 0;
	}
	//加载位图
	HBITMAP hbmp = (HBITMAP)LoadImage(
		0,            //如果是外部加载数据 那么 此处填0  否则填 hInstance
		fn,    //位图文件的路径 此处是相对路径
		IMAGE_BITMAP,    //图片格式
		0,                //加载的起点位置 left  0 0 表示全部加载
		0,                //加载的起点位置 top
		LR_LOADFROMFILE);    //加载模式 表示从外部文件加载
	if (hbmp == 0)
		return false;
	BITMAP bitmap;
	GetObject(hbmp, sizeof(BITMAP), &bitmap);

	HDC bmpdc;
	bmpdc = CreateCompatibleDC(m_MainDC);
	int w = bitmap.bmWidth;
	int h = bitmap.bmHeight;
	DeleteObject(SelectObject(bmpdc, hbmp));
	DeleteObject(hbmp);
	m_DCMap.insert(std::pair<std::string, HDC>(key, bmpdc));


	HDC mirrorhdc;
	mirrorhdc = CreateCompatibleDC(bmpdc);
	HBITMAP hMirroredBmp = CreateCompatibleBitmap(bmpdc, w, h);
	DeleteObject(SelectObject(mirrorhdc, hMirroredBmp));
	StretchBlt(mirrorhdc, w - 1, 0, -w, h, bmpdc, 0, 0, w, h, SRCCOPY);

	std::string str = "-";
	str += key;
	m_DCMap.insert(std::pair<std::string, HDC>(str, mirrorhdc));

	return true;
}

bool COutput::AddPic(const char* bmpkey, const char* pickey, int offx, int offy, int w, int h, unsigned int c)
{
	if(bmpkey == 0 || pickey == 0)
		return false;
	//判断 pickey 是否被使用
	std::map<std::string, PIC>::iterator it;
	it = m_PicMap.find(pickey);
	if (it != m_PicMap.end())
		return 0;

	//通过bmpkey 找到对应DC
	std::map<std::string, HDC>::iterator it2;
	it2 = m_DCMap.find(bmpkey);
	if (it2 == m_DCMap.end())
	{
		return 0;
	}

	PIC pic;
	pic.dc = it2->second;
	pic.offx = offx;
	pic.offy = offy;
	pic.c = c;
	pic.w = w;
	pic.h = h;
	m_PicMap.insert(std::pair<std::string, PIC>(pickey, pic));
	return true;
}

void COutput::DrawBG(const char* key, int x, int y)
{
	if (key == 0)
		return;
	std::map<std::string, PIC>::iterator it;
	it = m_PicMap.find(key);
	if (it == m_PicMap.end())
		return;
	_BMP bmp;
	bmp.pic = &it->second;
	bmp.m.eDx = x;
	bmp.m.eDy = y;
	m_BG.push_back(bmp);
}

void COutput::DrawYJ(const char* key, int x, int y, int level, float s)
{
	if (key == 0 || s >= 1)
		return;
	std::map<std::string, PIC>::iterator it;
	it = m_PicMap.find(key);
	if (it == m_PicMap.end())
		return;
	_BMP bmp;
	bmp.pic = &it->second;
	bmp.m.eM11 = 1.0f;
	bmp.m.eM12 = 0;
	bmp.m.eM21 = 0;
	bmp.m.eM22 = 1.0f;
	bmp.m.eDx = x - m_cx * s;
	bmp.m.eDy = y - m_cy * s;
	switch (level)
	{
	case LEVEL_YJ1: m_YJ1.push_back(bmp); break;
	case LEVEL_YJ2: m_YJ2.push_back(bmp); break;
	case LEVEL_YJ3: m_YJ3.push_back(bmp); break;
	}

}

void COutput::DrawJJ(const char* key, int x, int y, int level, float s)
{
	if (key == 0 || s < 1)
		return;
	std::map<std::string, PIC>::iterator it;
	it = m_PicMap.find(key);
	if (it == m_PicMap.end())
		return;
	_BMP bmp;
	bmp.pic = &it->second;
	bmp.m.eM11 = 1.0f;
	bmp.m.eM12 = 0;
	bmp.m.eM21 = 0;
	bmp.m.eM22 = 1.0f;
	bmp.m.eDx = x - m_cx * s;
	bmp.m.eDy = y - m_cy * s;
	switch (level)
	{
	case LEVEL_JJ1: m_JJ1.push_back(bmp); break;
	case LEVEL_JJ2: m_JJ2.push_back(bmp); break;
	case LEVEL_JJ3: m_JJ3.push_back(bmp); break;
	}
}

void COutput::DrawJJ(const char* key, XFORM* m, float s, int level)
{
	if (key == 0 || s < 1)
		return;
	std::map<std::string, PIC>::iterator it;
	it = m_PicMap.find(key);
	if (it == m_PicMap.end())
		return;
	_BMP bmp;
	bmp.pic = &it->second;
	bmp.m = *m;
	bmp.m.eDx -= m_cx * s;
	bmp.m.eDy -= m_cy * s;
	switch (level)
	{
	case LEVEL_JJ1: m_YJ1.push_back(bmp); break;
	case LEVEL_JJ2: m_YJ2.push_back(bmp); break;
	case LEVEL_JJ3: m_YJ3.push_back(bmp); break;
	}
}

void COutput::DrawPic(const char* key, int x, int y, int level, float sx, float sy)
{
	if (key == 0)
		return;
	std::map<std::string, PIC>::iterator it;
	it = m_PicMap.find(key);
	if (it == m_PicMap.end())
		return ;
	
	_BMP bmp;
	bmp.pic = &it->second;
	bmp.m.eM11 = sx;
	bmp.m.eM12 = 0;
	bmp.m.eM21 = 0;
	bmp.m.eM22 = sy;
	bmp.m.eDx = x - m_cx;
	bmp.m.eDy = y - m_cy;
	switch (level)
	{
	case LEVEL_LG1: m_LG1.push_back(bmp); break;
	case LEVEL_LG2: m_LG2.push_back(bmp); break;
	case LEVEL_LG3: m_LG3.push_back(bmp); break;
	}
}

void COutput::DrawUI(const char* key, int x, int y, int level, float sx, float sy)
{
	if (key == 0)
		return;
	std::map<std::string, PIC>::iterator it;
	it = m_PicMap.find(key);
	if (it == m_PicMap.end())
		return;

	_BMP bmp;
	bmp.pic = &it->second;
	bmp.m.eM11 = sx;
	bmp.m.eM12 = 0;
	bmp.m.eM21 = 0;
	bmp.m.eM22 = sy;
	bmp.m.eDx = x;
	bmp.m.eDy = y;
	switch (level)
	{
	case LEVEL_UI: m_UI.push_back(bmp); break;
	}
}

void COutput::DrawSJ(float x1, float y1, float x2, float y2, float x3, float y3, unsigned int c)
{
	HPEN np = CreatePen(PS_SOLID, 2, c);
	HPEN op = (HPEN)SelectObject(m_BackDC, np);
	HBRUSH nb = CreateSolidBrush(c);
	HBRUSH ob = (HBRUSH)SelectObject(m_BackDC, nb);
	POINT p3[3];
	p3[0].x = x1;
	p3[0].y = y1;
	p3[1].x = x2;
	p3[1].y = y2;
	p3[2].x = x3;
	p3[2].y = y3;
	Polygon(m_BackDC, p3, 3);

	SelectObject(m_BackDC, op);
	DeleteObject(np);
	SelectObject(m_BackDC, ob);
	DeleteObject(nb);
}

void COutput::DrawLine(float x1, float y1, float x2, float y2, unsigned int c)
{
	_drawLine(x1, y1, x2, y2, c, 1);
}

void COutput::DrawWenZi(const char* str, int x, int y)
{
	TextOut(m_BackDC, x, y, str, 100);
}

//void COutput::DrawUI(const char* key, int x, int y)
//{
//	if (key == 0)
//		return;
//	std::map<std::string, PIC>::iterator it;
//	it = m_PicMap.find(key);
//	if (it == m_PicMap.end())
//		return;
//	m_UI.push_back(it->second);
//}

void COutput::DrawPic(const char* key, XFORM* m, int level)
{
	if (key == 0 || m == 0)
		return;
	std::map<std::string, PIC>::iterator it;
	it = m_PicMap.find(key);
	if (it == m_PicMap.end())
		return;
	_BMP bmp;
	bmp.m = *m;
	bmp.m.eDx -= m_cx;
	bmp.m.eDy -= m_cy;
	bmp.pic = &it->second;
	switch (level)
	{
	case LEVEL_LG1: m_LG1.push_back(bmp); break;
	case LEVEL_LG2: m_LG2.push_back(bmp); break;
	case LEVEL_LG3: m_LG3.push_back(bmp); break;
	}

	/*SetWorldTransform(m_BackDC, m);
	TransparentBlt(m_BackDC, -pic->w/2, -pic->h/2, pic->w, pic->h,
		pic->dc, pic->offx, pic->offy, pic->w, pic->h, pic->c);
	XFORM m2 = {};
	m2.eM11 = 1.0f;
	m2.eM22 = 1.0f;
	SetWorldTransform(m_BackDC, &m2);*/
}

void COutput::DrawRect(float left, float right, float top, float bottom, unsigned int c)
{
	_PG r;
	r.L = left - m_cx;
	r.R = right - m_cx;
	r.T = top - m_cy;
	r.B = bottom - m_cy;
	r.c = c;
	m_TEST.push_back(r);
	/*_drawLine(left, top, right, top, c, 3);
	_drawLine(right, bottom, right, top, c, 3);
	_drawLine(right, bottom, left, bottom, c, 3);
	_drawLine(left, top, left, bottom, c, 3);*/
}



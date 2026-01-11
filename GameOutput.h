#pragma once
#include <windows.h>
#include <map>
#include <vector>
#include <string>

#define LEVEL_BG	0
#define IS_YJ(lv)	((lv >> 8) == 1) 
#define LEVEL_YJ1	0x0101
#define LEVEL_YJ2	0x0102
#define LEVEL_YJ3	0x0103
#define IS_LG(lv)	((lv >> 9) == 1)
#define LEVEL_LG1	0x0201
#define LEVEL_LG2	0x0202
#define LEVEL_LG3	0x0203
#define IS_JJ(lv)	((lv >> 10) == 1)
#define LEVEL_JJ1	0x0401
#define LEVEL_JJ2	0x0402
#define LEVEL_JJ3	0x0403
#define IS_UI(lv)	((lv >> 11) == 1)
#define LEVEL_UI	0x0801
#define LEVEL_TEST	999

class COutput
{
	struct PIC
	{
		HDC dc;
		int offx;
		int offy;
		int w;
		int h;
		unsigned int c;
	};

	struct _PG
	{
		float L;
		float R;
		float T;
		float B;
		unsigned int c;
	};

	struct _BMP
	{
		PIC* pic;
		XFORM m;
	};

	HDC m_MainDC;
	HDC m_BackDC;
	HWND m_hWnd;
	int m_cx;
	int m_cy;
	int m_cw;
	int m_ch;
	static COutput* p;
	COutput();
	COutput(const COutput& that);

	std::vector<_BMP> m_BG;
	std::vector<_BMP> m_YJ3;
	std::vector<_BMP> m_YJ2;
	std::vector<_BMP> m_YJ1;
	std::vector<_BMP> m_LG3;
	std::vector<_BMP> m_LG2;
	std::vector<_BMP> m_LG1;
	std::vector<_BMP> m_JJ1;
	std::vector<_BMP> m_JJ2;
	std::vector<_BMP> m_JJ3;
	std::vector<_PG> m_TEST;
	std::vector<_BMP> m_UI;

	std::map<std::string, HDC> m_DCMap;
	std::map<std::string, PIC> m_PicMap;
	inline void _drawLine(float x1, float y1, float x2, float y2, unsigned int c, int w = 3);
public:
	~COutput();
	static COutput* GetOP();

	void Init(int w, int h, HWND hWnd);
	void Begin();
	void End();

	void SetPos(int x, int y);

	bool AddBmp(const char* fn, const char* key);
	bool AddBmpAndMirror(const char* fn, const char* key);
	bool AddPic(const char* bmpkey, const char* pickey,
		int offx, int offy, int w, int h, unsigned int c);
			
	void DrawBG(const char* key, int x, int y);
	void DrawYJ(const char* key, int x, int y, int level, float s);
	void DrawJJ(const char* key, int x, int y, int level, float s);
	void DrawJJ(const char* key, XFORM* m, float s, int level = LEVEL_JJ3);
	void DrawPic(const char* key, int x, int y, int level = LEVEL_LG2,
		float sx = 1.0f, float sy = 1.0f);
	void DrawUI(const char* key, int x, int y, int level = LEVEL_UI,
		float sx = 1.0f, float sy = 1.0f);
	void DrawPic(const char* key, XFORM* m, int level = LEVEL_LG2);
	void DrawSJ(float x1, float y1, float x2, float y2, float x3, float y3, unsigned int c);
	void DrawLine(float x1, float y1, float x2, float y2, unsigned int c);
	void DrawWenZi(const char* str, int x, int y);
	//void DrawUI(const char* key, int x, int y);
	
	void DrawRect(float left, float right, float top, float bottom,
		unsigned int c = 0);

	bool DrawBmp(const char* key, int x, int y);

};

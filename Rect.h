#pragma once

class CRect
{
	float* m_tagx;
	float* m_tagy;

	int _ofx;
	int _ofy;
	int _w;
	int _h;

	int _l;
	int _r;
	int _t;
	int _b;

public:

	const int& left;
	const int& right;
	const int& top;
	const int& bottom;
	const int& rw;
	const int& rh;

	CRect();
	CRect(const CRect& that);
	CRect& operator=(const CRect& that);
	void SetTag(float* x, float* y);
	void SetRect(int x, int y, int w, int h);
	void SetLeft(int left);
	void SetRight(int right);
	void SetTop(int top);
	void SetBottom(int bot);
	int GetX()const;
	int GetY()const;
	void Update();

	bool isDetected(const CRect* r);
	bool isDetected_left(const CRect* r);
	bool isDetected_right(const CRect* r);
	bool isDetected_top(const CRect* r);
	bool isDetected_bottom(const CRect* r);
};
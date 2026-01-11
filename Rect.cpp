#include "Rect.h"

CRect::CRect()
	:
	left(_l),right(_r),top(_t),bottom(_b),
	rw(_w),rh(_h)
{
	m_tagx = 0;
	m_tagy = 0;
	_ofx = 0;
	_ofy = 0;
	_w = 0;
	_h = 0;
}

CRect::CRect(const CRect& that)
	:
	left(_l), right(_r), top(_t), bottom(_b),
	rw(_w), rh(_h)
{
	m_tagx = that.m_tagx;
	m_tagy = that.m_tagy;
	_ofx = that._ofx;
	_ofy = that._ofy;
	_w = that._w;
	_h = that._h;
	_l = that._l;
	_r = that._r;
	_t = that._t;
	_b = that._b;
}

CRect& CRect::operator=(const CRect& that)
{
	m_tagx = that.m_tagx;
	m_tagy = that.m_tagy;
	_ofx = that._ofx;
	_ofy = that._ofy;
	_w = that._w;
	_h = that._h;
	_l = that._l;
	_r = that._r;
	_t = that._t;
	_b = that._b;
	return *this;
}

void CRect::SetTag(float* x, float* y)
{
	m_tagx = x;
	m_tagy = y;
}

void CRect::SetRect(int x, int y, int w, int h)
{
	if (w < 1 || h < 1)
		return;
	_ofx = x;
	_ofy = y;
	_w = w;
	_h = h;
}

void CRect::SetLeft(int left)
{
	_l = left;
	_r = _l + _w - 1;
	left = _l + _w / 2;
	if (m_tagx)
		*m_tagx = left - _ofx;
	else
		_ofx = left;
}

void CRect::SetRight(int right)
{
	_r = right;
	_l = _r - _w + 1;
	right = _l + _w / 2;
	if (m_tagx)
		*m_tagx = right - _ofx;
	else
		_ofx = right;
}

void CRect::SetTop(int top)
{
	_t = top;
	_b = _t + _h - 1;
	top = _t + _h / 2;
	if (m_tagy)
		*m_tagy = top - _ofy;
	else
		_ofy = top;
}

void CRect::SetBottom(int bot)
{
	_b = bot;
	_t = _b - _h + 1;
	bot = _t + _h / 2;
	if (m_tagy)
		*m_tagy = bot - _ofy;
	else
		_ofy = bot;
}

bool CRect::isDetected(const CRect* r)
{
	if(r == 0)
		return false;
	if (left > r->right || right < r->left ||
		top > r->bottom || bottom < r->top)
		return false;
	return true;
}

bool CRect::isDetected_left(const CRect* r)
{
	if (r == 0)
		return false;
	if (r->right < left)
		return false;
	return true;
}

bool CRect::isDetected_right(const CRect* r)
{
	if (r == 0)
		return false;
	if (r->left > right)
		return false;
	return true;
}

bool CRect::isDetected_top(const CRect* r)
{
	if (r == 0)
		return false;
	if (r->bottom < top)
		return false;
	return true;
}

bool CRect::isDetected_bottom(const CRect* r)
{
	if (r == 0)
		return false;
	if (r->top > bottom)
		return false;
	return true;
}

int CRect::GetX() const
{
	int x = _ofx;
	if (m_tagx)
		x += *m_tagx;
	return x;
}

int CRect::GetY() const
{
	int y = _ofy;
	if (m_tagy)
		y += *m_tagy;
	return y;
}

void CRect::Update()
{
	_l = _ofx - _w / 2;
	if (m_tagx)
		_l += *m_tagx;
	_r = _l + _w - 1;

	_t = _ofy - _h / 2;
	if (m_tagy)
		_t += *m_tagy;
	_b = _t + _h - 1;
}



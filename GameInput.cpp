#include "GameInput.h"

CGameInput* CGameInput::p = nullptr;

CGameInput::CGameInput()
{
	m_Key[_GI_M_L] = VK_LBUTTON; 
	m_Key[_GI_M_M] = VK_MBUTTON; 
	m_Key[_GI_M_R] = VK_RBUTTON; 
	m_Key[_GI_K_A] = 'A'; 
	m_Key[_GI_K_B] = 'B'; 
	m_Key[_GI_K_C] = 'C'; 
	m_Key[_GI_K_D] = 'D'; 
	m_Key[_GI_K_E] = 'E'; 
	m_Key[_GI_K_F] = 'F'; 
	m_Key[_GI_K_G] = 'G'; 
	m_Key[_GI_K_H] = 'H'; 
	m_Key[_GI_K_I] = 'I'; 
	m_Key[_GI_K_J] = 'J'; 
	m_Key[_GI_K_K] = 'K'; 
	m_Key[_GI_K_L] = 'L'; 
	m_Key[_GI_K_M] = 'M'; 
	m_Key[_GI_K_N] = 'N'; 
	m_Key[_GI_K_O] = 'O'; 
	m_Key[_GI_K_P] = 'P'; 
	m_Key[_GI_K_Q] = 'Q'; 
	m_Key[_GI_K_R] = 'R'; 
	m_Key[_GI_K_S] = 'S'; 
	m_Key[_GI_K_T] = 'T'; 
	m_Key[_GI_K_U] = 'U'; 
	m_Key[_GI_K_V] = 'V'; 
	m_Key[_GI_K_W] = 'W'; 
	m_Key[_GI_K_X] = 'X'; 
	m_Key[_GI_K_Y] = 'Y'; 
	m_Key[_GI_K_Z] = 'Z'; 
	m_Key[_GI_K_0] = 0x30; 
	m_Key[_GI_K_1] = 0x31; 
	m_Key[_GI_K_2] = 0x32; 
	m_Key[_GI_K_3] = 0x33; 
	m_Key[_GI_K_4] = 0x34; 
	m_Key[_GI_K_5] = 0x35; 
	m_Key[_GI_K_6] = 0x36; 
	m_Key[_GI_K_7] = 0x37; 
	m_Key[_GI_K_8] = 0x38; 
	m_Key[_GI_K_9] = 0x39; 
	m_Key[_GI_K_F01] = VK_F1; 
	m_Key[_GI_K_F02] = VK_F2; 
	m_Key[_GI_K_F03] = VK_F3; 
	m_Key[_GI_K_F04] = VK_F4; 
	m_Key[_GI_K_F05] = VK_F5; 
	m_Key[_GI_K_F06] = VK_F6; 
	m_Key[_GI_K_F07] = VK_F7; 
	m_Key[_GI_K_F08] = VK_F8; 
	m_Key[_GI_K_F09] = VK_F9; 
	m_Key[_GI_K_F10] = VK_F10; 
	m_Key[_GI_K_F11] = VK_F11; 
	m_Key[_GI_K_F12] = VK_F12; 
	m_Key[_GI_K_ESC] = VK_ESCAPE; 
	m_Key[_GI_K_OEM_3] = VK_OEM_3; 
	m_Key[_GI_K_OEM_MINUS] = VK_OEM_MINUS; 
	m_Key[_GI_K_OEM_PLUS] = VK_OEM_PLUS; 
	m_Key[_GI_K_OEM_5] = VK_OEM_5; 
	m_Key[_GI_K_BACK] = VK_BACK;  
	m_Key[_GI_K_TAB] = VK_TAB; 
	m_Key[_GI_K_OEM_4] = VK_OEM_4; 
	m_Key[_GI_K_OEM_6] = VK_OEM_6; 
	m_Key[_GI_K_RETURN] = VK_RETURN; 
	m_Key[_GI_K_CAPITAL_LOCK] = VK_CAPITAL;  
	m_Key[_GI_K_OEM_1] = VK_OEM_1; 
	m_Key[_GI_K_OEM_7] = VK_OEM_7; 
	m_Key[_GI_K_L_SHIFT] = VK_LSHIFT; 
	m_Key[_GI_K_OEM_COMMA] = VK_OEM_COMMA; 
	m_Key[_GI_K_OEM_PERIOD] = VK_OEM_PERIOD; 
	m_Key[_GI_K_OEM_2] = VK_OEM_2; 
	m_Key[_GI_K_R_SHIFT] = VK_RSHIFT; 
	m_Key[_GI_K_L_CTRL] = VK_LCONTROL; 
	m_Key[_GI_K_L_ALT] = VK_LMENU; 
	m_Key[_GI_K_SPACE] = VK_SPACE; 
	m_Key[_GI_K_R_ALT] = VK_RMENU; 
	m_Key[_GI_K_R_CTRL] = VK_RCONTROL; 
	m_Key[_GI_K_PRINT_SCREEN] = VK_SNAPSHOT;  
	m_Key[_GI_K_SCROLL_LOCK] = VK_SCROLL;  
	m_Key[_GI_K_INSERT] = VK_INSERT; 
	m_Key[_GI_K_HOME] = VK_HOME; 
	m_Key[_GI_K_PAGE_UP] = VK_PRIOR;  
	m_Key[_GI_K_DELETE] = VK_DELETE; 
	m_Key[_GI_K_END] = VK_END; 
	m_Key[_GI_K_PAGE_DOWN] = VK_NEXT;  
	m_Key[_GI_K_UP] = VK_UP; 
	m_Key[_GI_K_DOWN] = VK_DOWN; 
	m_Key[_GI_K_LEFT] = VK_LEFT; 
	m_Key[_GI_K_RIGHT] = VK_RIGHT; 
	m_Key[_GI_NK_NUM_LOCK] = VK_NUMLOCK;  
	m_Key[_GI_NK_DIVIDE] = VK_DIVIDE; 
	m_Key[_GI_NK_MULTIPLY] = VK_MULTIPLY; 
	m_Key[_GI_NK_ADD] = VK_ADD; 
	m_Key[_GI_NK_SEPARATOR] = VK_SEPARATOR; 
	m_Key[_GI_NK_DECIMAL] = VK_DECIMAL; 
	m_Key[_GI_NK_0] = VK_NUMPAD0; 
	m_Key[_GI_NK_1] = VK_NUMPAD1; 
	m_Key[_GI_NK_2] = VK_NUMPAD2; 
	m_Key[_GI_NK_3] = VK_NUMPAD3; 
	m_Key[_GI_NK_4] = VK_NUMPAD4; 
	m_Key[_GI_NK_5] = VK_NUMPAD5; 
	m_Key[_GI_NK_6] = VK_NUMPAD6; 
	m_Key[_GI_NK_7] = VK_NUMPAD7; 
	m_Key[_GI_NK_8] = VK_NUMPAD8; 
	m_Key[_GI_NK_9] = VK_NUMPAD9; 

	for (unsigned int i = 0; i < _GI_KEY_NUM; ++i)
		m_KeyState[i] = _KS_UH;

	m_hWnd = nullptr;
}
CGameInput::CGameInput(const CGameInput& that)
{
}
CGameInput* CGameInput::GetGI()
{
	if (p == nullptr)
		p = new CGameInput;
	return p;
}
void CGameInput::Update()
{
	if (m_hWnd == nullptr || GetForegroundWindow() != m_hWnd)
	{
		for (unsigned int i = 0; i < _GI_KEY_NUM; ++i)
		{
			if(m_KeyState[i] == _KS_DC || m_KeyState[i] == _KS_DH)
				m_KeyState[i] = _KS_UC;
			else
				m_KeyState[i] = _KS_UH;
		}
		return;
	}

	for (unsigned int i = 0; i < _GI_KEY_NUM; ++i)
	{
		if(GetAsyncKeyState(m_Key[i]) & 0x8000)
		{
			if(m_KeyState[i] == _KS_UH || m_KeyState[i] == _KS_UC)
				m_KeyState[i] = _KS_DC;
			else
				m_KeyState[i] = _KS_DH;
		}
		else
		{
			if(m_KeyState[i] == _KS_UH || m_KeyState[i] == _KS_UC)
				m_KeyState[i] = _KS_UH;
			else
				m_KeyState[i] = _KS_UC;
		}
	}
}
int CGameInput::GetKeyState(unsigned char Key)
{
	if(Key < 0 || Key >= _GI_KEY_NUM)
		return _KS_IK;

	return m_KeyState[Key];
}

bool CGameInput::GetKeyDown(unsigned char Key)
{
	if (Key < 0 || Key >= _GI_KEY_NUM)
		return false;

	return m_KeyState[Key] == _KS_DC || m_KeyState[Key] == _KS_DH;
}

void CGameInput::SetHWND(HWND h)
{
	m_hWnd = h;
}

bool CGameInput::GetCursor(int* x, int* y)
{
	if (m_hWnd == nullptr)
		return false;
	POINT p;
	GetCursorPos(&p);

	ScreenToClient(m_hWnd, &p);

	*x = p.x;
	*y = p.y;

	RECT r;
	GetClientRect(m_hWnd, &r);
	
	return  TRUE == PtInRect(&r, p);
}
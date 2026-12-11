/******************************************************************************
MIT License

Copyright(c) 2026 René Pagel

Filename: StdElemDX.h
For more information see https://github.com/RePag-net/Include

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files(the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions :

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
******************************************************************************/
#ifndef StdElemDXH
#define StdElemDXH
//#ifndef HPROGDLGDX
#include "ProgDlgDX.h"
//#endif

/*
Zeichenmaske:
	A -> nur Grossbuchstaben
	a -> nur Kleinbuchstaben
	B -> alle Buchstaben und Sonderzeichen
	b -> nur Sonderzeichen
	X -> nur Hex-Zahlen
	Z -> alle Zeichen
	9 -> nur Ziffern
	8 -> Ziffern, Vorzeichen, Leerzeichen
	'' -> Selbstdarstellung

Datumformat:
	d    -> Tag ohne führende Null
	dd   -> Tag mit führende Null
	ddd  -> Wochentag zwei Buchstaben
	dddd -> Wochentag ganzes Wort
	M    -> Monat ohne führende Null
	MM   -> Monat mit führende Null
	MMM  -> Monat drei Buchstaben
	MMMM -> Monat ganzes Wort
	y    -> Jahr 2-stellig ohne führende Null
	yy   -> Jahr 2-stellig mit führende Null
	yyyy -> Jahr 4-stellig
	''   -> Selbstdarstellung

Zeitformat:
	h    -> 12-Stunden-Uhr ohne führende Null
	hh   -> 12-Stunden-Uhr mit führende Null
	H    -> 24-Stunden-Uhr ohne führende Null
	HH   -> 24-Stunden-Uhr mit führende Null
	m    -> Minuten ohne führende Null
	mm   -> Minuten mit führende Null
	s    -> Sekunden ohne führende Null
	ss   -> Sekunden mit führende Null
	t    -> Zeitmarke A oder P
	tt   -> Zeitmarke AM oder PM
	''   -> Selbstdarstellung
*/
namespace RePag
{
	namespace DirectX
	{
		//---------------------------------------------------------------------------------------------------------------------------------------
		constexpr BYTE  TXA_TOP = 0;
		constexpr BYTE  TXA_LEFT = 1;
		constexpr BYTE  TXA_RIGHT = 2;
		constexpr BYTE  TXA_BOTTOM = 4;
		constexpr BYTE  TXA_CENTERVERTICAL = 8;
		constexpr BYTE  TXA_CENTERHORIZONTAL = 16;

		#define ZV_KEINE 0
		#define ZV_BUCHSTABEN 1
		#define ZV_ZIFFERN 2
		#define ZV_SONDERBUCHSTABEN 4
		#define ZV_SONDERZEICHEN 8
		#define ZV_UBERLANGE 16
		#define ZV_SICHTBAR 32
		#define ZV_ALLE 15

		#define SGM_KEINWECHSEL 0
		#define SGM_EINAUS 1
		#define SGM_EINAUSINAKTIV 2

		#define BI_PIXEL 0
		#define BI_MILLIMETER 1

		#define LEF_RUND 0
		#define LEF_ECKIG 1

		constexpr BYTE SBI_MAX = 1;
		constexpr BYTE SBI_PAGE = 2;
		constexpr BYTE SBI_POS = 4;
		constexpr BYTE SBI_CHARACTER_WIDTH = 8;
		constexpr BYTE SBI_CHARACTER_HEIGHT = 16;
		constexpr BYTE SBI_ALL = 31;

		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COText : public COGraphic
		{
			private:

			protected:
				COStringA* vasContent;
				float fTextLine_maxwidth;
				unsigned char ucTextAlignment;
				D2D_SIZE_F szfCharacter;
				D2D1_COLOR_F crfText;
				ID2D1SolidColorBrush* ifTextColor;
				IDWriteTextFormat* ifText;
				void __vectorcall CharacterMetric(void);
				void __vectorcall TextAlignment(_In_ IDWriteTextLayout* ifTextLayout, _Out_ float& fTextWidth, _Out_ D2D1_POINT_2F& ptfText);
				void __vectorcall TextAlignment(_In_ IDWriteTextLayout* ifTextLayout, _Out_ float& fTextWidth, _Out_ D2D1_RECT_F& rcfText);
				void __vectorcall COTextV(_In_ const VMEMORY vmMemory, _In_z_ const char* pcClassName, _In_z_ const char* pcWindowName,
																	_In_ unsigned int uiIDElementA, _In_ STDeviceResources* pstDeviceResourcesA);

			public:
				VMEMORY __vectorcall COFreiV(void);
				HRESULT __vectorcall SetFont(STFont& stFont);
				void __vectorcall SetTextColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetTextColor(_In_ D2D1_COLOR_F& crfTextA);
				void __vectorcall TextAlignment(_In_ unsigned char ucTextAlignmentA);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport)  COSelect : public COText
		{
			private:

			protected:
				bool bDoNotCopy;
				char cSelect;
				HANDLE heCaret;
				HANDLE htCaret;
				HMENU hMenu;
				BYTE ucCaretStrength;
				D2D_POINT_2F ptfCaret;
				D2D1_COLOR_F crfCaret;
				ID2D1SolidColorBrush* ifCaretColor;
				D2D1_COLOR_F crfSelectBack;
				ID2D1SolidColorBrush* ifSelectBackColor;
				D2D1_COLOR_F crfSelectText;
				unsigned long ulCharacterPos;
				unsigned char ucCharacterSpecification;
				bool __vectorcall CharacterCheck(_In_ WPARAM wParam);
				bool __vectorcall GetTextPoint(_In_ char* pcText, _In_ unsigned long ulTextLength, _Out_ D2D_SIZE_F& szfTextPoint);
				inline long __vectorcall FloatToLong(_In_ float fNumber);
				void __vectorcall COSelectV(_In_ const VMEMORY vmMemory, _In_z_ const char* pcClassName, _In_z_ const char* pcWindowName,
																		_In_ unsigned int uiIDElementA, _In_ STDeviceResources* pstDeviceResourcesA);

			public:
				VMEMORY __vectorcall COFreiV(void);
				void __vectorcall SetSelectTextColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetSelectTextColor(_In_ D2D1_COLOR_F& crfSelectTextA);
				void __vectorcall SetSelectBackgroundColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetSelectBackgroundColor(_In_ D2D1_COLOR_F& crfSelectBackA);
				void __vectorcall SetCaretColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetCaretColor(_In_ D2D1_COLOR_F& crfCaretA);
				void __vectorcall CaretStrength(_In_ BYTE ucCaretStrengthA);
				void __vectorcall DoNotCopy(_In_ bool bDoNotCopyA);
		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COTextLine : public COSelect
		{
				friend LRESULT CALLBACK WndProc_TextLine(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);

			private:

			protected:
				float fTextPos;
				unsigned long ulSelectPos;
				D2D1_RECT_F rcfSelect;
				void __vectorcall OnRender(_In_ bool bCaret);
				void __vectorcall WM_Create(void);
				void __vectorcall WM_InitPaint(void);
				void __vectorcall WM_Size(_In_ LPARAM lParam);
				void __vectorcall WM_SetFocus(void);
				void __vectorcall WM_KeyDown(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_Command(_In_ WPARAM wParam);
				void __vectorcall WM_LButtonDown(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_ContexMenu(_In_ LPARAM lParam);
				void __vectorcall WM_MouseMove(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall CharacterMetric(void);
				void __vectorcall DeSelect(void);
				void __vectorcall DeleteCaretPos(void);
				void __vectorcall SelectText_Left(_In_ bool bScroll);
				void __vectorcall SelectText_Right(_In_ bool bScroll);
				void __vectorcall COTextLineV(_In_ const VMEMORY vmMemory, _In_z_ const char* pcClassName, _In_z_ const char* pcWindowName,
																			_In_ unsigned int uiIDElementA, _In_ STDeviceResources* pstDeviceResourcesA);

			public:
				void __vectorcall COTextLineV(_In_ const VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																			_In_ STDeviceResources* pstDeviceResourcesA);
				VMEMORY __vectorcall COFreiV(void);
				void __vectorcall Text(_In_z_ char* pcText);
				COStringA* __vectorcall Content(_Out_ COStringA* vasContentA);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COTextLine* __vectorcall COTextLineV( _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																															 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COTextLine* __vectorcall COTextLineV(_In_ const VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement, 
																															 _In_ STDeviceResources* pstDeviceResourcesA);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COEditLine : public COTextLine
		{
				friend LRESULT CALLBACK WndProc_EditLine(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
				friend void CALLBACK Timer_Caret_EditLine(_In_ void* pvParam, _In_ bool bTimerOrWaitFired);

			private:
				bool __vectorcall CharacterMask_Insert_Check(_In_ WPARAM wParam, _In_ VMBLOCK vbCharacter_Mask);
				void __vectorcall SelectTextDelete(void);

			protected:
				COStringA* vasCharacterMask;
				unsigned long ulCharacter_max;
				void __vectorcall WM_Create(void);
				void __vectorcall WM_InitPaint(void);
				void __vectorcall WM_Size(_In_ LPARAM lParam);
				void __vectorcall WM_SetFocus(void);
				void __vectorcall WM_KillFocus(void);
				void __vectorcall WM_KeyDown(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_Char(_In_ WPARAM wParam);
				bool __vectorcall WM_Command(_In_ WPARAM wParam);
				void __vectorcall WM_ContexMenu(_In_ LPARAM lParam);
				void __vectorcall WM_LButtonUp(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_LButtonDBClick(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_LButtonDown(_In_ WPARAM wParam, _In_ LPARAM lParam);
				bool __vectorcall CharacterMask_FixLeft(void);
				bool __vectorcall CharacterMask_FixRight(void);
				bool __vectorcall CharacterMask_Insert(_In_ WPARAM wParam);
				bool __vectorcall CharacterMask_Delete(void);
				void __vectorcall COEditLineV(_In_ const VMEMORY vmMemory, _In_z_ const char* pcClassName, _In_z_ const char* pcWindowName,
																			_In_ unsigned int uiIDElementA, _In_ STDeviceResources* pstDeviceResourcesA);

			public:
				void __vectorcall COEditLineV(_In_ const VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																			_In_ STDeviceResources* pstDeviceResourcesA);
				VMEMORY __vectorcall COFreiV(void);
				void(__vectorcall* pfnWM_Char_Return)(_In_ COEditLine*);
				void(__vectorcall* pfnWM_Char_Escape)(_In_ COEditLine*);
				void(__vectorcall* pfnWM_KillFocus)(_In_ COEditLine*);
				bool(__vectorcall* pfnWM_Command)(_In_ COEditLine*, _In_  WPARAM);
				void(__vectorcall* pfnWM_LButtonDown)(_In_ COEditLine*, _In_ WPARAM, _In_ LPARAM);
				void(__vectorcall* pfnWM_LButtonUp)(_In_ COEditLine*, _In_ WPARAM, _In_ LPARAM);
				void(__vectorcall* pfnWM_LButtonDBClick)(_In_ COEditLine*, _In_ WPARAM, _In_ LPARAM);
				void __vectorcall SetEnable(_In_ bool bEnable);
				void __vectorcall Text(_In_ char* pcText);
				void __vectorcall SetCharacter_Max(_In_ unsigned long ulCharacter);
				unsigned long __vectorcall GetCharacter_Max(void);
				void __vectorcall CharacterSpecification(_In_ unsigned char ucCharacterSpecificationA);
				void __vectorcall CharacterMask(_In_ const char* pcCharacterMask);
				COStringA* __vectorcall CharacterMask(_Out_ COStringA* pasCharacterMask);
				void __vectorcall SelectAll(void);
				void __vectorcall SelectDelete(void);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COEditLine* __vectorcall COEditLineV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																															 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COEditLine* __vectorcall COEditLineV(_In_ const VMEMORY vmMemory, _In_z_ const char* pcWindowName, 
																															 _In_ unsigned int uiIDElement, _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
		typedef struct STScrollInfo
		{
			float fMax;
			float fPage;
			float fPos;
			BYTE ucMask;
			D2D_SIZE_F szfCharacter;
		} STScrollInfo;
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COScrollBar : public COGraphic
		{

				friend LRESULT CALLBACK WndProc_ScrollBar(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);

			private:
				bool bHorizontal;
				STScrollInfo siScrollInfo;
				BYTE ucDirty;
				bool bMouseTracking;
				TRACKMOUSEEVENT stTrackMouseEvent;
				ID2D1RectangleGeometry* ifButton_Up;
				ID2D1RectangleGeometry* ifButton_Down;
				ID2D1SolidColorBrush* ifButtonColor_Up;
				ID2D1SolidColorBrush* ifButtonColor_Down;
				D2D1_COLOR_F crfButton;
				D2D1_COLOR_F crfButton_Click;
				D2D1_COLOR_F crfButton_Move;
				ID2D1PathGeometry* ifArrow_Up;
				ID2D1PathGeometry* ifArrow_Down;
				ID2D1SolidColorBrush* ifArrowColor_Up;
				ID2D1SolidColorBrush* ifArrowColor_Down;
				D2D1_COLOR_F crfArrow;
				D2D1_COLOR_F crfArrow_Click;
				D2D1_COLOR_F crfArrow_Move;
				ID2D1RoundedRectangleGeometry* ifThumb;
				ID2D1SolidColorBrush* ifThumbColor;
				D2D1_COLOR_F crfThumb;
				D2D1_COLOR_F crfThumb_Click;
				D2D1_COLOR_F crfThumb_Move;
				D2D1_RECT_F rcfThumb;
				float fScaleArrowThumb;
				float fThumb;
				float fStep;
				void __vectorcall Geometry(void);
				void __vectorcall CreateThumb(_In_ bool bRender);
				inline long __vectorcall FloatToLong(_In_ float fNumber);

			protected:
				void __vectorcall OnRender(void);
				void __vectorcall WM_Create(void);
				void __vectorcall WM_InitPaint(void);
				void __vectorcall WM_Size(_In_ LPARAM lParam);
				void __vectorcall WM_MouseMove(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_MouseOver(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_MouseLeave(void);
				void __vectorcall WM_LButtonDown(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_LButtonUp(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_VScroll(_In_ WPARAM wParam);
				void __vectorcall WM_HScroll(_In_ WPARAM wParam);
				void __vectorcall COScrollBarV(_In_ const VMEMORY vmMemory, _In_z_ const char* pcClassName, _In_z_ const char* pcWindowName,
																			 _In_ unsigned int uiIDElementA, _In_ STDeviceResources* pstDeviceResourcesA, bool bHorizontalA);

			public:
				void __vectorcall COScrollBarV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																			 _In_ STDeviceResources* pstDeviceResourcesA, bool bHorizontalA);
				VMEMORY __vectorcall COFreiV(void);
				void __vectorcall GetScrollInfo(_In_ STScrollInfo& siScrollInfoA);
				void __vectorcall SetScrollInfo(_In_ STScrollInfo& siScrollInfoA);
				void __vectorcall ScaleArrowThumb(_In_ float fScale);
				void __vectorcall SetButtonColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor(_In_ D2D1_COLOR_F& crfButtonA);
				void __vectorcall SetButtonColor_Move(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor_Move(_In_ D2D1_COLOR_F& crfButton_MoveA);
				void __vectorcall SetButtonColor_Click(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor_Click(_In_ D2D1_COLOR_F& crfButton_ClickA);
				void __vectorcall SetArrowColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetArrowColor(_In_ D2D1_COLOR_F& crfArrowA);
				void __vectorcall SetArrowColor_Move(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetArrowColor_Move(_In_ D2D1_COLOR_F& crfArrow_MoveA);
				void __vectorcall SetArrowColor_Click(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetArrowColor_Click(_In_ D2D1_COLOR_F& crfArrow_ClickA);
				void __vectorcall SetThumbColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetThumbColor(_In_ D2D1_COLOR_F& crfThumbA);
				void __vectorcall SetThumbColor_Move(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetThumbColor_Move(_In_ D2D1_COLOR_F& crfThumb_MoveA);
				void __vectorcall SetThumbColor_Click(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetThumbColor_Click(_In_ D2D1_COLOR_F& crfThumb_ClickA);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COScrollBar* __vectorcall COScrollBarV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																																 _In_ STDeviceResources* pstDeviceResources, bool bHorizontal);
		__declspec(dllimport) COScrollBar* __vectorcall COScrollBarV(_In_ const VMEMORY vmMemory,_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																																 _In_ STDeviceResources* pstDeviceResources, _In_ bool bHorizontal);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COTextBox : public COSelect
		{
				friend LRESULT CALLBACK WndProc_TextBox(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);

			private:

			protected:
				typedef struct STSelect
				{
					long lLine;
					float fPosition;
					unsigned long ulCharacterPos;
				} STSelect;
				STSelect stSelect_top;
				STSelect stSelect_bottom;
				COScrollBar* sbHorizontal;
				COScrollBar* sbVertical;
				BYTE ucScrollBarSize;
				COList* vliText;
				long lLine;
				void* pvLine;
				void __vectorcall OnRender(_In_ bool bCaret);
				void __vectorcall WM_Create(void);
				void __vectorcall WM_InitPaint(void);
				void __vectorcall WM_Size(_In_ LPARAM lParam);
				void __vectorcall WM_VScroll(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_HScroll(void);
				void __vectorcall WM_KeyDown(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_LButtonDown(_In_ LPARAM lParam);
				bool __vectorcall WM_Command(_In_ WPARAM wParam);
				void __vectorcall WM_ContexMenu(_In_ LPARAM lParam);
				void __vectorcall WM_MouseMove(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_MouseWheel(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall CreateText(void);
				void __vectorcall ChangeSizeVisibleScrollBars(void);
				void __vectorcall SetScrollBarPos(_In_ BYTE ucBar, _In_ long lPos_x, _In_ long lPos_y);
				void __vectorcall GetScrollBar(_In_ BYTE ucBar, _Out_ STScrollInfo& stScrollInfo);
				void __vectorcall SetScrollBar(_In_ BYTE ucBar, _In_ STScrollInfo& stScrollInfo);
				void __vectorcall SelectText_Left(D2D_POINT_2F& ptfCaret_old);
				void __vectorcall SelectText_Right(D2D_POINT_2F& ptfCaret_old);
				void __vectorcall SelectText_Up(D2D_POINT_2F& ptfCaret_old, ULONG& ulCharacterPos_old);
				void __vectorcall SelectText_Down(D2D_POINT_2F& ptfCaret_old, ULONG& ulCharacterPos_old);
				void __vectorcall LButtonDown(_In_ LPARAM lParam);
				void __vectorcall COTextBoxV(_In_ VMEMORY vmMemory, _In_z_ const char* pcClassName, _In_z_ const char* pcWindowName,
																		 _In_ unsigned int uiIDElementA, _In_ STDeviceResources* pstDeviceResourcesA);
																			// Note: three numbers uiIDElement, because COScrollBars !!!

			public:
				void __vectorcall COTextBoxV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																		 _In_ STDeviceResources* pstDeviceResourcesA);
				VMEMORY __vectorcall COFreiV(void);
				bool(__vectorcall* pfnWM_Command)(_In_ COTextBox*, _In_  WPARAM);
				void(__vectorcall* pfnWM_KillFocus)(_In_ COTextBox*);
				void(__vectorcall* pfnWM_Char_Escape)(_In_ COTextBox*);
				void(__vectorcall* pfnWM_LButtonUp)(_In_ COTextBox*, _In_ WPARAM, _In_ LPARAM);
				void __vectorcall Text(_In_ char* pcText);
				void __vectorcall Text_NewLine(_In_ char* pcText, _In_ bool bDraw);
				unsigned long __vectorcall LineNumbers(void);
				void __vectorcall SetScrollBarSize(_In_ BYTE ucWidth_Height);
				BYTE __vectorcall GetScrollBarSize(_In_ BYTE ucBar, _Out_ BYTE ucWidth_Height);
				void __vectorcall DeSelect(void);
				void __vectorcall DoNotCopy(_In_ bool bDoNotCopyA);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COTextBox* __vectorcall COTextBoxV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement, 
																														 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COTextBox* __vectorcall COTextBoxV(_In_ const VMEMORY vmMemory, _In_z_ const char* pcWindowName,
																														 _In_ unsigned int uiIDElement, _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COListBox : public COTextBox
		{
				friend LRESULT CALLBACK WndProc_ListBox(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);

			private:

			protected:
				unsigned char ucIndex;
				void __vectorcall WM_Size(_In_ LPARAM lParam);
				void __vectorcall WM_LButtonUp(_In_ LPARAM lParam);
				void __vectorcall WM_VScroll(_In_ WPARAM wParam);
				void __vectorcall WM_HScroll(_In_ WPARAM wParam);
				void __vectorcall WM_KeyDown(_In_ WPARAM wParam);
				void __vectorcall WM_Char(_In_ WPARAM wParam);
				void __vectorcall COListBoxV(_In_ VMEMORY vmSpeicher, _In_z_ const char* pcClassName, _In_z_ const char* pcWindowName,
																		 _In_ unsigned int uiIDElementA, _In_ STDeviceResources* pstDeviceResourcesA);
																			// Note: three numbers uiIDElement, because COScrollBars by COTextBox!!!

			public:
				void __vectorcall COListBoxV(_In_ VMEMORY vmSpeicher, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																		 _In_ STDeviceResources* pstDeviceResourcesA);
				void(__vectorcall* pfnWM_LButtonDown)(_In_ COListBox*, _In_ WPARAM, _In_ LPARAM);
				void(__vectorcall* pfnWM_Char_Return)(_In_ COListBox*);
				bool __vectorcall SetSelectIndex(_In_ unsigned char ucIndexA);
				unsigned char __vectorcall GetSelectIndex(void);
				COStringA& __vectorcall SelectEnum(_Out_ COStringA& asEnum);
				COStringA& __vectorcall SetAndSearchEnum(_In_ unsigned char ucIndexA, _Out_ COStringA& asEnum);
				bool __vectorcall SearchEnum(_In_ COStringA* vasEnum, _Out_ unsigned char& ucIndexA);
				bool __vectorcall SearchAndSetEnum(_In_ COStringA* vasEnum, _Out_ unsigned char& ucIndexA);
				unsigned long __vectorcall NumberEnum(void);
				void __vectorcall DeSelectEnum(void);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COListBox* __vectorcall COListBoxV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																														 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COListBox* __vectorcall COListBoxV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName,
																														 _In_ unsigned int uiIDElement, _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COEditBox : public COTextBox
		{
				friend LRESULT CALLBACK WndProc_EditBox(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
				friend void CALLBACK Timer_Caret_EditBox(_In_ void* pvParam, _In_ bool bTimerOrWaitFired);

			private:
				void __vectorcall WM_Size(_In_ LPARAM lParam);
				void __vectorcall WM_SetFocus(void);
				void __vectorcall WM_KillFocus(void);
				void __vectorcall WM_LButtonUp(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_LButtonDown(_In_ LPARAM lParam);
				void __vectorcall WM_KeyDown(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_Char(_In_ WPARAM wParam);
				void __vectorcall Select_Delete(void);
				unsigned long ulCharacter_max;

			protected:

			public:
				void __vectorcall COEditBoxV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																		 _In_ STDeviceResources* pstDeviceResourcesA);
																			// Note: three numbers uiIDElement, because COScrollBars by COTextBox!!!
				void(__vectorcall* pfnWM_Char_ShiftReturn)(_In_ COEditBox*);
				COStringA* __vectorcall Content(_Out_ COStringA* vasInhaltA);
				void __vectorcall SetCharacter_Max(_In_ unsigned long ulCharacter);
				unsigned long __vectorcall GetCharacter_Max(void);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COEditBox* __vectorcall COEditBoxV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																														 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COEditBox* __vectorcall COEditBoxV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																														 _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COPassword : public COEditLine
		{
				friend LRESULT CALLBACK WndProc_Password(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
				friend void CALLBACK Timer_Caret_Password(_In_ void* pvParam, _In_ bool bTimerOrWaitFired);

			private:
				COStringA* vasPassword;
				void __vectorcall WM_Size(_In_ LPARAM lParam);
				void __vectorcall WM_SetFocus(void);
				void __vectorcall WM_Char(_In_ WPARAM wParam);
				void __vectorcall WM_LButtonDown(_In_ LPARAM lParam);
				void __vectorcall OnRender(_In_ bool bCaret);

			protected:

			public:
				void __vectorcall COPasswordV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																			_In_ STDeviceResources* pstDeviceResourcesA);
				VMEMORY __vectorcall COFreiV(void);
				void __vectorcall Text(_In_z_ const char* pcText);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------
		__declspec(dllimport) COPassword* __vectorcall COPasswordV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement, 
																															 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COPassword* __vectorcall COPasswordV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement, 
																															 _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COButton : public COText
		{
				friend LRESULT CALLBACK WndProc_Button(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
				friend void CALLBACK Timer_Button(_In_ void* pvParam, _In_ bool bTimerOrWaitFired);
				friend DWORD WINAPI thRender_Button(void* pvParam);

			private:
				bool bThreadEnd;
				bool bBlink;
				bool bLinearGradient_LButton;
				HANDLE he2Render[2];
				D2D1_COLOR_F crfText_Focus;
				float fEdgeRadius_X;
				float fEdgeRadius_Y;
				ID2D1LinearGradientBrush* ifLinearGradientBrush;

			protected:
				bool bEnabled;
				bool bLinearGradient;
				HANDLE htTimer_Button;
				HANDLE hRenderThread;
				D2D1_POINT_2F ptfStartPoint;
				D2D1_POINT_2F ptfEndPoint;
				D2D1_COLOR_F crfButton_1_0;
				D2D1_COLOR_F crfButton_1_1;
				D2D1_COLOR_F crfButton_2_0;
				D2D1_COLOR_F crfButton_2_1;
				D2D1_COLOR_F crfButton_3;
				ID2D1SolidColorBrush* ifButtonColor;
				D2D1_COLOR_F crfGradientStop_0;
				D2D1_COLOR_F crfGradientStop_1;
				void __vectorcall OnRender(_In_ bool bBlinkA);
				void __vectorcall OnRender_Rectangle(_In_ bool bBlinkA);
				void __vectorcall WM_Create(void);
				void __vectorcall WM_InitPaint(void);
				void __vectorcall WM_Size(_In_ LPARAM lParam);
				void __vectorcall WM_SetFocus(void);
				void __vectorcall WM_KillFocus(void);
				void __vectorcall WM_Char(_In_ WPARAM wParam);
				void __vectorcall WM_LButtonDown(void);
				void __vectorcall WM_LButtonUp(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall COButtonV(_In_ VMEMORY vmMemory, _In_z_ const char* pcClassName, _In_z_ const char* pcWindowName,
																		_In_ unsigned int uiIDElementA, _In_ STDeviceResources* pstDeviceResources);

			public:
				void __vectorcall COButtonV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																		_In_ STDeviceResources* pstDeviceResourcesA);
				VMEMORY __vectorcall COFreiV(void);
				void(__vectorcall* pfnWM_LButtonDown)(COButton*);
				void(__vectorcall* pfnWM_LButtonUp)(COButton*);
				void __vectorcall SetTextColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetTextColor(_In_ D2D1_COLOR_F& crfTextA);
				void __vectorcall SetTextColor_Focus(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetTextColor_Focus(_In_ D2D1_COLOR_F& crfTextA);
				void __vectorcall SetButtonColor_1_0(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor_1_0(_In_ D2D1_COLOR_F& crfButtonColor);
				void __vectorcall SetButtonColor_1_1(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor_1_1(_In_ D2D1_COLOR_F& crfButtonColor);
				void __vectorcall SetButtonColor_2_0(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor_2_0(_In_ D2D1_COLOR_F& crfButtonColor);
				void __vectorcall SetButtonColor_2_1(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor_2_1(_In_ D2D1_COLOR_F& crfButtonColor);
				void __vectorcall SetButtonColor_3(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor_3(_In_ D2D1_COLOR_F& crfButtonColor);
				void __vectorcall SetLinearGradient(_In_ bool bLinearGradientA);
				void __vectorcall StartPoint(D2D1_POINT_2F ptfStartPointA);
				void __vectorcall EndPoint(D2D1_POINT_2F ptfEndPointA);
				void __vectorcall Label(const char* pcLabel);
				void __vectorcall Enable(_In_ bool bEnable);
				void __vectorcall EdgeRadius(_In_ float fRadius_X, _In_ float fRadius_Y);
				void __vectorcall BlinkPeriod(_In_ unsigned long ulPeriod_msec);
				void __vectorcall Blink_Stop(void);
				void __vectorcall Blink_Go(void);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COButton* __vectorcall COButtonV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																													 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COButton* __vectorcall COButtonV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																													 _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COLookupBox : public COListBox
		{
				friend LRESULT CALLBACK WndProc_LookupBox(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
				friend LRESULT CALLBACK WndProc_Entry(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);

			private:
				class COEntry : public COButton
				{
						friend LRESULT CALLBACK WndProc_Entry(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);

					private:
						float fButtonSize;
						float fButton_left;
						float fButton_top;
						BYTE ucDirty;
						bool bMouseTracking;
						TRACKMOUSEEVENT stTrackMouseEvent;
						ID2D1RectangleGeometry* ifButton;
						ID2D1PathGeometry* ifArrow;
						ID2D1SolidColorBrush* ifArrowColor;
						COLookupBox* pLookupBox;

						void __vectorcall WM_Create(void);
						void __vectorcall WM_InitPaint(void);
						void __vectorcall WM_LButtonUp(_In_ WPARAM wParam, _In_ LPARAM lParam);
						void __vectorcall WM_LButtonDown(_In_ LPARAM lParam);
						void __vectorcall WM_MouseMove(_In_ LPARAM lParam);
						void __vectorcall WM_MouseLeave(void);
						void __vectorcall WM_MouseOver(_In_ LPARAM lParam);
						void __vectorcall OnRender(void);

					protected:

					public:
						void __vectorcall COEntryV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																			 _In_ COLookupBox* pLookupBoxA, _In_ STDeviceResources* pstDeviceResourcesA);
						VMEMORY __vectorcall COFreiV(void);
						void __vectorcall ButtonSize(void);
						void __vectorcall Geometry(void);
						void __vectorcall OnPaint(void);
						void __vectorcall Text(_In_z_ char* pcText);
						void __vectorcall Lock(void);
						void __vectorcall Release(void);
						D2D1_COLOR_F crfButton;
						D2D1_COLOR_F crfButton_Move;
						D2D1_COLOR_F crfButton_Click;
						D2D1_COLOR_F crfArrow;
						D2D1_COLOR_F crfArrow_Move;
						D2D1_COLOR_F crfArrow_Click;
				}; COEntry* eEntry;
				unsigned char ucHeight_Entry;
				void __vectorcall WM_Create(void);
				void __vectorcall WM_InitPaint(void);
				void __vectorcall WM_LButtonUp_LookupBox(void);
				void __vectorcall WM_Size(_In_ LPARAM lParam);

			protected:

			public:
				void __vectorcall COLookupBoxV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																			 _In_ STDeviceResources* pstDeviceResourcesA);
																				// Note: four numbers uiIDElement, because COScrollBars by COTextBox and COEntry !!!
				VMEMORY __vectorcall COFreiV(void);
				long& __vectorcall GetHeight(_Out_ long& lHeightA);
				RECT& __vectorcall GetWindow(_Out_ RECT& rcWindow);
				void __vectorcall NewWindowPosition(_In_ long lPos_x, _In_ long lPos_y);
				void __vectorcall NewWindowPosition(_In_ POINT& ptPositionA);
				void __vectorcall ChangeWindowPosition(_In_ long lPos_x, _In_ long lPos_y);
				void __vectorcall SetFont(_In_ STFont& stFontA);
				void __vectorcall SetHeight_Entry(_In_ unsigned char ucHohe);
				void __vectorcall SetTextColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetBackgroundColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor(_In_ D2D1_COLOR_F& crfButtonA);
				void __vectorcall SetButtonColor_Move(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor_Move(_In_ D2D1_COLOR_F& crfButton_MoveA);
				void __vectorcall SetButtonColor_Click(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor_Click(_In_ D2D1_COLOR_F& crfButton_ClickA);
				void __vectorcall SetArrowColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetArrowColor(_In_ D2D1_COLOR_F& crfArrowA);
				void __vectorcall SetArrowColor_Move(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetArrowColor_Move(_In_ D2D1_COLOR_F& crfArrow_MoveA);
				void __vectorcall SetArrowColor_Click(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetArrowColor_Click(_In_ D2D1_COLOR_F& crfArrow_ClickA);
				void __vectorcall SetVisible(_In_ bool bVisible);
				void __vectorcall SetEnable(_In_ bool bEnable);
				bool __vectorcall IsVisible(void);
				void __vectorcall Text(_In_z_ char* pcText);
				bool __vectorcall SetSelectIndex(_In_ unsigned char ucIndex);
				bool __vectorcall SearchAndSetEntry(_In_ COStringA* vasEnum, _In_ unsigned char& ucIndexA);
				unsigned char __vectorcall GetSelectIndex(void);
				COStringA& __vectorcall GetSelectEnum(_Out_ COStringA& asEnum);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COLookupBox* __vectorcall COLookupBoxV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																																 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COLookupBox* __vectorcall COLookupBoxV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName,
																																 _In_ unsigned int uiIDElement, _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COSwitch : public COButton
		{
				friend LRESULT CALLBACK WndProc_Switch(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
				friend LRESULT CALLBACK WndProc_Two_waySwitch(HWND hWnd, unsigned int uiMessage, WPARAM wParam, LPARAM lParam);

			private:
				bool bOn;
				void __vectorcall WM_InitPaint(void);
				void __vectorcall WM_LButtonUp(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall Background(void);

			protected:
				COStringA asLabel_On;
				COStringA asLabel_Off;
				void __vectorcall OnRender(_In_ bool bBlinkA);
				void __vectorcall Switch(_In_ bool bOn);
				void __vectorcall COSwitchV(_In_ VMEMORY vmMemory, _In_z_ const char* pcClassName, _In_z_ const char* pcWindowName,
																		_In_ unsigned int uiIDElementA, _In_ STDeviceResources* pstDeviceResourcesA);

			public:
				void __vectorcall COSwitchV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																		_In_ STDeviceResources* pstDeviceResourcesA);
				void(__vectorcall* pfnWM_LButtonDown)(COSwitch*);
				void(__vectorcall* pfnWM_LButtonUp)(COSwitch*);
				bool __vectorcall IsOn(void);
				void __vectorcall SetSwitch(_In_ bool bOn);
				void __vectorcall Label(_In_z_ const char* pcLabel);
				void __vectorcall Label_On(_In_z_ const char* pcLabel);
				void __vectorcall Label_Off(_In_z_ const char* pcLabel);
				bool bSwitchGroup;

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COSwitch* __vectorcall COSwitchV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																													 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COSwitch* __vectorcall COSwitchV(_In_ const VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																													 _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COSwitchGroup : public COGraphic
		{
				friend LRESULT CALLBACK WndProc_SwitchGroup(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
				friend LRESULT CALLBACK WndProc_Two_waySwitch(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);

			private:
				class COTwo_waySwitch : public COSwitch
				{
						friend LRESULT CALLBACK WndProc_Two_waySwitch(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);

					private:
						COSwitchGroup* pSwitchGroup;
						void __vectorcall WM_LButtonUp(_In_ WPARAM wParam, _In_ LPARAM lParam);

					protected:

					public:
						void __vectorcall COTwo_waySwitchV(_In_ VMEMORY vmMemory, _In_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																							 _In_ COSwitchGroup* pSwitchGroupA, _In_ STDeviceResources* pstDeviceResources);
						void __vectorcall OnPaint(void);
						bool bGroup;

				}; COTwo_waySwitch** vpTwo_waySwitch;
				IDWriteTextFormat* ifText;
				D2D1_COLOR_F crfText;
				ID2D1SolidColorBrush* ifTextColor;
				bool bLinearGradient;
				D2D1_COLOR_F crfGradient_1_0;
				D2D1_COLOR_F crfGradient_2_1;
				ID2D1SolidColorBrush* ifBackground;
				ID2D1LinearGradientBrush* ifLinearGradientBrush;
				D2D1_POINT_2F ptfStartPoint;
				D2D1_POINT_2F ptfEndPoint;
				D2D1_GRADIENT_STOP gs2GradientStops[2];
				float fEdgeRadius_X;
				float fEdgeRadius_Y;
				unsigned char ucModus;
				unsigned char ucCount;
				unsigned char ucIndex;
				short sMausPos_x;
				unsigned char ucSwitch;
				void __vectorcall OnRender(void);
				void __vectorcall WM_InitPaint(void);
				void __vectorcall WM_Size(_In_ LPARAM lParam);
				void __vectorcall WM_LButtonDown(_In_ LPARAM lParam);
				void __vectorcall WM_MouseMove(_In_ WPARAM wParam, _In_ LPARAM lParam);

			protected:

			public:
				void __vectorcall COSwitchGroupV(_In_ VMEMORY vmMemory, _In_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																				 _In_ unsigned char ucNumberOfSwitches, _In_ unsigned char ucWechselmodus, _In_ STDeviceResources* pstDeviceResourcesA);
																				// Note: one uiIDElement for each switch plus one for group !!!
				void __vectorcall COTableHeadV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																			 _In_ unsigned char ucNumberOfSwitches, _In_ STDeviceResources* pstDeviceResourcesA);
				VMEMORY __vectorcall COFreiV(void);
				void __vectorcall CreateSwitchInGroup(_In_ unsigned char ucSchalterA, _In_ long lHoheA, _In_ long lBreiteA, _In_ long lPos_x, _In_ long lPos_y);
				void __vectorcall SetAllSwitch_On(_In_ bool bOn);
				unsigned char __vectorcall SelectSwitch(void);
				void __vectorcall Enable(_In_ bool bEnable);
				void __vectorcall Edge(_In_ float fRadius_X, _In_ float fRadius_Y);
				void(__vectorcall* pfnChangeColumnWidth)(_In_ HWND hWndTabelle, _In_ unsigned char ucSpalte, _In_ long lBreite);
				void __vectorcall Switch_Label(_In_ unsigned char ucSwitchA, _In_z_ const char* pcLabel);
				void __vectorcall Switch_Label_On(_In_ unsigned char ucSwitchA, _In_z_ const char* pcLabel);
				void __vectorcall Switch_Label_Off(_In_ unsigned char ucSwitchA, _In_z_ const char* pcLabel);
				void __vectorcall Switch_SetSwitch(_In_ unsigned char ucSwitchA, _In_ bool bOn);
				bool __vectorcall Switch_IsEnabled(_In_ unsigned char ucSwitchA);
				void __vectorcall Switch_Enable(_In_ unsigned char ucSwitchA, _In_ bool bEnable);
				void __vectorcall Switch_SetGroup(_In_ unsigned char ucSwitchA, _In_ bool bGroup);
				void __vectorcall Switch_SetWidth(_In_ unsigned char ucSwitchA, _In_ long lWidthA);
				void __vectorcall Switch_SetVisible(_In_ unsigned char ucSwitchA, _In_ bool bVisible);
				bool __vectorcall Switch_IsOn(_In_ unsigned char ucSwitchA);
				void __vectorcall Switch_Font(_In_ unsigned char ucSwitchA, _In_ STFont& stFont);
				void __vectorcall Switch_SetBackgroundColor(_In_ unsigned char ucSwitchA, _In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall Switch_SetBackgroundColor(_In_ unsigned char ucSwitchA, _In_ D2D1_COLOR_F& crfSwitchColor);
				void __vectorcall Switch_SetButtonColor_1_0(_In_ unsigned char ucSwitchA, _In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall Switch_SetButtonColor_1_0(_In_ unsigned char ucSwitchA, _In_ D2D1_COLOR_F& crfSwitchColor);
				void __vectorcall Switch_SetButtonColor_1_1(_In_ unsigned char ucSwitchA, _In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall Switch_SetButtonColor_1_1(_In_ unsigned char ucSwitchA, _In_ D2D1_COLOR_F& crfSwitchColor);
				void __vectorcall Switch_SetButtonColor_2_0(_In_ unsigned char ucSwitchA, _In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall Switch_SetButtonColor_2_0(_In_ unsigned char ucSwitchA, _In_ D2D1_COLOR_F& crfSwitchColor);
				void __vectorcall Switch_SetButtonColor_2_1(_In_ unsigned char ucSwitchA, _In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall Switch_SetButtonColor_2_1(_In_ unsigned char ucSwitchA, _In_ D2D1_COLOR_F& crfSwitchColor);
				void __vectorcall Switch_SetButtonColor_3(_In_ unsigned char ucSwitchA, _In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall Switch_SetButtonColor_3(_In_ unsigned char ucSwitchA, _In_ D2D1_COLOR_F& crfSwitchColor);
				void __vectorcall Switch_SetTextColor(_In_ unsigned char ucSwitchA, _In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall Switch_SetTextColor(_In_ unsigned char ucSwitchA, _In_ D2D1_COLOR_F& crfTextA);
				void __vectorcall Switch_SetGradient(_In_ unsigned char ucSwitchA, _In_ bool bLinearGradient);
				long& __vectorcall Switch_Pos_X(_In_ unsigned char ucSwitchA, _Out_ long& lPos_x);
				long& __vectorcall Switch_Pos_Y(_In_ unsigned char ucSwitchA, _Out_ long& lPos_y);
				void __vectorcall Switch_NewPosition(_In_ unsigned char ucSwitchA, _In_ long lPos_x, _In_ long lPos_y);
				void __vectorcall Switch_ChangePosition(_In_ unsigned char ucSwitchA, _In_ long lPos_x, _In_ long lPos_y);
				void __vectorcall Switch_pfnWM_LButtonUp(_In_ unsigned char ucSwitchA, void(__vectorcall* pfnSwitch_WM_LButtonUp)(COSwitch*));
				void __vectorcall Switch_pfnWM_LButtonDown(_In_ unsigned char ucSwitchA, void(__vectorcall* pfnSwitch_WM_LButtonDown)(COSwitch*));
				void(__vectorcall* pfnOnRender)(_In_ COSwitchGroup* pSwitchGroup);
				void __vectorcall OnPaint(void);
				void __vectorcall SetFont(STFont& stFont);
				void __vectorcall SetTextColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetTextColor(_In_ D2D1_COLOR_F& crfTextA);
				void __vectorcall DrawText(_In_z_ const wchar_t* wcInhalt, _In_ size_t szBytes_Text, _In_ const D2D1_RECT_F& rcfText);
				void __vectorcall SetLinearGradient(_In_ bool bLinearGradientA);
				bool __vectorcall GetLinearGradient(void);
				void __vectorcall LinearGradientStartPoint(_Out_ D2D1_POINT_2F& ptfStartPointA);
				void __vectorcall LinearGradientEndPoint(_Out_ D2D1_POINT_2F& ptfEndPointA);
				void __vectorcall GetGradientStops(_Out_ D2D1_GRADIENT_STOP GradientStopsA[2]);
				void __vectorcall SetGradientStops(_In_ D2D1_GRADIENT_STOP gs2GradientStopsA[2]);
				void __vectorcall SetGradientColor_1_0(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetGradientColor_1_0(_In_ D2D1_COLOR_F& crfGradient);
				void __vectorcall SetGradientColor_2_1(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetGradientColor_2_1(_In_ D2D1_COLOR_F& crfGradient);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COSwitchGroup* __vectorcall COSwitchGroupV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																																		 _In_ unsigned char ucNumberOfSwitches, _In_ unsigned char ucWechselmodus, 
																																		 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COSwitchGroup* __vectorcall COSwitchGroupV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName,
																																		 _In_ unsigned int uiIDElement, _In_ unsigned char ucNumberOfSwitches,
																																		 _In_ unsigned char ucWechselmodus, _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COProgressBar : public COGraphic
		{
				friend LRESULT CALLBACK WndProc_ProgressBar(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);

			private:
				unsigned long ulPosition_max;
				unsigned long ulPosition_min;
				unsigned long ulPosition;
				double dStep;
				D2D1_COLOR_F crfFillColor;
				ID2D1SolidColorBrush* ifFillColor;
				ID2D1RectangleGeometry* ifProgressBar;
				void __vectorcall WM_InitPaint(void);
				void __vectorcall WM_Size(_In_ LPARAM lParam);
				void __vectorcall WM_LButtonDown(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_MouseMove(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall OnRender(void);

			protected:

			public:
				void __vectorcall COProgressBarV(_In_ VMEMORY vmSpeicher, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																				 _In_ STDeviceResources* pstDeviceResourcesA);
				VMEMORY __vectorcall COFreiV(void);
				void __vectorcall SetPosition_Max(_In_ unsigned long ulPosition);
				void __vectorcall SetPosition_Min(_In_ unsigned long ulPosition);
				void __vectorcall SetPosition(_In_ unsigned long ulPositionA);
				void __vectorcall FillColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall FillColor(_In_ D2D1_COLOR_F& crfTextA);
				void(__vectorcall* pfnWM_LButtonDown)(_In_ COProgressBar*, _In_ WPARAM, _In_ LPARAM);
				void(__vectorcall* pfnWM_MouseMove)(_In_ COProgressBar*, _In_ WPARAM, _In_ LPARAM);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COProgressBar* __vectorcall COProgressBarV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																																		 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COProgressBar* __vectorcall COProgressBarV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName,
																																		 _In_ unsigned int uiIDElement, _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) CODate : public COGraphic
		{
				friend LRESULT CALLBACK WndProc_Date(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
				friend LRESULT CALLBACK WndProc_EditDate(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
				friend void CALLBACK Timer_Caret_EditDate(_In_ void* pvParam, _In_ bool bTimerOrWaitFired);

			private:
				class COEditDate : public COEditLine
				{
						friend LRESULT CALLBACK WndProc_EditDate(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
						friend void CALLBACK Timer_Caret_EditDate(_In_ void* pvParam, _In_ bool bTimerOrWaitFired);

					private:
						float fButtonSize;
						float fButton_left;
						float fButton_top;
						BYTE ucDirty;
						bool bMouseTracking;
						TRACKMOUSEEVENT stTrackMouseEvent;
						ID2D1RectangleGeometry* ifButton;
						ID2D1SolidColorBrush* ifButtonColor;
						ID2D1PathGeometry* ifArrow;
						ID2D1SolidColorBrush* ifArrowColor;
						CODate* pCalendar;
						void __vectorcall OnRender(_In_ bool bCaret);
						void __vectorcall WM_Create(void);
						void __vectorcall WM_InitPaint(void);
						void __vectorcall WM_Size(_In_ LPARAM lParam);
						void __vectorcall WM_SetFocus(void);
						void __vectorcall WM_KillFocus(void);
						bool __vectorcall WM_Command_EditDate(_In_ WPARAM wParam);
						void __vectorcall WM_KeyDown(_In_ WPARAM wParam, _In_ LPARAM lParam);
						void __vectorcall WM_Char(_In_ WPARAM wParam);
						void __vectorcall WM_LButtonUp(_In_ WPARAM wParam, _In_ LPARAM lParam);
						void __vectorcall WM_LButtonDown(_In_ WPARAM wParam, _In_ LPARAM lParam);
						void __vectorcall WM_LButtonDBClick(_In_ LPARAM lParam);
						void __vectorcall WM_MouseMove(_In_ LPARAM wParam, _In_ WPARAM lParam);
						void __vectorcall WM_MouseLeave(void);
						void __vectorcall WM_MouseOver(_In_ LPARAM lParam);
						void __vectorcall ButtonSize(void);
						void __vectorcall DeleteCaretPos(void);
						void __vectorcall DeSelect(void);
						bool __vectorcall DateTextToSYSTEMTIME(_In_ SYSTEMTIME& stSystemTime, _In_ unsigned char& ucPosition_DateTime);
						bool __vectorcall TimeTextToSYSTEMTIME(_In_ SYSTEMTIME& stSystemTime, _In_ unsigned char& ucPosition_DateTime);
						bool __vectorcall TextToSYSTEMTIME(void);

					protected:

					public:
						void __vectorcall COEditDateV(_In_ VMEMORY vmSpeicher, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																					_In_ CODate* pDateA, _In_ STDeviceResources* pstDeviceResourcesA);
						// Note: five numbers uiIDElement, because COEditDate and COListBox !!!
						VMEMORY __vectorcall COFreiV(void);
						void __vectorcall OnPaint(void);
						void __vectorcall DateTimeText(void);
						COStringA asFormat_Date;
						COStringA asFormat_Time;
						bool bNewMask;
						D2D1_COLOR_F crfButton;
						D2D1_COLOR_F crfButton_Move;
						D2D1_COLOR_F crfButton_Click;
						D2D1_COLOR_F crfArrow;
						D2D1_COLOR_F crfArrow_Move;
						D2D1_COLOR_F crfArrow_Click;

			}; COEditDate* edEditDate;
				COListBox* lbMonth;
				SYSTEMTIME stDate;
				IDWriteTextFormat* ifText;
				D2D1_COLOR_F crfText;
				ID2D1SolidColorBrush* ifTextColor;
				D2D1_COLOR_F crfHead_Background;
				ID2D1SolidColorBrush* ifHead_Background;
				ID2D1RectangleGeometry* ifHead;
				BYTE ucDirty;
				bool bMouseTracking;
				TRACKMOUSEEVENT stTrackMouseEvent;
				D2D1_COLOR_F crfArrow;
				D2D1_COLOR_F crfArrow_Move;
				D2D1_COLOR_F crfArrow_Click;
				ID2D1PathGeometry* ifArrow_left;
				ID2D1PathGeometry* ifArrow_right;
				ID2D1SolidColorBrush* ifArrowColor_left;
				ID2D1SolidColorBrush* ifArrowColor_right;
				bool bOrder_DateTime;
				long lWidth_Calendar;
				long lHeight_EditDate;
				long lYear_Pos_x;
				float fColumnWidth;
				float fRowHeight;
				unsigned char ucFirstDayOfWeek;
				unsigned char ucLastDay;
				void __vectorcall OnRender(void);
				void __vectorcall WM_Create(void);
				void __vectorcall WM_InitPaint(void);
				void __vectorcall WM_Size(_In_ LPARAM lParam);
				void __vectorcall WM_MouseMove(_In_ WPARAM wParam, _In_ LPARAM lParam);
				void __vectorcall WM_MouseOver(_In_ LPARAM lParam);
				void __vectorcall WM_MouseLeave(void);
				void __vectorcall WM_KillFocus(void);
				bool __vectorcall WM_Command(_In_ WPARAM wParam);
				bool __vectorcall WM_LButtonUp(_In_ LPARAM lParam);
				void __vectorcall SetDayOfWeek(void);
				bool __vectorcall GetTextPoint(_In_ char* pcText, _In_ unsigned long ulTextLength, _Out_ D2D_SIZE_F& szfTextPoint);

			protected:

			public:
				void __vectorcall CODateV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																	 _In_ STDeviceResources* pstDeviceResourcesA);
				VMEMORY __vectorcall COFreiV(void);
				long& __vectorcall GetHeight(_In_ long& lHeightA);
				long& __vectorcall GetHeight_EditDate(_In_ long& lHeightA);
				long& __vectorcall GetWidth_EditDate(_In_ long& lWidthA);
				RECT& __vectorcall GetWindow(_In_ RECT& rcWindow);
				void __vectorcall NewWindowPosition(_In_ long lPos_x, _In_ long lPos_y);
				void __vectorcall NewWindowPosition(_In_ POINT& ptPositionA);
				void __vectorcall NewWindow(_In_ long lHoheA, _In_ long lBreiteA, _In_ long lPos_x, _In_ long lPos_y);
				void __vectorcall NewWindowSize(_In_ long lHoheA, _In_ long lBreiteA);
				void __vectorcall NewWindowHeight(_In_ long lHoheA);
				void __vectorcall NewWindowWidth(_In_ long lBreiteA);
				void __vectorcall ChangeWindowSize(_In_ long lHoheA, _In_ long lBreiteA);
				void __vectorcall ChangeWindowPosition(_In_ long lPos_x, _In_ long lPos_y);
				void __vectorcall SetFont(_In_ STFont& stFont);
				void __vectorcall SetTextColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetBackgroundColor(_In_ unsigned char ucRot, _In_ unsigned char ucGrun, _In_ unsigned char ucBlau, _In_ float fAlpha);
				void __vectorcall SetHead_BackgroundColor(_In_ unsigned char ucRot, _In_ unsigned char ucGrun, _In_ unsigned char ucBlau, _In_ float fAlpha);
				void __vectorcall SetButtonColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor(_In_ D2D1_COLOR_F& crfButtonA);
				void __vectorcall SetButtonColor_Move(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor_Move(_In_ D2D1_COLOR_F& crfButton_MoveA);
				void __vectorcall SetButtonColor_Click(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetButtonColor_Click(_In_ D2D1_COLOR_F& crfButton_ClickA);
				void __vectorcall SetArrowColor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetArrowColor(_In_ D2D1_COLOR_F& crfArrowA);
				void __vectorcall SetArrowColor_Move(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetArrowColor_Move(_In_ D2D1_COLOR_F& crfArrow_MoveA);
				void __vectorcall SetArrowColor_Click(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall SetArrowColor_Click(_In_ D2D1_COLOR_F& crfArrow_ClickA);
				void __vectorcall SetAvailable(_In_ bool bAvailable);
				void __vectorcall SetVisible(_In_ bool bVisible);
				bool __vectorcall Visible(void);
				void(__vectorcall* pfnWM_LButtonUp)(_In_ CODate*);
				void(__vectorcall* pfnWM_Char_Return)(_In_ CODate*);
				void(__vectorcall* pfnWM_Char_Escape)(_In_ CODate*);
				bool(__vectorcall* pfnWM_Command)(_In_ CODate*, WPARAM);
				void __vectorcall SetExtendedWidth_Calendar(_In_ long lWidthA);
				void __vectorcall SetHeight_EditDate(_In_ long lHeightA);
				void __vectorcall CharacterSpecification_EditDate_ZVVISIBLE(_In_ bool bVisible);
				void __vectorcall TextAlignment_EditDate(_In_ unsigned char ucTextAlignment);
				void __vectorcall SetDateTimeFormat(_In_ const char* pcFormat_Date, _In_ const char* pcFormat_Time, _In_ bool bPosition_DateTimeA);
				COStringA* __vectorcall GetDateformat(_In_ COStringA* pasFormat_Date);
				COStringA* __vectorcall GetTimeformat(_In_ COStringA* pasFormat_Time);
				void __vectorcall SetDate(_In_ COTime* pzDate);
				bool __vectorcall SetDate(_In_ STTime& stTime);
				void __vectorcall Today(void);
				void __vectorcall Tomorrow(void);
				void __vectorcall Read(_In_z_ char* pcInhalt);
				void __vectorcall Write(_In_z_ const char* pcInhalt);
				COStringA* __vectorcall GetDate(_In_ COStringA* pasDate);
				COTime* __vectorcall GetTime(_In_ COTime* ptDate);
				SYSTEMTIME __vectorcall GetSystemTime(void);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) CODate* __vectorcall CODateV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																											 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) CODate* __vectorcall CODateV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																											 _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COLight : public COGraphic
		{
				friend LRESULT CALLBACK WndProc_Light(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
				friend void CALLBACK Timer_Light(_In_ void* pvParam, _In_ bool bTimerOrWaitFired);
				friend DWORD WINAPI thRender_Light(void* pvParam);

			private:
				HANDLE htTimer_Light;
				HANDLE he2Render[2];
				HANDLE hRenderThread;
				bool bThreadEnd;
				bool bLight_On;
				float fEllipseRadius_X;
				float fEllipseRadius_Y;
				bool bRadialGradient;
				D2D1_POINT_2F ptfRadialGradientCenter;
				D2D1_POINT_2F ptfRadialGradientOriginOffset;
				float fRadialGradientRadius_X;
				float fRadialGradientRadius_Y;
				D2D1_COLOR_F crfLight_1_0;
				D2D1_COLOR_F crfLight_2_1;
				ID2D1SolidColorBrush* ifLight_1_0;
				ID2D1SolidColorBrush* ifLight_2_1;
				D2D1_ELLIPSE ellipse;
				ID2D1EllipseGeometry* ifEllipseLight;
				D2D1_COLOR_F crfStroke;
				ID2D1SolidColorBrush* ifStroke;
				float fStroke_Width;
				bool bBackgroundGradient;
				bool bBackgroundGradientRadial;
				D2D1_COLOR_F crfBackgroundGradient_0;
				D2D1_COLOR_F crfBackgroundGradient_1;
				D2D1_POINT_2F ptfBackgroundGradient_StartPoint;
				D2D1_POINT_2F ptfBackgroundGradient_EndPoint;
				D2D1_POINT_2F ptfBackgroundGradient_Center;
				D2D1_POINT_2F ptfBackgroundGradient_OriginOffset;
				float fBackgroundGradient_Radius_X;
				float fBackgroundGradient_Radius_Y;
				void __vectorcall OnRender(_In_ bool bLight_On);
				void __vectorcall WM_InitPaint(void);
				void __vectorcall WM_Size(_In_ LPARAM lParam);

			protected:

			public:
				void __vectorcall COLightV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																	 _In_ STDeviceResources* pstDeviceResourcesA);
				VMEMORY __vectorcall COFreiV(void);
				void __vectorcall Lightcolor_1_0(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall Lightcolor_1_0(_In_ D2D1_COLOR_F& crfLightColor);
				void __vectorcall Lightcolor_2_1(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall Lightcolor_2_1(_In_ D2D1_COLOR_F& crfLightColor);
				void __vectorcall Strokecolor(_In_ unsigned char ucRed, _In_ unsigned char ucGreen, _In_ unsigned char ucBlue, _In_ float fAlpha);
				void __vectorcall Strokecolor(_In_ D2D1_COLOR_F& crfStrokeColor);
				void __vectorcall StokeWidth(_In_ float fStroke);
				void __vectorcall EllipseRadius(_In_ float fRadius_X, _In_ float fRadius_Y);
				void __vectorcall RadialGradientCenter(_In_ float fCenter_X, _In_ float fCenter_Y);
				void __vectorcall RadialGradientCenter(_In_ D2D1_POINT_2F ptfCenter);
				void __vectorcall RadialGradientOriginOffset(_In_ float fOffset_X, _In_ float fOffset_Y);
				void __vectorcall RadialGradientOriginOffset(_In_ D2D1_POINT_2F ptfOffset);
				void __vectorcall RadialGradientRadius(_In_ float fRadiusA_X, _In_ float fRadiusA_Y);
				void __vectorcall SetRadialGradient(_In_ bool bRadialGradientA);
				void __vectorcall BlinkPeriod(_In_ unsigned long ulPeriod_msec);
				void __vectorcall Blink_Stop(void);
				void __vectorcall Blink_Go(void);
				void __vectorcall Light_On(_In_ bool bLight_OnA);
				void __vectorcall OnPaint(void);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COLight* __vectorcall COLightV(_In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																												 _In_ STDeviceResources* pstDeviceResources);
		__declspec(dllimport) COLight* __vectorcall COLightV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElement,
																												 _In_ STDeviceResources* pstDeviceResources);
		//---------------------------------------------------------------------------------------------------------------------------------------
	}
}
#endif
/******************************************************************************
MIT License

Copyright(c) 2026 René Pagel

Filename: TableDX.h
For more information see https://github.com/RePag-net/TableDX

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
#pragma once

namespace RePag
{
	namespace DirectX
	{
		//---------------------------------------------------------------------------------------------------------------------------------------
		constexpr USHORT TXF_UNCHANGEABLE = 32;
		constexpr USHORT TXF_KOMMA_1 = 64;
		constexpr USHORT TXF_KOMMA_2 = 192;
		constexpr USHORT TXF_KOMMA_3 = 128;
		constexpr USHORT TXF_KOMMA_4 = 384;
		constexpr USHORT TXF_KOMMA_5 = 256;
		constexpr USHORT TXF_KOMMA_6 = 768;
		constexpr USHORT TXF_KOMMA_7 = 512;
		constexpr USHORT TXF_KOMMA_8 = 1536;
		constexpr USHORT TXF_KOMMA_9 = 1024;
		constexpr USHORT TXF_KOMMA_10 = 3072;
		constexpr USHORT TXF_KOMMA_11 = 2048;
		constexpr USHORT TXF_KOMMA_12 = 6144;
		constexpr USHORT TXF_KOMMA_13 = 4096;
		constexpr USHORT TXF_KOMMA_14 = 12288;
		constexpr USHORT TXF_KOMMA_15 = 16384;
		constexpr USHORT TXF_KOMMA_16 = 24576;
		//constexpr USHORT TXF_BASIS_2 = 32768;

		constexpr USHORT TXF_DATETIME = 64;
		constexpr USHORT TXF_DATE = 128;
		constexpr USHORT TXF_TIME = 256;
		constexpr USHORT TXF_DATUMINTERN = 512;
		constexpr USHORT TXF_DATUMEXTERN = 1024;
		constexpr USHORT TXF_DATUMZEITINTERN = 2048;
		constexpr USHORT TXF_DATUMZEITEXTERN = 4096;
		constexpr USHORT TXF_ZEITDATUMINTERN = 16384;
		constexpr USHORT TXF_ZEITDATUMEXTERN = 32768;
		//---------------------------------------------------------------------------------------------------------------------------------------
		typedef struct STField
		{
			VMBLOCK vbValue;
			unsigned long ulBytes;
		} STField;
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COField
		{
			private:
#ifndef _64bit
				char c8Field[8];
#else
				char c12Field[12];
#endif
				unsigned char ucFieldTyp;

			protected:

			public:
				void __vectorcall COFieldV(_In_ const unsigned char ucFieldTypA);
				VMEMORY __vectorcall COFreiV(void);
				void __vectorcall operator =(_In_ const STField& stField);
				void __vectorcall operator =(_In_ COStringA& asValue); // lass es stehen an anderer Stelle bessere Lesbarkeit 
				void __vectorcall operator =(_In_z_ const char* pcString);
				unsigned long __vectorcall Length(void);
				VMBLOCK __vectorcall Value(void);
				COComma4* __vectorcall COMMA4(_In_ COComma4* pcm4Number);
				COComma4_80* __vectorcall COMMA4_80(_In_ COComma4_80* pcm4_80Number);
				COTime* __vectorcall Time(_In_ COTime* ptTime);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COField* __vectorcall COFieldV(_In_ const unsigned char ucFieldTyp);
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COTabBasis : public COGraphic
		{
			friend LRESULT CALLBACK WndProc_Table(_In_ HWND hWnd, _In_ unsigned int uiMessage, _In_ WPARAM wParam, _In_ LPARAM lParam);
			friend void __vectorcall frInputLine_WM_Char_Escape(_In_ COEditLine* pezInput);

			private:
			struct STFileField
			{
				unsigned long ulBytes;
				VMBLOCK vbData;
			};
			HMENU hMenu;
			float fTextLine_maxwidth;
			unsigned long ulRow_Worksheet;
			unsigned long ulTabRow_max;
			unsigned long ulDRNumbers;
			unsigned char ucAdditionalColumns;
			unsigned char ucHeadHeight;
			unsigned char ucLineHeight;
			unsigned char ucColumnSelect;
			unsigned long ulRowSelect;
			bool bInsert;
			bool bFieldChange;
			bool bSelected;
			bool bView;
			bool bActive;
			bool bHeadActive;
			RECT rcl2Dirty[2];
			char cRowStatus;
			unsigned char ucColumnMax;
			STField* vstFieldsOld;
			unsigned char ucRights;
			COStringA asNewValue;
			COEditLine* elInput;
			COEditBox* ebInput;
			COLookupBox* lbInput;
			COImage* imInput;
			CODate* daInput;
			STFileField stFileField;
			COStringA asFileName;
			VMBLOCK vbBool_true;
			VMBLOCK vbBool_false;
			STField** vpTable;
			bool* vbFieldChanged;
			unsigned char* vucDBTableColumn;
			COScrollBar* sbVertical;
			COScrollBar* sbHorizontal;
			BYTE ucScrollBarSize;
			D2D_SIZE_F szfCharacter;
			IDWriteTextFormat* ifText;
			D2D1_COLOR_F crfText;
			ID2D1SolidColorBrush* ifTextColor;
			D2D1_COLOR_F crfCell_Even;
			D2D1_COLOR_F crfCell_Odd;
			D2D1_COLOR_F crfCell_Selected;
			D2D1_COLOR_F crfCell_Delete;
			ID2D1SolidColorBrush* ifCellColor;
			void __vectorcall OnRender(void);
			void __vectorcall OnRender_Comma4(_In_ COStringA& asFieldValue, _In_ unsigned long& ulRow, _In_ unsigned char& ucColumn);
			void __vectorcall OnRender_Comma4_80(_In_ COStringA& asFieldValue, _In_ unsigned long& ulRow, _In_ unsigned char& ucColumn);
			void __vectorcall OnRender_Time(_In_ COStringA& asFieldValue, _In_ unsigned long& ulRow, _In_ unsigned char& ucColumn);
			void __vectorcall OnRender_Date(_In_ COStringA& asFieldValue, _In_ unsigned long& ulRow, _In_ unsigned char& ucColumn);
			void __vectorcall WM_InitPaint(void);
			void __vectorcall WM_Create(void);
			void __vectorcall WM_Size(_In_ LPARAM lParam);
			void __vectorcall WM_KeyDown(_In_ WPARAM wParam);
			bool __vectorcall WM_Command(_In_ WPARAM wParam, _In_ LPARAM lParam);
			void __vectorcall WM_ContexMenu(_In_ LPARAM lParam);
			void __vectorcall WM_VScroll(_In_ WPARAM wParam);
			void __vectorcall WM_HScroll(_In_ WPARAM wParam);
			void __vectorcall WM_LButtonUp(_In_ LPARAM lParam);
			void __vectorcall WM_MouseWheel(_In_ WPARAM wParam, _In_ LPARAM lParam);
			void __vectorcall SelectCell(_In_ unsigned long ulRowNew, _In_ unsigned char ucColumnNew);
			void __vectorcall InsertRollback(void);
			void __vectorcall ChangeRollback(void);
			bool __vectorcall ChangeValue(_In_ bool bInput);
			bool __vectorcall ChangeValue_Comma4(void);
			bool __vectorcall ChangeValue_Comma4_80(void);
			bool __vectorcall ChangeValue_Time(void);
			bool __vectorcall ChangeValue_Date(void);
			void __vectorcall ChangeValue_File(void);
			void __vectorcall ErrorMessage(_In_ COStringA* vasMessage);
			void __vectorcall DeleteChange(void);
			void __vectorcall DRInsert(void);
			void __vectorcall Insert(void);
			void __vectorcall Delete(_In_ unsigned long ulLine);
			void __vectorcall Change(_In_ COStringA* vasFieldValue, _In_ unsigned long ulLine, _In_ unsigned char ucColumn);
			void __vectorcall Change(_In_ char* pcFieldValue, _In_ unsigned long ulLine, _In_ unsigned char ucColumn);
			void __vectorcall Change(_In_ COStream* psmFile, _In_ char* pcFileSuffix, _In_ unsigned long ulLine, _In_ unsigned char ucColumn);
			void __vectorcall Change(_In_ VMBLOCK vbData, _In_ unsigned long ulBytes, _In_ char* pcFileSuffix, _In_ unsigned long ulLine, _In_ unsigned char ucColumn);
			void __vectorcall Send(void);
			void __vectorcall Input_VisibleFalse(void);
			void __vectorcall ChangeValue_Paint(_In_ unsigned long& ulLine, _In_ unsigned char& ucColumn);
			void __vectorcall DeleteInsert(void);
			void __vectorcall FieldValue(void);
			void __vectorcall FieldValue_String(_In_ unsigned char ucFieldtyp);
			void __vectorcall FieldValue_Comma4(void);
			void __vectorcall FieldValue_Comma4_80(void);
			void __vectorcall FieldValue_Time(void);
			void __vectorcall FieldValue_Date(void);
			void __vectorcall DRDelete(void);
			inline unsigned char __vectorcall FieldTyp(_In_ unsigned char ucStatusColumn);
			unsigned char __vectorcall DecimalPlaces(_In_ unsigned char ucColumn);
			void __vectorcall Input_Position(_In_ COElement* pElement, _In_ STScrollInfo& stScrollInfo);
			void __vectorcall ColumnHight(_In_ unsigned char ucHead, _In_ unsigned char ucLine);
			unsigned char __vectorcall NumberOfColumns(void);
			unsigned long __vectorcall NumberOfRow(void);
			unsigned long __vectorcall SelectRow(void);
			unsigned char __vectorcall SelectColumn(void);
			void __vectorcall NewTable(void);
			void __vectorcall NewTable_Paint(void);
			STField* __vectorcall DRCreate(void);
			void __vectorcall DRAppend(STField* pstFields);
			void __vectorcall QuickSort(long lColumn, unsigned char ucColumnStatus, long lIndexLeft, long lIndexRight);
			void __vectorcall QSIndexSwaping(long lIndex_1, long lIndex_2);
			char __vectorcall FieldCompare(unsigned char ucColumnStatus, STField& stField_1, STField& stField_2);
			char __vectorcall Comma4Compare(char* pcValue_1, char* pcValue_2);
			char __vectorcall Comma4_80Compare(char* pcValue_1, char* pcValue_2);
			char __vectorcall TimeCompare(char* pcValue_1, char* pcValue_2);
			COField* __vectorcall FieldCompare(COField* pfdField, unsigned long ulRow, unsigned char ucColumn);
			bool __vectorcall FileRead(_In_ char* pcFileName);
			bool __vectorcall FileWrite(_In_ char* pcFileName);
			void __vectorcall PrintData(_Out_ COStream* psmPrint);
			void __vectorcall Read(_Out_ COStream* psmData);
			void __vectorcall Write(_In_ VMBLOCK vbData, _In_ unsigned long ulBytes);
			void __vectorcall Write(_In_ COStream* psmData);
			void __vectorcall Input_Position(_In_ COElement* pElement, _In_ SCROLLINFO& stScrollInfo);
			void __vectorcall Input_Return(void);
			void __vectorcall Input_Escape(void);
			bool __vectorcall GetTextPoint(_In_ char* pcText, _In_ unsigned long ulTextLength, _Out_ D2D_SIZE_F& szfTextPoint);
			inline long __vectorcall FloatToLong(_In_ float fNumber);
			void __vectorcall ChangeSizeVisibleScrollBars(void);
			bool(__vectorcall* pfnServerConnected)(COTabBasis*);
			bool(__vectorcall* pfnDSSend)(COTabBasis*);


			protected:
			struct STColumn
			{
				long lWidth;
				unsigned short usFormat;
				unsigned char ucIndex;
				COStringA asEnum;
				COStringA asContent;
			};
			STColumn* vstColumns;
			VMEMORY vmTable;
			unsigned char ucNumberOfColumns;
			unsigned char* vucFieldTyp;
			COSwitchGroup* sgHead;
			void __vectorcall COTabBasisV(_In_ VMEMORY vmMemory, _In_z_ const char* pcClassName, _In_z_ const char* pcWindowName, _In_ unsigned int uiIDElementA,
																		_In_ unsigned long ulRow_WorksheetA, _In_ unsigned char ucColumns, _In_ STDeviceResources* pstDeviceResourcesA);

			public:
			VMEMORY __vectorcall COFreiV(void);
			void __vectorcall OnPaint(void);
			void(__vectorcall* pfnInputMask)(COTabBasis*);
			bool(__vectorcall* pfnCheckValue)(COTabBasis*, COStringA*);
			void(__vectorcall* pfnEmptyField)(COTabBasis*);
			void(__vectorcall* pfnInputList)(COTabBasis*);
			void(__vectorcall* pfnChangeValue_Addition)(unsigned char, COStringA*);
			void(__vectorcall* pfnDateTimeFormat)(unsigned char, COStringA*, COStringA*);
			void __vectorcall Rights(_In_ unsigned char ucRightsA);
			void __vectorcall FileOpen(void);
			void __vectorcall FileSaveAs(void);
			void __vectorcall FileSave(void);
			COStringA* __vectorcall TestValue(_Out_ COStringA* pasValue);
			void __vectorcall BoolValueText(_In_z_ char* pcTrue, _In_z_ char* pcFalse);
			void __vectorcall EmptyField(_In_ COStringA* vasText, _In_ unsigned long ulRow, _In_ unsigned char ucColumn);
			void __vectorcall EmptyField(_In_ char* pcText, _In_ unsigned long ulRow, _In_ unsigned char ucColumn);
			void __vectorcall InputLine_CharacterSpecification(_In_ unsigned char ucCharacterSpecification);
			void __vectorcall InputLine_CharacterMask(_In_ const char* pcCharacterMask);
			void __vectorcall InputLine_SetCharacter_Max(_In_ unsigned long ulCharacter);
			void __vectorcall InputLine_Size(_In_ long lHeightA, _In_ long lWidthA);
			void __vectorcall LookupBox_SetText(_In_ unsigned char ucColumn, _In_ char* pcText);
			unsigned char __vectorcall LookupBox_GetSelectIndex(_In_ unsigned char ucColumn);
			COStringA& __vectorcall LookupBox_GetSelectEnum(_In_ unsigned char ucColumn, _Out_ COStringA& asEnum);
			bool __vectorcall LookupBox_SearchAndSetEnum(_In_ COStringA* vasEnum, _Out_ unsigned char& ucIndex);
			void __vectorcall InputEditBox_Size(_In_ long lHeightA, _In_ long lWidthA);
			void __vectorcall InputEditBox_SetCharacter_Max(_In_ unsigned long ulCharacter);
			void __vectorcall InputImage_Size(_In_ long lHeightA, _In_ long lWidthA);
			void __vectorcall InputDate_Size(_In_ long lHeightA, _In_ long lWidthA);
			void __vectorcall InputImage_Right(_In_ unsigned char ucRights);
			void __vectorcall InputDate_DateTimeFormat(const char* pcFormat_Date, const char* pcFormat_Time, bool bOrder_DateTime);
			HANDLE heSelect;

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		class __declspec(dllimport) COTable : public COTabBasis
		{
			private:

			protected:

			public:
			void __vectorcall COTableV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowsName, _In_ unsigned int uiIDElementA,
																 _In_ unsigned long ulRow_Worksheet, _In_  unsigned char ucColumns, _In_ STDeviceResources* pstDeviceResourcesA);
			VMEMORY __vectorcall COFreiV(void);
			void __vectorcall Column(_In_ unsigned char ucColoumn, _In_z_ const char* pcLabel, _In_ long lWidth,
															 _In_ unsigned short usFormat, _In_ unsigned char ucFieldTyp);

		};
		//---------------------------------------------------------------------------------------------------------------------------------------
		__declspec(dllimport) COTable* __vectorcall COTableV(_In_z_ const char* pcWindowsName, _In_ unsigned int uiIDElement, _In_ unsigned long ulRow_Worksheet,
																												 _In_ unsigned char ucColumns, _In_ STDeviceResources* pstDeviceResourcesA);
		__declspec(dllimport) COTable* __vectorcall COTableV(_In_ VMEMORY vmMemory, _In_z_ const char* pcWindowsName, _In_ unsigned int uiIDElement,
																												 _In_ unsigned long ulRow_Worksheet, _In_ unsigned char ucColumns, _In_ STDeviceResources* pstDeviceResourcesA);
		//---------------------------------------------------------------------------------------------------------------------------------------
	}
}
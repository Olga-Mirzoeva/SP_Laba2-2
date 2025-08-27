#pragma once
#define MAX_LOADSTRING 100
#include "Resource.h"

struct THREAD_PARAM
{
	int Num; //Номер потока (1,2)
	UINT XPos; //Позиция X области вывода
	UINT YPos; //Позиция Y области вывода
	HWND hWnd; //Дескриптор окна вывода
};

// Глобальные переменные:
extern HINSTANCE hInst;                                // текущий экземпляр
extern WCHAR szTitle[MAX_LOADSTRING];                  // Текст строки заголовка
extern WCHAR szWindowClass[MAX_LOADSTRING];            // имя класса главного окна


extern HANDLE ThreadHandle[4]; //Дескрипторы потоков
extern DWORD ThreadId[4]; //Идентификаторы потоков процессов
extern HANDLE hMutex;



// Отправить объявления функций, включенных в этот модуль кода:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProcThr(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK DlgThrInfo(HWND, UINT, WPARAM, LPARAM);
#include "framework.h"
#include "SpLb2-2.h"

//
//  ФУНКЦИЯ: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  ЦЕЛЬ: Обрабатывает сообщения в главном окне.
//
//  WM_COMMAND  - обработать меню приложения
//  WM_PAINT    - Отрисовка главного окна
//  WM_DESTROY  - отправить сообщение о выходе и вернуться
//
//

HANDLE ThreadHandle[4]; //Дескрипторы потоков
DWORD ThreadId[4]; //Идентификаторы потоков процессов

void for_delay(int param)
{
    double x, y, z; x = 2.0; y = 3.0;
    for (int i = 0; i < param; i++)
    {
        z = x * y - 1; z = z + 1;
    }
}

UINT g_uXPos = 10, g_uYPos = 40;
THREAD_PARAM thPar1 = { 1, g_uXPos, g_uYPos, nullptr },
             thPar2 = { 2, g_uXPos, g_uYPos + 30, nullptr };

DWORD WINAPI ThreadFunc1(PVOID); //Прототип функции потока

LRESULT CALLBACK WndProcThr(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        TCHAR messageCreate[100];
        // Разобрать выбор в меню:
        switch (wmId)
        {
        //----------------------------------
        case IDM_THR1_CREATE:
        {
            thPar1.hWnd = hWnd;
            HANDLE htr1 = CreateThread(nullptr, 0, ThreadFunc1, &thPar1, 0, &(ThreadId[thPar1.Num]));
            ThreadHandle[thPar1.Num] = htr1;
            _stprintf_s(messageCreate, TEXT("Создан поток %d"), htr1);
            MessageBox(NULL, messageCreate, TEXT("Создание потока №1"), MB_OK | MB_ICONINFORMATION);
        }break;
        //----------------------------------
        case IDM_THR1_CRTSUSP:
        {
            if (ThreadHandle[thPar1.Num] != NULL) 
            {
                MessageBox(NULL, TEXT("Поток уже создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
                break;
            }
            HANDLE htr1 = CreateThread(nullptr, 0, ThreadFunc1, &thPar1, CREATE_SUSPENDED, &(ThreadId[thPar1.Num]));
            ThreadHandle[thPar1.Num] = htr1;
            _stprintf_s(messageCreate, TEXT("Создан спящий поток %d"), htr1);
            MessageBox(NULL, messageCreate, TEXT("Создание спящего потока №1"), MB_OK | MB_ICONINFORMATION);
            

        }break;
        //----------------------------------
        case IDM_THR1_SUSP:
        {
            if (ThreadHandle[thPar1.Num] != NULL)
            {
                SuspendThread(ThreadHandle[thPar1.Num]);
                _stprintf_s(messageCreate, TEXT("Поток приостановлен %d"), thPar1.Num);
                MessageBox(NULL, messageCreate, TEXT("Приостановка потока №1"), MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(NULL, TEXT("Поток не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_THR1_RESUME:
        {
            if (ThreadHandle[thPar1.Num] != NULL)
            {
                ResumeThread(ThreadHandle[thPar1.Num]);
                _stprintf_s(messageCreate, TEXT("Поток возобновлен %d"), thPar1.Num);
                MessageBox(NULL, messageCreate, TEXT("Возобновление потока №1"), MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(NULL, TEXT("Поток не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_THR1_CLOSE:
        {
            if (ThreadHandle[thPar1.Num] != NULL)
            {
                TerminateThread(ThreadHandle[thPar1.Num],0);
                CloseHandle(ThreadHandle[thPar1.Num]);
                //ThreadHandle[thPar1.Num] = NULL;
                _stprintf_s(messageCreate, TEXT("Поток уничтожен %d"), thPar1.Num);
                MessageBox(NULL, messageCreate, TEXT("Уничтожение потока №1"), MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(NULL, TEXT("Поток не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_THR1_PRIORUP:
        {
            if (ThreadHandle[thPar1.Num] != NULL)
            {
                int priority = GetThreadPriority(ThreadHandle[thPar1.Num]);
                if (priority < 10)
                {
                    SetThreadPriority(ThreadHandle[thPar1.Num], priority + 1);
                    _stprintf_s(messageCreate, TEXT("Приоритет потока увеличен %d"), thPar1.Num);
                    MessageBox(NULL, messageCreate, TEXT("Увеличение приоритета потока №1"), MB_OK | MB_ICONINFORMATION);
                }
            }
            else
            {
                MessageBox(NULL, TEXT("Поток не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_THR1_PRIORDOWN:
        {
            if (ThreadHandle[thPar1.Num] != NULL)
            {
                int priority = GetThreadPriority(ThreadHandle[thPar1.Num]);
                if (priority < 10 && priority>0)
                {
                    SetThreadPriority(ThreadHandle[thPar1.Num], priority - 1);
                    _stprintf_s(messageCreate, TEXT("Приоритет потока уменьшен %d"), thPar1.Num);
                    MessageBox(NULL, messageCreate, TEXT("Уменьшение приоритета потока №1"), MB_OK | MB_ICONINFORMATION);
                }
            }
            else
            {
                MessageBox(NULL, TEXT("Поток не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_THR2_CREATE:
        {
            thPar2.hWnd = hWnd;
            HANDLE htr2 = CreateThread(nullptr, 0, ThreadFunc1, &thPar2, 0, &(ThreadId[thPar2.Num]));
            ThreadHandle[thPar2.Num] = htr2;
            _stprintf_s(messageCreate, TEXT("Создан поток %d"), htr2);
            MessageBox(NULL, messageCreate, TEXT("Создание потока №2"), MB_OK | MB_ICONINFORMATION);
        }break;
        //----------------------------------
        case IDM_THR2_CRTSUSP:
        {
            if (ThreadHandle[thPar2.Num] != NULL)
            {
                MessageBox(NULL, TEXT("Поток уже создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
                break;
            }
            HANDLE htr2 = CreateThread(nullptr, 0, ThreadFunc1, &thPar2, CREATE_SUSPENDED, &(ThreadId[thPar2.Num]));
            ThreadHandle[thPar2.Num] = htr2;
            _stprintf_s(messageCreate, TEXT("Создан спящий поток %d"), htr2);
            MessageBox(NULL, messageCreate, TEXT("Создание спящего потока №2"), MB_OK | MB_ICONINFORMATION);


        }break;
        //----------------------------------
        case IDM_THR2_SUSP:
        {
            if (ThreadHandle[thPar2.Num] != NULL)
            {
                SuspendThread(ThreadHandle[thPar2.Num]);
                _stprintf_s(messageCreate, TEXT("Поток приостановлен %d"), thPar2.Num);
                MessageBox(NULL, messageCreate, TEXT("Приостановка потока №2"), MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(NULL, TEXT("Поток не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_THR2_RESUME:
        {
            if (ThreadHandle[thPar2.Num] != NULL)
            {
                ResumeThread(ThreadHandle[thPar2.Num]);
                _stprintf_s(messageCreate, TEXT("Поток возобновлен %d"), thPar2.Num);
                MessageBox(NULL, messageCreate, TEXT("Возобновление потока №1"), MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(NULL, TEXT("Поток не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_THR2_CLOSE:
        {
            if (ThreadHandle[thPar2.Num] != NULL)
            {
                TerminateThread(ThreadHandle[thPar2.Num], 0);
                CloseHandle(ThreadHandle[thPar2.Num]);
                //ThreadHandle[thPar2.Num] = NULL;
                _stprintf_s(messageCreate, TEXT("Поток уничтожен %d"), thPar2.Num);
                MessageBox(NULL, messageCreate, TEXT("Уничтожение потока №1"), MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(NULL, TEXT("Поток не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_THR2_PRIORUP:
        {
            if (ThreadHandle[thPar2.Num] != NULL)
            {
                int priority = GetThreadPriority(ThreadHandle[thPar2.Num]);
                if (priority < 10)
                {
                    SetThreadPriority(ThreadHandle[thPar2.Num], priority + 1);
                    _stprintf_s(messageCreate, TEXT("Приоритет потока увеличен %d"), thPar2.Num);
                    MessageBox(NULL, messageCreate, TEXT("Увеличение приоритета потока №2"), MB_OK | MB_ICONINFORMATION);
                }
            }
            else
            {
                MessageBox(NULL, TEXT("Поток не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_THR2_PRIORDOWN:
        {
            if (ThreadHandle[thPar2.Num] != NULL)
            {
                int priority = GetThreadPriority(ThreadHandle[thPar2.Num]);
                if (priority < 10 && priority>0)
                {
                    SetThreadPriority(ThreadHandle[thPar2.Num], priority - 1);
                    _stprintf_s(messageCreate, TEXT("Приоритет потока уменьшен %d"), thPar2.Num);
                    MessageBox(NULL, messageCreate, TEXT("Уменьшение приоритета потока №2"), MB_OK | MB_ICONINFORMATION);
                }
            }
            else
            {
                MessageBox(NULL, TEXT("Поток не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_INFO_CUR:
        {
            
        }break;
        //----------------------------------
        case IDM_INFO_THR1:
        {
            DWORD threadId = ThreadId[1];
            HANDLE threadHandle = ThreadHandle[1];

            if (threadHandle != NULL) {
                // Get thread state
                DWORD exitCode;
                GetExitCodeThread(threadHandle, &exitCode);
                TCHAR state[50];
                if (exitCode == STILL_ACTIVE)
                    _tcscpy_s(state, TEXT("Активный"));
                else
                    _tcscpy_s(state, TEXT("Завершен"));

                // Get thread priority
                int priority = GetThreadPriority(threadHandle);

                // Calculate running time
                FILETIME creationTime, exitTime, kernelTime, userTime;
                GetThreadTimes(threadHandle, &creationTime, &exitTime, &kernelTime, &userTime);
                ULARGE_INTEGER timeCreated, currentTime;
                timeCreated.LowPart = creationTime.dwLowDateTime;
                timeCreated.HighPart = creationTime.dwHighDateTime;
                GetSystemTimeAsFileTime(&exitTime);
                currentTime.LowPart = exitTime.dwLowDateTime;
                currentTime.HighPart = exitTime.dwHighDateTime;

                ULONGLONG timeElapsed = currentTime.QuadPart - timeCreated.QuadPart;
                timeElapsed /= 10000; // convert to milliseconds

                TCHAR message[500];
                _stprintf_s(message, TEXT("Идентификатор потока: %u\nДескриптор потока: %p\nСостояние: %s\nПриоритет: %d\nВремя работы: %llu мс"),
                    threadId, threadHandle, state, priority, timeElapsed);

                MessageBox(NULL, message, TEXT("Информация о Потоке 1"), MB_OK | MB_ICONINFORMATION);
            }
            else {
                MessageBox(NULL, TEXT("Поток 1 не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_INFO_THR2:
        {
            DWORD threadId = ThreadId[2];
            HANDLE threadHandle = ThreadHandle[2];

            if (threadHandle != NULL) {
                // Get thread state
                DWORD exitCode;
                GetExitCodeThread(threadHandle, &exitCode);
                TCHAR state[50];
                if (exitCode == STILL_ACTIVE)
                    _tcscpy_s(state, TEXT("Активный"));
                else
                    _tcscpy_s(state, TEXT("Завершен"));

                // Get thread priority
                int priority = GetThreadPriority(threadHandle);

                // Calculate running time
                FILETIME creationTime, exitTime, kernelTime, userTime;
                GetThreadTimes(threadHandle, &creationTime, &exitTime, &kernelTime, &userTime);
                ULARGE_INTEGER timeCreated, currentTime;
                timeCreated.LowPart = creationTime.dwLowDateTime;
                timeCreated.HighPart = creationTime.dwHighDateTime;
                GetSystemTimeAsFileTime(&exitTime);
                currentTime.LowPart = exitTime.dwLowDateTime;
                currentTime.HighPart = exitTime.dwHighDateTime;

                ULONGLONG timeElapsed = currentTime.QuadPart - timeCreated.QuadPart;
                timeElapsed /= 10000; // convert to milliseconds

                TCHAR message[500];
                _stprintf_s(message, TEXT("Идентификатор потока: %u\nДескриптор потока: %p\nСостояние: %s\nПриоритет: %d\nВремя работы: %llu мс"),
                    threadId, threadHandle, state, priority, timeElapsed);

                MessageBox(NULL, message, TEXT("Информация о Потоке 2"), MB_OK | MB_ICONINFORMATION);
            }
            else {
                MessageBox(NULL, TEXT("Поток 2 не создан!"), TEXT("Ошибка"), MB_OK | MB_ICONERROR);
            }
        }break;
        //----------------------------------
        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        // TODO: Добавьте сюда любой код прорисовки, использующий HDC...
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Обработчик сообщений для окна "О программе".
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

//Функция, выполняемая в каждом
// отдельном потоке (функция потока)
//Обеспечивает вывод бегущей строки
DWORD WINAPI ThreadFunc1(PVOID pvParam)
{
    THREAD_PARAM* pThrParam; //Локальная переменная для параметра
    pThrParam = (THREAD_PARAM*)pvParam;
#define MAXCHAR 100
    TCHAR CreepStr[MAXCHAR]; //Буфер для символов строки
    TCHAR buf[MAXCHAR] = { 0 }; //Рабочий буфер для циклического сдвига
    int begIndex; // индекс начала выводимой последовательности
    int SLen = 0; //Длина строки
    RECT rc;
    HDC hDC;
    int cRun = 0; //Счетчик «пробегов» строки
    int N = 5; // Размер серии из «пробегов»
    //Формирование текста бегущей строки
    wsprintf(CreepStr, TEXT("########## 40331, Мирзоева, № %d, идентификатор - 0x%08X. >>>>>"),
        pThrParam->Num, ThreadId[pThrParam->Num]);
    // Длинна строки
    SLen = begIndex = lstrlen(CreepStr);
    lstrcpy(buf, CreepStr);
    // Задание прямоугольной области вывода
    GetClientRect(pThrParam->hWnd, &rc);
    rc.top = pThrParam->YPos;
    rc.left = pThrParam->XPos;
    rc.right = rc.right - pThrParam->XPos;
    // Получение контекста для вывода строки
    hDC = GetDC(pThrParam->hWnd);
    TCHAR c;
    // Бесконечный цикл вывода строк сериями по N строк
    while (TRUE)
    {
        //Взаимное исключение одновременного вывода
        //серии строк более чем одним потоком
        WaitForSingleObject(hMutex, INFINITE);
        ////////////////////////////////////////////////////
        //InvalidateRect(pThrParam->hWnd, &rc, TRUE);
        //
        //Cдвиг символов в рабочем буфере на одну позицию
        for (int j = 0; j < SLen; j++)
        {
            for (int i = 0; i <= j; i++)//Цикл сдвига
            {
                buf[j - i] = CreepStr[SLen - i];
                TextOut(hDC, rc.left, rc.top, &buf[0], j);
            }
            Sleep(200);
        }
        //Конец цикла полного первого «пробега» строки
        ///////////////////////////////////////////////////
        cRun = 1;
        TCHAR buf1[100];
        wsprintf(buf1, TEXT("№ %d Пробегов %d"), pThrParam->Num, cRun);
        TextOut(hDC, rc.left, rc.bottom - 70 + 20 * pThrParam->Num, buf1, 15);
        while (cRun < N)//Цикл вывода серии из N-1 строк
        {
            //Цикл продвижения строки на символ слева направо
            for (int j = 0; j < SLen; j++)
            {
                //Cдвиг символов в рабочем буфере на одну позицию
                c = buf[SLen - 1];
                for (int i = SLen; i > 0; i--)//Цикл сдвига
                    buf[i] = buf[i - 1];
                buf[0] = c;
                //Ввывод строки
                TextOut(hDC, rc.left, rc.top, buf, SLen);
                Sleep(200); 
            } //Конец цикла полного однократного «пробега» строки
            cRun++;
            wsprintf(buf1, TEXT("№ %d Пробегов %d"), pThrParam->Num, cRun);
            TextOut(hDC, rc.left, rc.bottom - 70 + 20 * pThrParam->Num, buf1, 16);
            
        }//Конец цикла вывода серии строк
        //конец критического участка кода – вывод серии строк
        ReleaseMutex(hMutex);
    }
    return 0;
}

// Sleep(200) - приостановка потока на 200 мсек для замедление "вращения" цикла
                // Альтернативный" подход - замедление "вращения" цикла
                // без отказа от остатка кванта путем выполнения
                // for_delay(10000000);
                // Позволяет наблюдать эффект от изменения приоритета потока.
                // Здесь for_delay(mywait) - любая работа, занимающая
                // процессор на некоторое время
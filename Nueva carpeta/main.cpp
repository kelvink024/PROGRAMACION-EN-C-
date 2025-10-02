#include <windows.h>
#include <cmath>
#include <cstdio>
#include <cstring>

#define ID_EDIT     100
#define ID_BTN0     101
#define ID_BTN1     102
#define ID_BTN2     103
#define ID_BTN3     104
#define ID_BTN4     105
#define ID_BTN5     106
#define ID_BTN6     107
#define ID_BTN7     108
#define ID_BTN8     109
#define ID_BTN9     110
#define ID_PUNTO    111

#define ID_SUM      112
#define ID_RES      113
#define ID_MUL      114
#define ID_DIV      115
#define ID_EQ       116
#define ID_CLR      117
#define ID_CE       118
#define ID_BACK     119

#define ID_COS      120
#define ID_TAN      121
#define ID_LOG      122
#define ID_FACT     123
#define ID_SQRT     124
#define ID_EXP      125
#define ID_PI       126
#define ID_PORC     127

#define ID_MMAS     128
#define ID_MMENOS   129
#define ID_MCLEAR   130
#define ID_MRESET   131

double valor1 = 0, valor2 = 0, memoria = 0;
char operacion[3] = "";
HINSTANCE g_hInstance; // hInstance global
HWND hEdit; // Edit global

LRESULT CALLBACK SecondWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {

    switch(msg) {
        case WM_CREATE: {
    int x0 = 20;
    int bw = 60, bh = 30;
    int gap = 5;

    /*CreateWindow("BUTTON", "Abrir ventana 2", WS_CHILD | WS_VISIBLE,
                 20, 20, 200, 30, hwnd, (HMENU)2000, NULL, NULL);*/

    hEdit = CreateWindow("EDIT", "0", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_RIGHT,
                         x0, 60, 4*(bw+gap)-gap, bh, hwnd, (HMENU)ID_EDIT, NULL, NULL);

    int y0 = 60 + bh + 10; 
    const char* labels[][4] = 
    {
        {"M+", "M-", "MC", "MR"},
        {"^", "RAIZ", "PI", "/"},
        {"LOG", "n!", "TAN", "*"},
        {"COS", "%", "<-", "-"},
        {"7", "8", "9", "+"},
        {"4", "5", "6", "CE"},
        {"1", "2", "3", "="},
        {"0", ".", "C", ""}
    };

    const int ids[][4] = 
    {
        {ID_MMAS, ID_MMENOS, ID_MCLEAR, ID_MRESET},
        {ID_EXP, ID_SQRT, ID_PI, ID_DIV},
        {ID_LOG, ID_FACT, ID_TAN, ID_MUL},
        {ID_COS, ID_PORC, ID_BACK, ID_RES},
        {ID_BTN7, ID_BTN8, ID_BTN9, ID_SUM},
        {ID_BTN4, ID_BTN5, ID_BTN6, ID_CE},
        {ID_BTN1, ID_BTN2, ID_BTN3, ID_EQ},
        {ID_BTN0, ID_PUNTO, ID_CLR, -1}
    };

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (ids[row][col] != -1) {
                CreateWindow("BUTTON", labels[row][col], WS_CHILD | WS_VISIBLE,
                             x0 + col*(bw+gap), y0, bw, bh, hwnd, (HMENU)ids[row][col], NULL, NULL);
            }
        }
        y0 += bh + gap;
    }

    break;
}


        case WM_COMMAND: {
            char buffer[256];
            GetWindowText(hEdit, buffer, 256);
            int id = LOWORD(wParam);

            // Números
            if (id >= ID_BTN0 && id <= ID_BTN9) {
                char numStr[2];
                sprintf(numStr, "%d", id - ID_BTN0);
                if (strcmp(buffer, "0") == 0) strcpy(buffer, numStr);
                else strcat(buffer, numStr);
                SetWindowText(hEdit, buffer);
            }

            // Punto decimal
            else if (id == ID_PUNTO) {
                if (strchr(buffer, '.') == NULL) {
                    strcat(buffer, ".");
                    SetWindowText(hEdit, buffer);
                }
            }

            // CLR y CE
            else if (id == ID_CLR) {
                SetWindowText(hEdit, "0");
                valor1 = 0;
                strcpy(operacion, "");
            }
            else if (id == ID_CE) {
                SetWindowText(hEdit, "0");
            }

            // Backspace
            else if (id == ID_BACK) {
                size_t len = strlen(buffer);
                if (len > 0) buffer[len - 1] = '\0';
                if (strlen(buffer) == 0) strcpy(buffer, "0");
                SetWindowText(hEdit, buffer);
            }

            // Operaciones básicas
            else if (id == ID_SUM || id == ID_RES || id == ID_MUL || id == ID_DIV || id == ID_EXP) {
                valor1 = atof(buffer);
                if (id == ID_SUM) strcpy(operacion, "+");
                else if (id == ID_RES) strcpy(operacion, "-");
                else if (id == ID_MUL) strcpy(operacion, "*");
                else if (id == ID_DIV) strcpy(operacion, "/");
                else if (id == ID_EXP) strcpy(operacion, "^");
                SetWindowText(hEdit, "0");
            }

            // Igual
            else if (id == ID_EQ) {
                valor2 = atof(buffer);
                double resultado = 0;
                if (strcmp(operacion, "+") == 0) resultado = valor1 + valor2;
                else if (strcmp(operacion, "-") == 0) resultado = valor1 - valor2;
                else if (strcmp(operacion, "*") == 0) resultado = valor1 * valor2;
                else if (strcmp(operacion, "/") == 0) {
                    if (valor2 != 0) resultado = valor1 / valor2;
                    else { SetWindowText(hEdit, "Error"); return 0; }
                }
                else if (strcmp(operacion, "^") == 0) resultado = pow(valor1, valor2);

                sprintf(buffer, "%.8g", resultado);
                SetWindowText(hEdit, buffer);
                strcpy(operacion, "");
            }

            // Funciones científicas
            else if (id == ID_SQRT) {
                double val = atof(buffer);
                if (val >= 0) sprintf(buffer, "%.8g", sqrt(val));
                else strcpy(buffer, "Error");
                SetWindowText(hEdit, buffer);
            }
            else if (id == ID_LOG) {
                double val = atof(buffer);
                if (val > 0) sprintf(buffer, "%.8g", log10(val));
                else strcpy(buffer, "Error");
                SetWindowText(hEdit, buffer);
            }
            else if (id == ID_FACT) {
                int n = atoi(buffer);
                if (n >= 0 && n <= 20) {
                    unsigned long long fact = 1;
                    for (int i = 1; i <= n; ++i) fact *= i;
                    sprintf(buffer, "%llu", fact);
                } else strcpy(buffer, "Error");
                SetWindowText(hEdit, buffer);
            }
            else if (id == ID_TAN) {
                double val = atof(buffer);
                sprintf(buffer, "%.8g", tan(val));
                SetWindowText(hEdit, buffer);
            }
            else if (id == ID_COS) {
                double val = atof(buffer);
                sprintf(buffer, "%.8g", cos(val));
                SetWindowText(hEdit, buffer);
            }
            else if (id == ID_PI) {
                sprintf(buffer, "%.8g", 3.141592653589793);
                SetWindowText(hEdit, buffer);
            }
            else if (id == ID_PORC) {
                double val = atof(buffer);
                sprintf(buffer, "%.8g", val/100.0);
                SetWindowText(hEdit, buffer);
            }

            // Memoria
            else if (id == ID_MMAS) memoria += atof(buffer);
            else if (id == ID_MMENOS) memoria -= atof(buffer);
            else if (id == ID_MCLEAR) memoria = 0;
            else if (id == ID_MRESET) {
                sprintf(buffer, "%.8g", memoria);
                SetWindowText(hEdit, buffer);
            }

            // Abrir segunda ventana
            else if (id == 2000) {
                CreateWindow("SecondWin", "Ventana secundaria",
                             WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                             150, 150, 400, 200,
                             hwnd, NULL, g_hInstance, NULL);
            }

            break;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

/*LRESULT CALLBACK SecondWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            CreateWindow("STATIC", "¡Hola desde la segunda ventana!",
                         WS_CHILD | WS_VISIBLE,
                         20, 20, 250, 30,
                         hwnd, NULL, g_hInstance, NULL);
            break;
        case WM_DESTROY:
            DestroyWindow(hwnd); // Solo cerramos esta ventana
            break;
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}*/

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow) {

    g_hInstance = hInstance;

    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "CalcWin";
    RegisterClass(&wc);

   /* WNDCLASS wc2 = {};
    wc2.lpfnWndProc = SecondWndProc;
    wc2.hInstance = hInstance;
    wc2.lpszClassName = "SecondWin";
    RegisterClass(&wc2);*/

    HWND hwnd = CreateWindow("CalcWin", "Calculadora Win32",
                             WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                             100, 100, 330, 450,
                             NULL, NULL, hInstance, NULL);

    MSG msg;
    while(GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}

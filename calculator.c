#include <windows.h>
#include <stdio.h>

#define ID_BUTTON_0 100
#define ID_BUTTON_1 101
#define ID_BUTTON_2 102
#define ID_BUTTON_3 103
#define ID_BUTTON_4 104
#define ID_BUTTON_5 105
#define ID_BUTTON_6 106
#define ID_BUTTON_7 107
#define ID_BUTTON_8 108
#define ID_BUTTON_9 109
#define ID_BUTTON_PLUS 110
#define ID_BUTTON_MINUS 111
#define ID_BUTTON_MUL 112
#define ID_BUTTON_DIV 113
#define ID_BUTTON_EQ 114
#define ID_BUTTON_CLR 115

char input[100] = "";
HWND hEdit;

LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);

void AddButton(HWND hwnd, char* text, int x, int y, int id) {
    CreateWindow("BUTTON", text, WS_VISIBLE | WS_CHILD,
        x, y, 50, 50, hwnd, (HMENU)id, NULL, NULL);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow) {
    WNDCLASSW wc = {0};

    wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
    wc.hInstance = hInst;
    wc.lpszClassName = L"calculatorApp";
    wc.lpfnWndProc = WindowProcedure;

    if (!RegisterClassW(&wc)) return -1;

    CreateWindowW(L"calculatorApp", L"C Calculator", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        100, 100, 300, 400, NULL, NULL, NULL, NULL);

    MSG msg = {0};

    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}

void AppendChar(char ch) {
    int len = strlen(input);
    input[len] = ch;
    input[len + 1] = '\0';
    SetWindowText(hEdit, input);
}

void EvaluateExpression() {
    int num1 = 0, num2 = 0;
    char op;
    sscanf(input, "%d%c%d", &num1, &op, &num2);

    int result = 0;
    switch (op) {
        case '+': result = num1 + num2; break;
        case '-': result = num1 - num2; break;
        case '*': result = num1 * num2; break;
        case '/': result = num2 != 0 ? num1 / num2 : 0; break;
    }

    sprintf(input, "%d", result);
    SetWindowText(hEdit, input);
}

LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch(msg) {
        case WM_CREATE:
            hEdit = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_RIGHT,
                20, 20, 240, 40, hwnd, NULL, NULL, NULL);

            AddButton(hwnd, "7", 20, 80, ID_BUTTON_7);
            AddButton(hwnd, "8", 80, 80, ID_BUTTON_8);
            AddButton(hwnd, "9", 140, 80, ID_BUTTON_9);
            AddButton(hwnd, "/", 200, 80, ID_BUTTON_DIV);

            AddButton(hwnd, "4", 20, 140, ID_BUTTON_4);
            AddButton(hwnd, "5", 80, 140, ID_BUTTON_5);
            AddButton(hwnd, "6", 140, 140, ID_BUTTON_6);
            AddButton(hwnd, "*", 200, 140, ID_BUTTON_MUL);

            AddButton(hwnd, "1", 20, 200, ID_BUTTON_1);
            AddButton(hwnd, "2", 80, 200, ID_BUTTON_2);
            AddButton(hwnd, "3", 140, 200, ID_BUTTON_3);
            AddButton(hwnd, "-", 200, 200, ID_BUTTON_MINUS);

            AddButton(hwnd, "0", 20, 260, ID_BUTTON_0);
            AddButton(hwnd, "C", 80, 260, ID_BUTTON_CLR);
            AddButton(hwnd, "=", 140, 260, ID_BUTTON_EQ);
            AddButton(hwnd, "+", 200, 260, ID_BUTTON_PLUS);
            break;

        case WM_COMMAND:
            if (wp >= ID_BUTTON_0 && wp <= ID_BUTTON_9) {
                AppendChar('0' + (wp - ID_BUTTON_0));
            } else if (wp == ID_BUTTON_PLUS) AppendChar('+');
            else if (wp == ID_BUTTON_MINUS) AppendChar('-');
            else if (wp == ID_BUTTON_MUL) AppendChar('*');
            else if (wp == ID_BUTTON_DIV) AppendChar('/');
            else if (wp == ID_BUTTON_CLR) {
                input[0] = '\0';
                SetWindowText(hEdit, input);
            } else if (wp == ID_BUTTON_EQ) {
                EvaluateExpression();
            }
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, msg, wp, lp);
    }
    return 0;
}

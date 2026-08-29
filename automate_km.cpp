#include <iostream>
#include <windows.h>
#include<vector>

using namespace std;

void click(){
    INPUT input;
    // ZeroMemory(&input, sizeof(input));
    input.type = INPUT_MOUSE;

    input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    SendInput(1, &input, sizeof(INPUT));

    ZeroMemory(&input, sizeof(INPUT));
    input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
    SendInput(1, &input, sizeof(INPUT));
}

void typeKeyboard(const wstring& str){
    for(wchar_t chr : str){
        INPUT input;
        input.type = INPUT_KEYBOARD;
        input.ki.dwFlags = KEYEVENTF_UNICODE;
        input.ki.wScan = chr;
        SendInput(1, &input, sizeof(INPUT));

        ZeroMemory(&input, sizeof(INPUT));
        input.ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
        SendInput(1, &input, sizeof(INPUT));
        Sleep(15);
    }
}

void typeKeyboardDirect(const std::wstring& text) {
    if (text.empty()) return;

    // Create an array buffer for both Key Down and Key Up actions for every character
    std::vector<INPUT> inputs(text.size() * 2);

    for (size_t i = 0; i < text.size(); ++i) {
        // Key Down Event configuration
        inputs[i * 2].type = INPUT_KEYBOARD;
        inputs[i * 2].ki.wScan = text[i];
        inputs[i * 2].ki.dwFlags = KEYEVENTF_UNICODE;

        // Key Up Event configuration
        inputs[i * 2 + 1].type = INPUT_KEYBOARD;
        inputs[i * 2 + 1].ki.wScan = text[i];
        inputs[i * 2 + 1].ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
    }

    // Instantly inject the whole array into the OS buffer in 1 microsecond
    SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT));
}

int main(){
    cout << "terminate!" << endl;
    Sleep(1000);
    click();
    Sleep(100);
    cout << "test" << endl;
    Sleep(2000);
    wstring str = L"I love C++ Programming";
    typeKeyboardDirect(str);

    return 0;
}


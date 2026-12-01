#include <functional>
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <sstream>
#include <string>
#include <iostream>
#define main slotsmith_console_main
#include "core.cpp"
#undef main

static HWND outputBox, inputBox, statusText;
static HFONT fontUI;
static std::string capture(const std::function<void()>& fn) {
    std::ostringstream buffer;
    std::streambuf* previous = std::cout.rdbuf(buffer.rdbuf());
    try { fn(); } catch (...) { std::cout.rdbuf(previous); throw; }
    std::cout.rdbuf(previous);
    return buffer.str();
}
static std::wstring wide(const std::string& s) {
    if(s.empty()) return L"";
    int n=MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,nullptr,0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,&w[0],n);
    w.pop_back();return w;
}
static void showOutput(const std::string& s) {
    std::string fixed;

    for (char c : s) {
        if (c == '\n') {
            fixed += "\r\n";
        } else if (c != '\r') {
            fixed += c;
        }
    }

    SetWindowTextW(outputBox, wide(fixed).c_str());
}
static void showStatus(const wchar_t* s) { SetWindowTextW(statusText,s); }
static std::string getCode() { wchar_t w[256]={};GetWindowTextW(inputBox,w,256);int n=WideCharToMultiByte(CP_UTF8,0,w,-1,nullptr,0,nullptr,nullptr);std::string s(n,'\0');WideCharToMultiByte(CP_UTF8,0,w,-1,&s[0],n,nullptr,nullptr);s.pop_back();return s; }
static void execute(int id) {
    if(id==101){showOutput(capture(build));showStatus(L"Timetable generated. Click Verify to check conflicts.");}
    if(id==102){std::string code=getCode();if(code.empty()){showOutput("Enter a group, teacher or room code (e.g. CSE3A, T01, LT1).");return;}showOutput(capture([&](){show(code);}));showStatus(L"Showing selected timetable.");}
    if(id==103){showOutput(capture(verify));showStatus(L"Verification checks conflicts and room capacity; unscheduled lectures are reported by Build.");}
    if(id==104){showOutput(capture(faculty));showStatus(L"Teacher-to-course assignments.");}
    if(id==105){showOutput(capture(exportCSV));showStatus(L"CSV saved in the application's working folder.");}
    if(id==106){wchar_t filename[MAX_PATH]={};OPENFILENAMEW ofn={};ofn.lStructSize=sizeof(ofn);ofn.hwndOwner=GetParent(outputBox);ofn.lpstrFile=filename;ofn.nMaxFile=MAX_PATH;ofn.lpstrFilter=L"Text files\0*.txt\0All files\0*.*\0";ofn.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST;if(GetOpenFileNameW(&ofn)){int n=WideCharToMultiByte(CP_UTF8,0,filename,-1,nullptr,0,nullptr,nullptr);std::string p(n,'\0');WideCharToMultiByte(CP_UTF8,0,filename,-1,&p[0],n,nullptr,nullptr);p.pop_back();bool ok=false;std::string result=capture([&](){ok=load(p);});showOutput(result);showStatus(ok?L"Dataset loaded. Click Generate Timetable.":L"Could not load dataset.");}}
}
static LRESULT CALLBACK WindowProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 if(msg==WM_COMMAND){int id=LOWORD(wp);if(id>=101&&id<=106)execute(id);return 0;}
 if(msg==WM_SIZE){int w=LOWORD(lp),h=HIWORD(lp);if(outputBox){MoveWindow(outputBox,20,145,w-40,h-215,TRUE);MoveWindow(statusText,20,h-58,w-40,35,TRUE);}return 0;}
 if(msg==WM_DESTROY){DeleteObject(fontUI);PostQuitMessage(0);return 0;}
 return DefWindowProcW(hwnd,msg,wp,lp);
}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,LPWSTR,int showCmd){
 WNDCLASSW wc={};wc.lpfnWndProc=WindowProc;wc.hInstance=h;wc.lpszClassName=L"SlotSmithWindow";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&wc);
 HWND hwnd=CreateWindowExW(0,wc.lpszClassName,L"SlotSmith | University Timetable & Classroom Allocation",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,1050,700,nullptr,nullptr,h,nullptr);
 fontUI=CreateFontW(-18,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
 auto control=[&](const wchar_t* cls,const wchar_t* txt,DWORD style,int x,int y,int w,int hh,int id)->HWND{HWND v=CreateWindowExW(0,cls,txt,style|WS_CHILD|WS_VISIBLE,x,y,w,hh,hwnd,(HMENU)(INT_PTR)id,h,nullptr);SendMessageW(v,WM_SETFONT,(WPARAM)fontUI,TRUE);return v;};
 control(L"STATIC",L"SlotSmith  |  University Timetable & Classroom Allocation",SS_LEFT,20,12,980,32,0);
 control(L"BUTTON",L"Generate Timetable",BS_PUSHBUTTON,20,55,172,36,101);
 control(L"BUTTON",L"Verify Clashes",BS_PUSHBUTTON,200,55,145,36,103);
 control(L"BUTTON",L"Teacher Allocation",BS_PUSHBUTTON,353,55,175,36,104);
 control(L"BUTTON",L"Export CSV",BS_PUSHBUTTON,536,55,125,36,105);
 control(L"BUTTON",L"Load Data",BS_PUSHBUTTON,669,55,125,36,106);
 control(L"STATIC",L"Group / Teacher / Room:",SS_LEFT,20,106,200,27,0);
 inputBox=control(L"EDIT",L"CSE3A",WS_BORDER|ES_AUTOHSCROLL,218,103,155,31,201);
 control(L"BUTTON",L"Show Timetable",BS_PUSHBUTTON,382,102,160,33,102);
 outputBox=CreateWindowExW(WS_EX_CLIENTEDGE,L"EDIT",L"Click Generate Timetable to start.",WS_CHILD|WS_VISIBLE|ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL|WS_VSCROLL,20,145,990,480,hwnd,(HMENU)202,h,nullptr);
 HFONT mono=CreateFontW(-17,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,FIXED_PITCH,L"Consolas");SendMessageW(outputBox,WM_SETFONT,(WPARAM)mono,TRUE);
 statusText=control(L"STATIC",L"Ready. This version uses greedy teacher, slot and room allocation.",SS_LEFT,20,630,990,35,0);
 ShowWindow(hwnd,showCmd);UpdateWindow(hwnd);
 std::string init=capture([&](){load("data/sample_term.txt");});if(groups.empty()){init+="\nCould not find data/sample_term.txt. Use Load Data to select it.";}showOutput(init);
 MSG msg;while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}DeleteObject(mono);return 0;
}

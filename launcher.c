#define UNICODE
#include <windows.h>
#include <wininet.h>
#include <stdio.h>
#include <math.h>
#include "catalog.h"

#define BUILD 110
#define BG RGB(12,16,21)
#define PANEL RGB(26,31,38)
#define WHITE RGB(246,248,251)
#define MUTED RGB(173,185,197)
#define accent (state.blue?RGB(81,189,255):RGB(255,136,59))
#define part(i) parts[i][state.pick[i]]
#define CHECKED (WM_APP+1)

typedef struct {DWORD pick[8],res,quality,blue,minimum;} State;
static State state;
static HKEY key;
static HWND buttons[13];
static HFONT normal,bold,large;
static HDC images;
static LPCWSTR status=L"Buscando actualizaciones…";
static LPCWSTR resolutions[]={L"1080p",L"1440p",L"4K"};
static LPCWSTR qualities[]={L"Alta",L"Media",L"Ultra"};
static LPCWSTR games[]={L"Cyberpunk 2077",L"Fortnite DX12",L"Warzone",L"Forza Horizon 5",L"Red Dead Redemption 2",L"Counter-Strike 2",L"Valorant"};
static WCHAR results[7][64],power[128],warning[180];
static double fps[7];

static void save(void){
    if(key)RegSetValueExW(key,L"Profile",0,REG_BINARY,(BYTE*)&state,sizeof state);
}
static void load(void){
    DWORD size=sizeof state;
    if(RegCreateKeyExW(HKEY_CURRENT_USER,L"Software\\RigLab",0,NULL,0,KEY_READ|KEY_WRITE,NULL,&key,NULL)||
       RegGetValueW(key,NULL,L"Profile",RRF_RT_REG_BINARY,NULL,&state,&size)||size!=sizeof state)
        state=(State){.res=1};
    for(int i=0;i<8;i++)
        if(state.pick[i]>=ARRAYSIZE(parts[i])||!part(i).label)state.pick[i]=0;
    state.res%=3;state.quality%=3;
}
static DWORD WINAPI check(LPVOID hwnd){
    HINTERNET net=InternetOpenW(L"RigLab/1.1",INTERNET_OPEN_TYPE_PRECONFIG,NULL,NULL,0);
    int code=0;
    if(net){
        DWORD timeout=5000;
        InternetSetOptionW(net,INTERNET_OPTION_CONNECT_TIMEOUT,&timeout,sizeof timeout);
        InternetSetOptionW(net,INTERNET_OPTION_RECEIVE_TIMEOUT,&timeout,sizeof timeout);
        HINTERNET req=InternetOpenUrlW(net,L"https://raw.githubusercontent.com/AngelJon03/Configurar-Pc/main/minimum.txt",NULL,0,INTERNET_FLAG_RELOAD|INTERNET_FLAG_NO_CACHE_WRITE,0);
        if(req){
            DWORD http=0,size=sizeof http,n=0;
            char buf[32]={0};
            if(HttpQueryInfoW(req,HTTP_QUERY_STATUS_CODE|HTTP_QUERY_FLAG_NUMBER,&http,&size,NULL)&&http==200&&
               InternetReadFile(req,buf,sizeof(buf)-1,&n)&&n>0&&n<12){
                char *end;
                long v=strtol(buf,&end,10);
                if(v>0&&v<100000000&&!* (end+strspn(end,"\r\n")))code=v;
            }
            InternetCloseHandle(req);
        }
        InternetCloseHandle(net);
    }
    PostMessageW(hwnd,CHECKED,code,0);
    return 0;
}
static void calculate(void){
    int watts=part(0).watts+part(1).watts+80,need=(int)ceil(watts*1.3/50)*50;
    swprintf(power,128,L"Consumo estimado   %d W      /      Fuente sugerida   %d W",watts,need);
    warning[0]=0;
    if(part(3).value<need)wcscat(warning,L"Fuente insuficiente.  ");
    if(part(0).label[0]=='R'&&((part(0).label[8]=='5')!=(wcsstr(part(2).label,L"DDR4")!=NULL)))
        wcscat(warning,L"RAM incompatible.  ");
    if(state.res>part(6).value)wcscat(warning,L"Supera la resolución del monitor.");
    double gpu=part(1).value*(double[]){1,.7,.38}[state.res]*(double[]){1,1.32,.77}[state.quality];
    for(int i=0;i<7;i++){
        fps[i]=fmin(gpu*(int[]){82,110,96,126,89,260,425}[i],part(0).value*(int[]){152,235,184,225,164,365,520}[i])*(part(2).value<16?.76:1);
        swprintf(results[i],64,L"%d–%d FPS",(int)round(.85*fps[i]),(int)round(1.15*fps[i]));
    }
}
static void copyList(HWND hwnd){
    WCHAR list[4096]=L"RigLab 1.1\r\n";
    for(int i=0;i<8;i++){
        wcscat(list,categories[i]);wcscat(list,L": ");wcscat(list,part(i).label);wcscat(list,L"\r\n");
    }
    wcscat(list,power);wcscat(list,L"\r\n");wcscat(list,warning);wcscat(list,L"\r\n");
    wcscat(list,resolutions[state.res]);wcscat(list,L" · ");wcscat(list,qualities[state.quality]);
    for(int i=0;i<7;i++){
        wcscat(list,L"\r\n");wcscat(list,games[i]);wcscat(list,L"   ");wcscat(list,results[i]);
    }
    if(OpenClipboard(hwnd)){
        HGLOBAL h=GlobalAlloc(GMEM_MOVEABLE,(wcslen(list)+1)*sizeof(WCHAR));
        WCHAR *dst=h?GlobalLock(h):NULL;
        if(dst){
            wcscpy(dst,list);GlobalUnlock(h);EmptyClipboard();
            if(SetClipboardData(CF_UNICODETEXT,h))h=NULL;
        }
        if(h)GlobalFree(h);
        CloseClipboard();
    }
}
static void box(HDC dc,int x,int y,int w,int h,COLORREF c){
    SetDCBrushColor(dc,c);
    FillRect(dc,&(RECT){x,y,x+w,y+h},GetStockObject(DC_BRUSH));
}
static void label(HDC dc,int x,int y,int w,int h,LPCWSTR s,HFONT f,COLORREF color){
    SelectObject(dc,f);SetBkMode(dc,TRANSPARENT);SetTextColor(dc,color);
    DrawTextW(dc,s,-1,&(RECT){x,y,x+w,y+h},DT_NOPREFIX|DT_WORDBREAK|DT_END_ELLIPSIS);
}
static LPCWSTR caption(int i){
    if(i<8)return part(i).label;
    if(i==8)return resolutions[state.res];
    if(i==9)return qualities[state.quality];
    if(i==10)return state.blue?L"Usar naranja":L"Usar azul";
    return i==11?L"Reiniciar":L"Copiar lista";
}
static void drawButton(DRAWITEMSTRUCT *d){
    int i=d->CtlID-100,w=d->rcItem.right,h=d->rcItem.bottom;
    HDC dc=d->hDC;
    box(dc,0,0,w,h,(d->itemState&ODS_SELECTED)?RGB(48,55,66):PANEL);
    box(dc,0,0,3,h,accent);
    if(i<8){
        int pic=part(i).image;
        if(pic>=0){
            SetStretchBltMode(dc,HALFTONE);
            StretchBlt(dc,10,17,74,74,images,pic%3*120,pic/3*120,120,120,SRCCOPY);
        }else label(dc,22,42,60,24,L"SSD",bold,MUTED);
        label(dc,96,13,w-105,23,categories[i],bold,accent);
        label(dc,96,40,w-102,65,caption(i),normal,WHITE);
    }else label(dc,15,9,w-18,25,caption(i),bold,accent);
    if(d->itemState&ODS_FOCUS)DrawFocusRect(dc,&d->rcItem);
}
static void paint(HWND hwnd){
    PAINTSTRUCT ps;
    HDC dc=BeginPaint(hwnd,&ps);
    box(dc,0,0,1040,650,BG);
    label(dc,22,13,220,45,L"RigLab",large,accent);
    label(dc,150,28,370,26,L"1.1   /   CONFIGURADOR DE PC",bold,MUTED);
    label(dc,676,78,350,32,L"Rendimiento estimado",bold,WHITE);
    for(int i=0;i<7;i++){
        int y=166+i*53;
        label(dc,676,y,216,26,games[i],normal,WHITE);
        label(dc,898,y,130,25,results[i],bold,accent);
        box(dc,676,y+28,341,6,PANEL);
        box(dc,676,y+28,(int)fmin(341,341*fps[i]/240),6,accent);
    }
    label(dc,22,556,640,25,power,bold,WHITE);
    label(dc,22,586,640,50,warning,normal,accent);
    label(dc,676,542,348,70,L"Escala de 240 FPS. Imágenes y métricas orientativas. Revisa la compatibilidad antes de comprar.",normal,MUTED);
    label(dc,676,615,340,25,status,normal,accent);
    EndPaint(hwnd,&ps);
}
static void action(HWND hwnd,int i){
    if(i<8){
        HMENU menu=CreatePopupMenu();
        for(int j=0;parts[i][j].label;j++)
            AppendMenuW(menu,MF_STRING|(state.pick[i]==j?MF_CHECKED:0),j+1,parts[i][j].label);
        RECT r;GetWindowRect(buttons[i],&r);
        int n=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_NONOTIFY,r.left,r.bottom,0,hwnd,NULL);
        DestroyMenu(menu);
        if(!n)return;
        state.pick[i]=n-1;
        if(i==6)state.res=(int)part(6).value;
    }else if(i==8)state.res=(state.res+1)%3;
    else if(i==9)state.quality=(state.quality+1)%3;
    else if(i==10)state.blue=!state.blue;
    else if(i==11)state=(State){.blue=state.blue,.res=1,.minimum=state.minimum};
    else copyList(hwnd);
    calculate();save();
    for(int j=0;j<13;j++)SetWindowTextW(buttons[j],caption(j));
    RedrawWindow(hwnd,NULL,NULL,RDW_INVALIDATE|RDW_ALLCHILDREN);
}
static LRESULT CALLBACK proc(HWND hwnd,UINT msg,WPARAM w,LPARAM l){
    switch(msg){
    case WM_CREATE:
        for(int i=0;i<13;i++){
            int x=i<8?22+i%2*320:i<10?676+(i-8)*176:630+(i-10)*132;
            int y=i<8?76+i/2*118:i<10?109:17;
            buttons[i]=CreateWindowW(L"BUTTON",caption(i),WS_VISIBLE|WS_CHILD|BS_OWNERDRAW|WS_TABSTOP,
                x,y,i<8?308:i<10?165:122,i<8?107:39,hwnd,(HMENU)(INT_PTR)(100+i),GetModuleHandle(NULL),NULL);
        }
        return 0;
    case WM_COMMAND:
        if(LOWORD(w)>=100&&LOWORD(w)<113&&HIWORD(w)==BN_CLICKED)action(hwnd,LOWORD(w)-100);
        return 0;
    case WM_DRAWITEM:drawButton((DRAWITEMSTRUCT*)l);return TRUE;
    case WM_PAINT:paint(hwnd);return 0;
    case CHECKED:
        if(w>BUILD){
            state.minimum=w;save();EndMenu();ShowWindow(hwnd,SW_HIDE);
            if(MessageBoxW(hwnd,L"Actualización obligatoria. Descarga el nuevo RigLab.exe y reemplaza el anterior. ¿Abrir la descarga?",L"RigLab",MB_YESNO|MB_ICONINFORMATION)==IDYES)
                ShellExecuteW(NULL,L"open",L"https://github.com/AngelJon03/Configurar-Pc/releases/latest",NULL,NULL,SW_SHOW);
            DestroyWindow(hwnd);
        }else{
            status=w?L"Versión al día":L"Sin verificar actualizaciones";
            InvalidateRect(hwnd,NULL,FALSE);
        }
        return 0;
    case WM_DESTROY:PostQuitMessage(0);return 0;
    }
    return DefWindowProcW(hwnd,msg,w,l);
}
static HFONT font(int size,int weight){
    return CreateFontW(-size,0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
}
int WINAPI WinMain(HINSTANCE app,HINSTANCE prev,LPSTR args,int show){
    load();calculate();
    normal=font(16,400);bold=font(17,600);large=font(36,700);
    images=CreateCompatibleDC(NULL);
    HBITMAP bitmap=LoadImageW(app,MAKEINTRESOURCEW(1),IMAGE_BITMAP,0,0,LR_CREATEDIBSECTION);
    DIBSECTION sheet;
    if(bitmap&&GetObjectW(bitmap,sizeof sheet,&sheet)==sizeof sheet&&sheet.dsBm.bmBitsPixel==24){
        for(int y=0;y<sheet.dsBm.bmHeight;y++){
            BYTE *px=(BYTE*)sheet.dsBm.bmBits+y*sheet.dsBm.bmWidthBytes;
            for(int x=0;x<sheet.dsBm.bmWidth;x++,px+=3)
                px[0]=px[1]=px[2]=(px[0]+2*px[1]+px[2])/4;
        }
    }
    SelectObject(images,bitmap);
    WNDCLASSW cls={.hInstance=app,.lpszClassName=L"RigLab",.lpfnWndProc=proc,.hCursor=LoadCursor(NULL,IDC_ARROW)};
    RegisterClassW(&cls);
    DWORD style=WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN;
    RECT r={0,0,1040,650};AdjustWindowRect(&r,style,FALSE);
    HWND hwnd=CreateWindowW(cls.lpszClassName,L"RigLab 1.1.0",style,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,NULL,NULL,app,NULL);
    if(!hwnd)return 1;
    if(state.minimum>BUILD)PostMessageW(hwnd,CHECKED,state.minimum,0);
    else{
        ShowWindow(hwnd,SW_SHOW);
        HANDLE thread=CreateThread(NULL,0,check,hwnd,0,NULL);
        if(thread)CloseHandle(thread);
    }
    MSG m;
    while(GetMessageW(&m,NULL,0,0)>0){
        if(!IsDialogMessageW(hwnd,&m)){TranslateMessage(&m);DispatchMessageW(&m);}
    }
    return 0;
}

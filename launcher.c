#define UNICODE
#include <windows.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <stdio.h>
#include "page.h"

int WINAPI WinMain(HINSTANCE a,HINSTANCE b,LPSTR c,int d) {
    WCHAR path[MAX_PATH],url[2048],args[2100];
    DWORD len=2048;
    if(FAILED(SHGetFolderPathW(NULL,CSIDL_LOCAL_APPDATA,NULL,0,path)) ||
       !PathAppendW(path,L"RigLab")) goto error;
    if(!CreateDirectoryW(path,NULL) && GetLastError()!=ERROR_ALREADY_EXISTS) goto error;
    if(!PathAppendW(path,L"index.html")) goto error;
    FILE *f=_wfopen(path,L"wb");
    if(!f) goto error;
    size_t n=fwrite(page,1,sizeof(page),f);
    if(fclose(f)||n!=sizeof(page)) goto error;
    if(SUCCEEDED(UrlCreateFromPathW(path,url,&len,0))){
        swprintf(args,2100,L"--app=\"%ls\"",url);
        if((INT_PTR)ShellExecuteW(NULL,L"open",L"msedge.exe",args,NULL,SW_SHOWNORMAL)>32) return 0;
    }
    if((INT_PTR)ShellExecuteW(NULL,L"open",path,NULL,NULL,SW_SHOWNORMAL)>32) return 0;
error:
    MessageBoxW(NULL,L"No se pudo abrir RigLab. Prueba la edicion HTML.",L"RigLab",MB_ICONERROR);
    return 1;
}

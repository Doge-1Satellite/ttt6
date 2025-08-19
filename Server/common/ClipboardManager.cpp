#include "stdafx.h"  
#include "ClipboardManager.h"  
#include "until.h"  
#include <tlhelp32.h>  
#include <psapi.h>
#include <Shlwapi.h>

// 在 ClipboardManager.cpp 中添加  
CClipboardManager::CClipboardManager(CClientSocket *pClient, LPBYTE lparam) : CManager(pClient)  
{  
    // 初始化代码  
}  

CClipboardManager::~CClipboardManager()  
{  
    // 清理代码  
}

// ClipboardManager.cpp  
void CClipboardManager::OnReceive(LPBYTE lpBuffer, UINT nSize)    
{    
    // 直接处理剪贴板替换数据  
    HandleClipboardReplace((char*)lpBuffer, nSize);  
} 

void CClipboardManager::HandleClipboardReplace(char* pData, int nLen)    
{    
    // 使用直接API调用，与现有ScreenManager实现保持一致  
    if (!::OpenClipboard(NULL))    
        return;    
            
    ::EmptyClipboard();  
    HGLOBAL hMem = GlobalAlloc(GMEM_DDESHARE, nLen + 1);    
    if (hMem)    
    {    
        LPSTR lpstr = (LPSTR)GlobalLock(hMem);    
        memcpy(lpstr, pData, nLen);    
        lpstr[nLen] = '\0';  
        GlobalUnlock(hMem);    
        SetClipboardData(CF_TEXT, hMem);  
    }    
    CloseClipboard();    
}

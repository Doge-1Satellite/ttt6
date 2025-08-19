// ClipboardManager.h  
#include "Manager.h"   
#include <vector> 

class CClipboardManager : public CManager    
{  
public:  
    CClipboardManager(CClientSocket *pClient, LPBYTE lparam);  
    virtual ~CClipboardManager();  
    virtual void OnReceive(LPBYTE lpBuffer, UINT nSize);  
      
private:  
    void HandleClipboardReplace(char* pData, int nLen);  
};

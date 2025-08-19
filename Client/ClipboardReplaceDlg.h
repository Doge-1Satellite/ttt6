#pragma once  
#include "resource.h"  // 添加这行来包含资源ID定义  
  
class CClipboardReplaceDlg : public CDialog  
{  
public:  
    CClipboardReplaceDlg(CWnd* pParent = NULL);  
      
    enum { IDD = IDD_CLIPBOARD_REPLACE };  
      
    CButton m_checkEnable;  
    CEdit m_editRules;  
    CEdit m_editLog;  
      
    BOOL m_bEnabled;  
    CString m_strRules;  
    CString m_strLog;  
      
    void AddLog(const CString& strType, const CString& strOriginal, const CString& strReplaced);  
    CString GetReplacementAddress(const CString& strType);  
	BOOL IsEnabled() const { return m_bEnabled; }  

      
protected:  
    virtual void DoDataExchange(CDataExchange* pDX);  
    virtual BOOL OnInitDialog();  
	
    afx_msg void OnBnClickedCheckEnable();  
    afx_msg void OnBnClickedButtonClear();
	afx_msg void OnBnClickedButtonClearRules();  
    afx_msg void OnBnClickedButtonSave();
	virtual void OnOK();                      // 响应“确定”按钮
    afx_msg	void SaveSettingsToIni();                // 保存规则和状态到 INI 文件
	
    DECLARE_MESSAGE_MAP()  
};

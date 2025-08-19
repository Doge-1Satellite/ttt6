#include "stdafx.h"
#include "ClipboardReplaceDlg.h"
#include "resource.h"  // 包含资源ID定义

// 构造函数
CClipboardReplaceDlg::CClipboardReplaceDlg(CWnd* pParent)
    : CDialog(CClipboardReplaceDlg::IDD, pParent)
    , m_bEnabled(FALSE)
{
}

// 消息映射宏
BEGIN_MESSAGE_MAP(CClipboardReplaceDlg, CDialog)
    ON_BN_CLICKED(IDC_CHECK_ENABLE, OnBnClickedCheckEnable)
    ON_BN_CLICKED(IDC_BUTTON_CLEAR, OnBnClickedButtonClear)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_RULES, OnBnClickedButtonClearRules)  
    ON_BN_CLICKED(IDC_BUTTON_SAVE, OnBnClickedButtonSave)  
END_MESSAGE_MAP()

// 数据交换
void CClipboardReplaceDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_CHECK_ENABLE, m_checkEnable);
    DDX_Control(pDX, IDC_EDIT_RULES, m_editRules);
    DDX_Control(pDX, IDC_EDIT_LOG, m_editLog);
    DDX_Check(pDX, IDC_CHECK_ENABLE, m_bEnabled);
    DDX_Text(pDX, IDC_EDIT_RULES, m_strRules);
    DDX_Text(pDX, IDC_EDIT_LOG, m_strLog);
}

// 初始化对话框
BOOL CClipboardReplaceDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
	
    // 获取程序所在目录
    TCHAR szExePath[MAX_PATH];
    ::GetModuleFileName(NULL, szExePath, MAX_PATH);
	
    CString strPath = szExePath;
    strPath = strPath.Left(strPath.ReverseFind('\\')) + "\\address.ini";
	
    // 读取规则
    TCHAR szRules[4096] = { 0 };
    ::GetPrivateProfileString("Settings", "rules", "", szRules, sizeof(szRules), strPath);
    m_strRules = szRules;
    m_strRules.Replace("|", "\r\n");  // 恢复换行符
	
    // 读取启用状态
    TCHAR szOpen[10] = { 0 };
    ::GetPrivateProfileString("Settings", "open", "0", szOpen, sizeof(szOpen), strPath);
    m_bEnabled = (_ttoi(szOpen) != 0);
	
    UpdateData(FALSE);
	
    // 更新状态显示
    CStatic* pStatus = (CStatic*)GetDlgItem(IDC_STATIC_STATUS);
    if (pStatus)
    {
        pStatus->SetWindowText(m_bEnabled ? "状态: 已启用" : "状态: 未启用");
    }
	
    return TRUE;
}


void CClipboardReplaceDlg::OnOK()
{
    UpdateData(TRUE);              // 把控件内容同步到变量
    SaveSettingsToIni();           // 保存规则和状态
    CDialog::OnOK();               // 关闭对话框
}
void CClipboardReplaceDlg::SaveSettingsToIni()
{
    // 获取程序所在目录
    TCHAR szExePath[MAX_PATH];
    ::GetModuleFileName(NULL, szExePath, MAX_PATH);

    CString strPath = szExePath;
    strPath = strPath.Left(strPath.ReverseFind('\\')) + "\\address.ini";

    // 保存规则（使用 | 分隔）
    CString strRules = m_strRules;
    strRules.Replace("\r\n", "|");  // 替换换行符为 |
	
    ::WritePrivateProfileString("Settings", "rules", strRules, strPath);
    ::WritePrivateProfileString("Settings", "open", m_bEnabled ? "1" : "0", strPath);
}


// 获取替换地址
CString CClipboardReplaceDlg::GetReplacementAddress(const CString& strType)
{
    UpdateData(TRUE);

    CString strRules = m_strRules;
    CString strLine;
    int nPos = 0;

    while ((nPos = strRules.Find("\r\n")) != -1 || !strRules.IsEmpty())
    {
        if (nPos != -1)
        {
            strLine = strRules.Left(nPos);
            strRules = strRules.Mid(nPos + 2);
        }
        else
        {
            strLine = strRules;
            strRules.Empty();
        }

        int nSepPos = strLine.Find("----");
        if (nSepPos != -1)
        {
            CString strRuleType = strLine.Left(nSepPos);
            CString strReplacement = strLine.Mid(nSepPos + 4);

            if (strRuleType.CompareNoCase(strType) == 0)
            {
                return strReplacement;
            }
        }
    }

    return "";
}

// 添加日志
void CClipboardReplaceDlg::AddLog(const CString& strType, const CString& strOriginal, const CString& strReplaced)
{
    UpdateData(TRUE);

    CTime time = CTime::GetCurrentTime();
    CString strLogEntry;
    strLogEntry.Format("[%s] %s: %s -> %s\r\n",
        time.Format("%H:%M:%S"), strType, strOriginal, strReplaced);
	
    m_strLog += strLogEntry;
    UpdateData(FALSE);
	
    // 滚动到底部
    m_editLog.SetSel(-1, -1);
}

// 响应：启用复选框点击
void CClipboardReplaceDlg::OnBnClickedCheckEnable()  
{  
    UpdateData(TRUE);  
    // 更新状态显示  
    CStatic* pStatus = (CStatic*)GetDlgItem(IDC_STATIC_STATUS);  
    if (pStatus)  
    {  
        pStatus->SetWindowText(m_bEnabled ? "状态: 已启用" : "状态: 未启用");  
    }  
}  

// 响应：清除日志按钮点击
void CClipboardReplaceDlg::OnBnClickedButtonClear()  
{  
    m_strLog.Empty();  
    UpdateData(FALSE);  
}  

void CClipboardReplaceDlg::OnBnClickedButtonClearRules()  
{  
    m_strRules.Empty();  
    UpdateData(FALSE);  
}  

void CClipboardReplaceDlg::OnBnClickedButtonSave()  
{  
    UpdateData(TRUE);  
    CFileDialog dlg(FALSE, "txt", "clipboard_log.txt",   
        OFN_OVERWRITEPROMPT, "文本文件(*.txt)|*.txt||");  
	
    if (dlg.DoModal() == IDOK)  
    {  
        CFile file;  
        if (file.Open(dlg.GetPathName(), CFile::modeCreate | CFile::modeWrite))  
        {  
file.Write((LPCTSTR)m_strLog, m_strLog.GetLength());
            file.Close();  
            MessageBox("记录已保存", "提示", MB_OK | MB_ICONINFORMATION);  
        }  
    }  
}

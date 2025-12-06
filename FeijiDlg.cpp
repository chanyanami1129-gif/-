
// FeijiDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "Feiji.h"
#include "FeijiDlg.h"
#include "afxdialogex.h"
#include "feijicontrol.h"
using namespace GlobalParameters;
#include "resource.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CFeijiDlg 对话框




CFeijiDlg::CFeijiDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CFeijiDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CFeijiDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CFeijiDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, &CFeijiDlg::OnBnClickedButton1)
	ON_WM_TIMER()
	ON_EN_CHANGE(IDC_EDIT1, &CFeijiDlg::OnEnChangeEdit1)
	ON_MESSAGE(WM_MSG,MsgResponse) 
	ON_BN_CLICKED(IDC_BUTTON2, &CFeijiDlg::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON3, &CFeijiDlg::OnBnClickedButton3)
	ON_BN_CLICKED(IDC_BUTTON4, &CFeijiDlg::OnBnClickedButton4)
	ON_EN_CHANGE(IDC_EDIT9, &CFeijiDlg::OnEnChangeEdit9)
	ON_BN_CLICKED(IDOK, &CFeijiDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CFeijiDlg 消息处理程序

BOOL CFeijiDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// TODO: 在此添加额外的初始化代码
	GlobalParameters::h_window = GetSafeHwnd();

	if (!AfxSocketInit())
	{
		return FALSE;
	}
	if(m_sockNav.Create(m_NavPort,SOCK_DGRAM,NULL))//创???建?§数?y据Y套???接¨?字??
	{	
		m_sockNav.Bind(m_NavPort,m_StationIP);	//绑?¨?定?§接¨?收??导??航?数?y据Y
	}
	else
	{
		AfxMessageBox("Socket创???建?§数?y据Y失??ì败?¨?！ê?");
	}	
	if(m_sockCmd.Create(m_CmdPort,SOCK_DGRAM,NULL))//创???建?§指?令??套???接¨?字??
	{	
		m_sockCmd.Bind(m_CmdPort,m_StationIP);	//绑?¨?定?§发¤?é送¨?控?制?指?令??
	}
	else
	{
		AfxMessageBox("Socket指?令??创???建?§失??ì败?¨?！ê?");
	}	

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CFeijiDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CFeijiDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CFeijiDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CFeijiDlg::OnBnClickedButton1()
{
	SetTimer(1,500,NULL);
	Sleep(100);
	{
		//////////////////////////////////////////////////
		//导航数据格式配置
		//////////////////////////////////////////////////
		m_command = "AT*CONFIG=";
		m_command += SeqNum(seqnumstr);
		m_command += ",\"general:navdata_demo\"";
		m_command += ",\"TRUE\"";
		m_command += "\r\n";
		m_sockCmd.SendTo(m_command,m_command.GetLength(),m_CmdPort,m_ParrotIP,0);
		Sleep(30);
		m_command = "AT*CTRL=";
		m_command += SeqNum(seqnumstr);
		m_command += ",5,0";
		m_command += "\r\n";
		m_sockCmd.SendTo(m_command,m_command.GetLength(),m_CmdPort,m_ParrotIP,0);
		//////////////////////////////////////////////////
		//开启导航数据接收线程
		//////////////////////////////////////////////////
		recvdatalogic = true;
		g_hEvent = CreateEvent(NULL,FALSE,FALSE,NULL);
		SetEvent(g_hEvent);
		AfxBeginThread(RecvFun,this);
	}
}


void CFeijiDlg::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent)
	{
	case 1:
		{
			BYTE data[4];
			data[0] = 0x01;
			data[1] = 0x00;
			data[2] = 0x00;
			data[3] = 0x00;
			m_sockNav.SendTo(data,sizeof(data),m_NavPort,m_ParrotIP,0);
			break;
		}
	case 2:
	{
		if ((atof(m_targetalt)-g_display.d6)>0.1)//爬升
		{
			m_command = "AT*PCMD=";
			m_command += SeqNum(seqnumstr);
			m_command += ",1,0,0,1045220557,0";
			m_command += "\r\n";
			m_sockCmd.SendTo(m_command,m_command.GetLength(),m_CmdPort,m_ParrotIP,0);

		} 
		else if((atof(m_targetalt)-g_display.d6)<-0.1)//下降
		{
			m_command = "AT*PCMD=";
			m_command += SeqNum(seqnumstr);
			m_command += ",1,0,0,-1102263091,0";
			m_command += "\r\n";
			m_sockCmd.SendTo(m_command,m_command.GetLength(),m_CmdPort,m_ParrotIP,0);
		}
		else//悬停
		{
			m_command = "AT*PCMD=";
			m_command += SeqNum(seqnumstr);
			m_command += ",1,0,0,0,0";
			m_command += "\r\n";
			m_sockCmd.SendTo(m_command,m_command.GetLength(),m_CmdPort,m_ParrotIP,0);
		}
		break;
	}
	default:
		break;
	}

	CDialogEx::OnTimer(nIDEvent);
}
LRESULT CFeijiDlg::MsgResponse(WPARAM wparam,LPARAM lparam)
{
	CString m_recv;
	m_recv.Format(_T("%f"),g_display.d3);
	SetDlgItemText(IDC_EDIT1,m_recv);
	m_recv.Format(_T("%f"),g_display.d4);
	SetDlgItemText(IDC_EDIT2,m_recv);
	m_recv.Format(_T("%f"),g_display.d5);
	SetDlgItemText(IDC_EDIT3,m_recv);
	m_recv.Format(_T("%f"),g_display.d6);
	SetDlgItemText(IDC_EDIT4,m_recv);
	m_recv.Format(_T("%d"),g_display.d2);
	SetDlgItemText(IDC_EDIT5,m_recv);
	return 1;
}

void CFeijiDlg::OnEnChangeEdit1()
{
	// TODO:  如果该控件是 RICHEDIT 控件，它将不
	// 发送此通知，除非重写 CDialogEx::OnInitDialog()
	// 函数并调用 CRichEditCtrl().SetEventMask()，
	// 同时将 ENM_CHANGE 标志“或”运算到掩码中。

	// TODO:  在此添加控件通知处理程序代码
}


void CFeijiDlg::OnBnClickedButton2()
{
	m_command = "AT*REF=";
	m_command += SeqNum(seqnumstr);
	m_command += ",290718208";
	m_command += "\r\n";
	m_sockCmd.SendTo(m_command,m_command.GetLength(),m_CmdPort,m_ParrotIP,0);
}


void CFeijiDlg::OnBnClickedButton3()
{
	m_command = "AT*REF=";
	m_command += SeqNum(seqnumstr);
	m_command += ",290717696";
	m_command += "\r\n";
	m_sockCmd.SendTo(m_command,m_command.GetLength(),m_CmdPort,m_ParrotIP,0);
}


void CFeijiDlg::OnBnClickedButton4()//高度控制
{
	GetDlgItemText(IDC_EDIT9, m_targetalt);//读入输入的目标高度，注：小于2.5米
	if (m_targetalt == "")
	{
		AfxMessageBox("请输入目标高度！");
		return;
	}
	SetTimer(2,100,NULL);
}


void CFeijiDlg::OnEnChangeEdit9()
{
	// TODO:  如果该控件是 RICHEDIT 控件，它将不
	// 发送此通知，除非重写 CDialogEx::OnInitDialog()
	// 函数并调用 CRichEditCtrl().SetEventMask()，
	// 同时将 ENM_CHANGE 标志“或”运算到掩码中。

	// TODO:  在此添加控件通知处理程序代码
}


void CFeijiDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	CDialogEx::OnOK();
}

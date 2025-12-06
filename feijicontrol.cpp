#include "stdafx.h"
#include "feijicontrol.h"
namespace GlobalParameters{

	CAsyncSocket m_sockNav;   //导??航?数?y据Y通??§信?类¤¨¤
	CAsyncSocket m_sockCmd;   //飞¤¨?控?指?令??通??§信?类¤¨¤
	CString m_StationIP = _T("192.168.1.5"); //地??面?站?IP
	CString m_ParrotIP  = _T("192.168.1.1"); //飞¤¨?机¨?IP
	UINT m_NavPort      = 5554; //导??航?数?y据Y端?口¨?
	UINT m_CmdPort      = 5556; //指?令??数?y据Y端?口¨?
	CString m_command;          //发¤?é送¨?给?飞¤¨?机¨?的??指?令??
	LONG seqnumstr      = 0;    //指?令??计?数?y器??
	bool recvdatalogic  = false;//数?y据Y接¨?收??线?程¨?逻?辑-
	HWND h_window       = NULL;
	HANDLE g_hEvent     = NULL;
	BYTE recvdada[10240];
	BYTE navdata[56];
	CString m_targetalt;
	_navdata_demo_t *pnav = NULL;
	_navdata_display g_display;
	//初始化PID参数
	float pid_kp = 0.6f;        //比例系数（可根据实际调试调整）
	float pid_ki = 0.2f;        //积分系数（可根据实际调试调整）
	float pid_kd = 0.1f;        //微分系数（可根据实际调试调整）
	float last_error = 0.0f;    //上一次误差初始化为0
	float integral = 0.0f;      //积分项初始化为0
	float integral_limit = 0.5f;//积分限幅（防止积分饱和）

	CString SeqNum(LONG& num)
	{
		num ++;
		CString m_seqnumstr;
		m_seqnumstr.Format(_T("%d"),num);
		return m_seqnumstr;
	}
	UINT RecvFun(LPVOID lpvoid)
	{
		while (recvdatalogic)
		{
			WaitForSingleObject(g_hEvent,INFINITE);
			//接收飞机下传导航数据
			int iRecv = m_sockNav.ReceiveFrom(recvdada,sizeof(recvdada),m_ParrotIP,m_NavPort,0);
			if (iRecv != -1)//接收成功
			{
				for (int i=0;i<56;i++)
				{
					navdata[i] = recvdada[i];
				}
				pnav = (_navdata_demo_t *)navdata;
				g_display.d2 = pnav->vbat_flying_percentage;
				g_display.d3 = pnav->theta/1000.0;
				g_display.d4 = pnav->phi/1000.0;
				g_display.d5 = pnav->psi/1000.0;
				g_display.d6 = pnav->altitude/1000.0;
				g_display.d7 = pnav->vx;
				g_display.d8 = pnav->vy;
				g_display.d9 = pnav->vz;
				::SendMessage(h_window,WM_MSG,(WPARAM)(LPCTSTR)_T(""),32);
			}
			SetEvent(g_hEvent);
		}
		AfxMessageBox("数据接收线程退出");
		return 1;
	}
	CString FloatToInt(float x)
	{
		int* p_fx = (int*)&x;
		int m_ix = *p_fx;
		CString m_x_str;
		m_x_str.Format("%d",m_ix);
		return m_x_str;
	}
	CString IntToFloatT(int x)
	{
		float* p_ix = (float*)&x;
		float m_fx = *p_ix;
		CString m_x_str;
		m_x_str.Format("%.2f",m_fx);
		return m_x_str;
	}

	float PIDControllor(float x, float y)
	{
		return 1;
	}
}
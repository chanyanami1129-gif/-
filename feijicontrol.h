#pragma once
#include <afxsock.h>
#include <stdint.h>
#define WM_MSG WM_USER+1000
namespace GlobalParameters{

	extern CAsyncSocket m_sockNav;   //导??航?数?y据Y通??§信?类¤¨¤
	extern CAsyncSocket m_sockCmd;   //飞¤¨?控?指?令??通??§信?类¤¨¤
	extern CString m_StationIP;      //地??面?站?IP
	extern CString m_ParrotIP;       //飞¤¨?机¨?IP
	extern UINT m_NavPort;           //导??航?数?y据Y端?口¨?
	extern UINT m_CmdPort;           //指?令??数?y据Y端?口¨?
	extern CString m_command;        //发¤?é送¨?给?飞¤¨?机¨?的??指?令??
	extern LONG seqnumstr;           //指?令??计?数?y器??
	extern bool recvdatalogic;
	extern HWND h_window;
	extern HANDLE g_hEvent;
	extern BYTE recvdada[10240];     //存??储??é全¨?部?接¨?收??到??的??导??航?数?y据Y
	extern BYTE navdata[56];         //目?前??使?1用??了??导??航?数?y据Yrecvdada的??前??56位?
	extern CString m_targetalt;
	//导??航?数?y据Y接¨?收??结¨?构1体??
	struct _navdata_demo_t {
		uint32_t    header;
		uint32_t    state;
		uint32_t    sequence;
		uint32_t    vision;
		uint16_t    tag;					  
		uint16_t    size;					 
		uint32_t    ctrl_state;            
		uint32_t    vbat_flying_percentage;
		float       theta;                  
		float       phi;                    
		float       psi;                    
		int32_t     altitude;               
		float       vx;                     
		float       vy;                     
		float       vz;                     
	};
	extern _navdata_demo_t *pnav;
	//导??航?数?y据Y显?示??结¨?构1体??
	struct _navdata_display {
		uint32_t d2 ;//电??池?电??量??
		float d3    ;//俯?仰?角?
		float d4    ;//滚?转?a角?
		float d5    ;//航?向¨°角?
		float d6    ;//高?度¨¨
		float d7    ;//X轴¨?速¨?度¨¨
		float d8    ;//Y轴¨?速¨?度¨¨
		float d9    ;//Z轴¨?速¨?度¨¨
	};
	extern _navdata_display g_display;
	extern CString SeqNum(LONG& num);
	extern UINT RecvFun(LPVOID lpvoid);
	extern CString FloatToInt(float x);
	extern CString IntToFloatT(int x);
	extern float PIDControllor(float x,float y);
}


// StepMotor_handlerDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "StepMotor_handler.h"
#include "StepMotor_handlerDlg.h"
#include "afxdialogex.h"
#include <cstdint>
#include <vector>
#include <iostream>
#include <iomanip>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

HWND hCommWnd;

// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CStepMotorhandlerDlg 대화 상자



CStepMotorhandlerDlg::CStepMotorhandlerDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_STEPMOTOR_HANDLER_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_iStopBit = 0;
	m_iSerialPort = 5;
	m_iParity = 0;
	m_iDataBit = 3;
	m_iBaudRate = 1;
}

void CStepMotorhandlerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PortCOMBO, m_PotNum);
}

BEGIN_MESSAGE_MAP(CStepMotorhandlerDlg, CDialogEx)
	ON_MESSAGE(WM_COMM_READ, OnCommunication) //추가
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_OpenBTN, &CStepMotorhandlerDlg::OnBnClickedOpenbtn)
	ON_BN_CLICKED(IDC_CloseBTN, &CStepMotorhandlerDlg::OnBnClickedClosebtn)
	ON_BN_CLICKED(IDC_USE_SERIAL_BTN, &CStepMotorhandlerDlg::OnBnClickedUseSerialBtn)
	ON_BN_CLICKED(IDC_NO_SERIAL_BTN, &CStepMotorhandlerDlg::OnBnClickedNoSerialBtn)
	ON_BN_CLICKED(IDC_CW_BTN, &CStepMotorhandlerDlg::OnBnClickedCwBtn)
	ON_BN_CLICKED(IDC_CCW_BTN, &CStepMotorhandlerDlg::OnBnClickedCcwBtn)
	ON_BN_CLICKED(IDC_STOP_BTN, &CStepMotorhandlerDlg::OnBnClickedStopBtn)
	ON_BN_CLICKED(IDC_SET_LASTING_TURN_BTN, &CStepMotorhandlerDlg::OnBnClickedSetLastingTurnBtn)
	ON_BN_CLICKED(IDC_SET_NORMAL_TURN_BTN, &CStepMotorhandlerDlg::OnBnClickedSetNormalTurnBtn)
	ON_BN_CLICKED(IDC_TEST_BTN, &CStepMotorhandlerDlg::OnBnClickedTestBtn)
	ON_BN_CLICKED(IDC_EMERGENCY_STOP_BTN, &CStepMotorhandlerDlg::OnBnClickedEmergencyStopBtn)
END_MESSAGE_MAP()


// CStepMotorhandlerDlg 메시지 처리기

BOOL CStepMotorhandlerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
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
	hCommWnd = m_hWnd;
	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	
	m_PotNum.SetCurSel(23);

	// TODO: 여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CStepMotorhandlerDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CStepMotorhandlerDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CStepMotorhandlerDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

CString CStepMotorhandlerDlg::byIndexComPort(int xPort)
{
	CString PortName;
	if (xPort < 4)
	{
		PortName.Format(_T("COM%d"), xPort + 1);
	}
	else if (xPort >= 4)
	{
		PortName.Format(_T("\\\\.\\COM%d"), xPort + 1);
	}
	return PortName;
}

DWORD CStepMotorhandlerDlg::byIndexBaud(int xBaud)
{
	DWORD dwBaud;
	switch (xBaud)
	{
	case 0:		dwBaud = CBR_4800;		break;

	case 1:		dwBaud = CBR_9600;		break;

	case 2:		dwBaud = CBR_14400;		break;

	case 3:		dwBaud = CBR_19200;		break;

	case 4:		dwBaud = CBR_38400;		break;

	case 5:		dwBaud = CBR_56000;		break;

	case 6:		dwBaud = CBR_57600;		break;

	case 7:		dwBaud = CBR_115200;	break;
	}

	return dwBaud;
}

BYTE CStepMotorhandlerDlg::byIndexData(int xData)
{
	BYTE byData;
	switch (xData)
	{
	case 0:	byData = 5;			break;

	case 1:	byData = 6;			break;

	case 2:	byData = 7;			break;

	case 3:	byData = 8;			break;
	}
	return byData;
}

BYTE CStepMotorhandlerDlg::byIndexStop(int xStop)
{
	BYTE byStop;
	if (xStop == 0)
	{
		byStop = ONESTOPBIT;
	}
	else
	{
		byStop = TWOSTOPBITS;
	}
	return byStop;
}

BYTE CStepMotorhandlerDlg::byIndexParity(int xParity)
{
	BYTE byParity;
	switch (xParity)
	{
	case 0:	byParity = NOPARITY;	break;

	case 1:	byParity = ODDPARITY;	break;

	case 2:	byParity = EVENPARITY;	break;
	}

	return byParity;
}

void CStepMotorhandlerDlg::OnBnClickedOpenbtn()
{
	if (m_ComuPort.m_bConnected == FALSE)//포트가 닫혀 있을 경우에만 포트를 열기 위해
	{
		m_iSerialPort = ((CComboBox*)GetDlgItem(IDC_PortCOMBO))->GetCurSel();
		m_ComuPort.OpenPort(byIndexComPort(m_iSerialPort), byIndexBaud(m_iBaudRate), byIndexData(m_iDataBit), byIndexStop(m_iStopBit), byIndexParity(m_iParity));
	}
}


void CStepMotorhandlerDlg::OnBnClickedClosebtn()
{
	m_ComuPort.ClosePort();
}

DWORD CStepMotorhandlerDlg::send_data(unsigned char* data, int size)
{
	return m_ComuPort.WriteComm(data, size);
}

LRESULT CStepMotorhandlerDlg::OnCommunication(WPARAM wParam, LPARAM lParam)
{
	UpdateData(TRUE);//받는 데이터 타입을 알기 위해
	CString str = _T("");
	CString result;

	unsigned char* data = new unsigned char[1024];
	BYTE aByte; //데이터를 저장할 변수 
	int iSize = (m_ComuPort.m_QueueRead).GetSize(); //포트로 들어온 데이터 갯수
												 //SetCommState에 설정된 내용 때문에 거의 8개씩 들어옴
//	if (iSize != 0)//받은 갯수가 0이 아니면 화면에 들어온 갯수를 설정창에  출력
//	{
//		m_EditReceive.SetSel(0, 0);
//		m_EditReceive.ReplaceSel(size);
//	}
	for (int i = 0; i < iSize; i++)//들어온 갯수 만큼 데이터를 읽어 와 화면에 보여줌
	{
		(m_ComuPort.m_QueueRead).GetByte(&aByte);//큐에서 데이터 한개를 읽어옴
		data[i] = aByte;
		str.Format(_T("%02X "), data[i]);
		OutputDebugString(str);
	}
	OutputDebugString(_T("\r\n"));

	delete[]data;
	return 1;
}

unsigned short CStepMotorhandlerDlg::modbus_crc16(const unsigned char* data, size_t length)
{
	uint16_t crc = 0xFFFF;

	for (size_t pos = 0; pos < length; pos++) {
		crc ^= data[pos];

		for (int i = 0; i < 8; i++) {
			if (crc & 0x0001) {
				crc >>= 1;
				crc ^= 0xA001;
			}
			else {
				crc >>= 1;
			}
		}
	}
	unsigned char recon_CRC[2];
	recon_CRC[0] = crc >> 8;
	recon_CRC[1] = crc;

	crc = recon_CRC[1] << 8;
	crc += recon_CRC[0];
	return crc; // LSB가 먼저 (low byte first)
}



void CStepMotorhandlerDlg::OnBnClickedUseSerialBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x00;
	senddata[3] = 0x0F;
	senddata[4] = 0x00;
	senddata[5] = 0x01;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);


	send_data(senddata, 8);
}


void CStepMotorhandlerDlg::OnBnClickedNoSerialBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x00;
	senddata[3] = 0x0F;
	senddata[4] = 0x00;
	senddata[5] = 0x00;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);


	send_data(senddata, 8);
}


void CStepMotorhandlerDlg::OnBnClickedCwBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x00;
	senddata[4] = 0x00;
	senddata[5] = 0x00;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedCcwBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x00;
	senddata[4] = 0x00;
	senddata[5] = 0x01;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedStopBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x00;
	senddata[4] = 0x00;
	senddata[5] = 0x02;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}

void CStepMotorhandlerDlg::OnBnClickedSetLastingTurnBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x01;
	senddata[4] = 0x00;
	senddata[5] = 0x01;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedSetNormalTurnBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x01;
	senddata[4] = 0x00;
	senddata[5] = 0x00;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedTestBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x05;
	senddata[4] = 0x27;
	senddata[5] = 0x0F;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}


void CStepMotorhandlerDlg::OnBnClickedEmergencyStopBtn()
{
	unsigned char* senddata;
	senddata = new unsigned char[100];

	senddata[0] = 0x01;
	senddata[1] = 0x06;
	senddata[2] = 0x01;
	senddata[3] = 0x00;
	senddata[4] = 0x00;
	senddata[5] = 0x03;

	unsigned short CRC_code = modbus_crc16(senddata, 6);
	senddata[6] = CRC_code >> 8;
	senddata[7] = CRC_code;

	CString str;
	str.Format(_T("%02X\n"), CRC_code);
	OutputDebugString(str);

	send_data(senddata, 8);
	delete[]senddata;
}

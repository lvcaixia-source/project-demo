#include "system.h"
#include "app.h"
#include "AGVCcode.h"
#include "dev_symbol.h"
#include "meas.h"
#include "freq.h"
#include "watch.h"
//#include "time.h"

static volatile int Test_pfm_flag = 0;
static volatile int Test_pfmrefbh_flag = 0;
static volatile int Test_pfmagc_flag = 0;
static volatile int Test_pfm_hzcal = 0;
static volatile int Test_pfm_dttj = 0;

static volatile int gDbgLevel = 0;
#define DBG_PRINTF(fmt, ...) do { if(gDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

#if  1
static volatile int QgDbgLevel = 0;
#define QDBG_PRINTF(fmt, ...) do { if(QgDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)
#endif

//sri 
static volatile int SDbgLevel = 0;
#define SDBG_PRINTF(fmt, ...) do { if(SDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//mmsri
static volatile int MMSDbgLevel = 0;
#define MMSDBG_PRINTF(fmt, ...) do { if(MMSDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pcsri-对下
static volatile int PCSDbgLevel = 0;
#define PCSDBG_PRINTF(fmt, ...) do { if(PCSDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pcsnri
static volatile int PCSNDbgLevel = 0;
#define PCSNDBG_PRINTF(fmt, ...) do { if(PCSNDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

#if 1
//pcsprefri
static volatile int PCSPRefDbgLevel = 0;
#define PCSPRefDBG_PRINTF(fmt, ...) do { if(PCSPRefDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pcsqrefri
static volatile int PCSQRefDbgLevel = 0;
#define PCSQRefDBG_PRINTF(fmt, ...) do { if(PCSQRefDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)
#endif 

//pcsstrefri
static volatile int PCSSTRefDbgLevel = 0;
#define PCSSTRefDBG_PRINTF(fmt, ...) do { if(PCSSTRefDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//testri
static volatile int TestDbgLevel = 0;
#define TestDBG_PRINTF(fmt, ...) do { if(TestDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//tjri
static volatile int TjDbgLevel = 0;
#define TjDBG_PRINTF(fmt, ...) do { if(TjDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pfmri
static volatile int PfmDbgLevel = 0;
#define PfmDBG_PRINTF(fmt, ...) do { if(PfmDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pfmdzri
static volatile int PfmdzDbgLevel = 0;
#define PfmdzDBG_PRINTF(fmt, ...) do { if(PfmdzDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pfmrunri-对下
static volatile int PfmrunDbgLevel = 0;
#define PfmrunDBG_PRINTF(fmt, ...) do { if(PfmrunDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pfmxdri-对下
static volatile int PfmxdDbgLevel = 0;
#define PfmxdDBG_PRINTF(fmt, ...) do { if(PfmxdDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//glri-对下
static volatile int GlDbgLevel = 0;
#define GlBG_PRINTF(fmt, ...) do { if(GlDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//ftri-对下
static volatile int FtDbgLevel = 0;
#define FTBG_PRINTF(fmt, ...) do { if(FtDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pfm1ri-对下
static volatile int Pfm1DbgLevel = 0;
#define Pfm1DBG_PRINTF(fmt, ...) do { if(Pfm1DbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pfmtjri-对下-s
static volatile int PfmtjDbgLevel = 0;
#define PfmtjDBG_PRINTF(fmt, ...) do { if(PfmtjDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pfm1tjri-对下-ms
static volatile int Pfm1tjDbgLevel = 0;
#define Pfm1tjDBG_PRINTF(fmt, ...) do { if(Pfm1tjDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pfztjri-对下-ms(1/2次)
static volatile int PfztjDbgLevel = 0;
#define PfztjDBG_PRINTF(fmt, ...) do { if(PfztjDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)

//pfmdwri-对下
static volatile int pfmdwDbgLevel = 0;
#define pfmdwDBG_PRINTF(fmt, ...) do { if(pfmdwDbgLevel > 0) SYS_printf((fmt), ##__VA_ARGS__); } while(0)


static uint32_t gRtccCnt = 0;
#define SAMPLE_RATE		4000
#define MYABS(a) ((a) < 0 ? -(a) : (a))
#define MMS 0
#define ModbusTcp 0
#define IEC104 1 
#define Dvc 1  
#define Ref  1 
#define Prun 1 
#define PFMrun 0 
#define Pdistb 0 
#define Qrun 0
#define Qdistb 0
#define QYQcontrl 1 
#define Dvsc 0
#define ZJNew01 0
#define ZJNewPK2 1
#define ZJNewPK1 0
#define ZJNewPK0 0
#define ZJOM   1
#define Testsetdz 0
#define STEN 0
#define STNEN 1
#define MKREFDZ 0
#define MKREFGC 1
#define AGVCKW 0   
#define AGVCMW 1
#define CKREFDZ 0
#define CKREFGC 1
#define PMSCabDZ 0
#define PMSCabGC 1
#define PCSYXDZ 0
#define PCSCabDZ 0
#define PCSCabGC 1

#define P_DIR  0
#define P_DIR_FEN 1
#define Q_DIR 0
#define Q_DIR_FEN 1

#define PMU_EN 1
#define PMU_UNEN 0

#define PFMTEST 1 //第一个板卡normal不接入，第二个板卡接入测试
#define PFMUNTEST 0//第一个板卡normal接入，第二个板卡不接入测试
#define PStation 1 
#define UnPStation 0

#define PBessAll_SysDZ 1
#define PBessAll_DvcDZ 0
#define QBessAll_SysDZ 1
#define QBessAll_DvcDZ 0
#define EmsCom  1
#define EmsDz  1  
#define APP_CHECK_MASK (CHECK_WARN_MCU | CHECK_WARN_PHY | CHECK_WARN_RAM | CHECK_WARN_ROM | CHECK_WARN_FPGA | CHECK_WARN_RTDB | CHECK_WARN_AD)//告警序列

LOGFILE_HANDLE RunLogFile;
LOGFILE_HANDLE DispatchLogFile;

#define APP_VERSION 0x010001

enum ELampTpye {
	LAMP_RUN,
	LAMP_ALARM,
	LAMP_ACTION,
	LAMP_ERROR,
	LAMP_TEST,
	LAMP_Bake,
	LAMP_REMOTE,
	LAMP_LOCAL
};
/* 定义线路计算局部全局变量，这里定义两组线路（即两组电压电流） */
//
#define MAX_LINE_NUM 2
static LINE_INFO gLineInfoList[MAX_LINE_NUM];
static LINE_MEAS gLineMeasList[MAX_LINE_NUM];
//LINE_MEAS* meas;

static bool_t initBoard(void);
static bool_t initLogic(void);

static void measRtcc(RTCC_HANDLE rtcc);
static void taskUser(void* arg);
static bool_t testShell(int32_t argc, const char** argv);
//
static bool_t initBoard(void);
static bool_t initLogic(void);
static void ControlStrategyFunction(RTCC_HANDLE rtcc);
static void DataAcquisitionFunction(RTCC_HANDLE rtcc);
static void DispatchFunction(RTCC_HANDLE rtcc);
static void DataInteraction(RTCC_HANDLE rtcc);
static void taskUser(void* arg);

static void CtrlStInitialize(void);
static void DeviceDisOnoffFunction(void);
static void DeviceOnoffFunction(void);
static void SwitchFunction(void);
static void SysPOperationControlFunction(void);
static void SysPFMOperationControlFunctionMM(void);
static void PowerDistributionFunction(void);
static void AvcPowerDistributionFunction(void);
static void SysQOperationControlFunction(void);
static void OperationComparison(void);
static void OperationComparisonCtrl(void);
static void SystemPrintFunction(void);
//static void DispatchFunction(void);
static bool_t testShell(int32_t argc, const char** argv);

static void RunCodeTestTime(void);
static void testTimer(void);



static char gTextBuff[256];

//应用层入口
int app_main(void)
{
	do
	{
		/** Step1：创建一个设备 */
		if (!SYS_createDevice())
		{
			break;
		}

		/** Step2：配置设备 */
		if (!initBoard())
		{
			break;
		}

		/** Step3：初始化设备 */
		if (!SYS_initDevice())
		{
			break;
		}

		/** Step4：注册设备逻辑入口 */
		if (!initLogic())
		{
			break;
		}

		//注册调试入口，用于调试
		SYS_addShellHandler(testShell);

		/** Step5：设备运行 */
		SYS_runDevice();
	} while (0);

	//调用平台侧统一的出错管理
	SYS_runError();
	return 0;
}

static bool_t initBoard(void)
{
	const char* msg;
#ifdef _WIN32
	//Windows仿真直接加载指定文件
	if (!APP_loadConfig("devConfig.cfg", 1024 * 1024, 0))//if (!APP_loadConfig("devConfig.cfg", 256 * 1024, 0))
#else
	//装置从默认配置区加载配置
	if (!APP_loadConfig(NULL, 1024 * 1024, 0))//if (!APP_loadConfig(NULL, 256 * 1024, 0))
#endif
	{
		SYS_printf("Load config failed\n");
		return FALSE;
	}
	//检查代码符号表是否与配置一致，如果未使用数据对象标识则无需调用
	if (!APP_checkConfigSymbols(&msg))
	{
		SYS_printf("Check symbol failed, %s\n", msg);
		return FALSE;
	}
	//频率-BI测试需要
#if 1
	for (int i = 0; i < SYS_getBIChannelCount(); ++i)
	{
		SYS_enableBIChannelReport(i, TRUE);
	}
#endif
	//虚拟通道创建与配置

//1.创建频率录波虚拟通道
//SYS_newVAChannel("并网点A相频率", 500);
//SYS_newVAChannel("并网点B相频率", 500);
//SYS_newVAChannel("并网点C相频率", 500);
	SYS_newVAChannel("并网点总频率", 500);
	SYS_setRecordRate(1000);//目前是4k

	//2.设置频率录波通道配置
	//SYS_setVAChannelConfig(0, 0, 1, "Hz", 1, NULL);
	//SYS_setVAChannelConfig(1, 0, 1, "Hz", 1, NULL);
	//SYS_setVAChannelConfig(2, 0, 1, "Hz", 1, NULL);
	SYS_setVAChannelConfig(0, 0, 1, "Hz", 1, NULL);
	return TRUE;
}


bool_t initLogic(void)
{

	//注册状态检查任务（task），部分执行时间长或实时性需求不高的业务可以放到task中执行
	SYS_newTask("usrTask", 0, taskUser, NULL);

	//第一组电流电压计算通道序号初始化
	if (SYS_getAIChannelCount() >= 6)
	{
		gLineInfoList[0].Ia = 0;
		gLineInfoList[0].Ib = 1;
		gLineInfoList[0].Ic = 2;
		gLineInfoList[0].Ua = 3;
		gLineInfoList[0].Ub = 4;
		gLineInfoList[0].Uc = 5;
	}
	//第二组电流电压计算通道序号初始化
	if (SYS_getAIChannelCount() >= 12)
	{
		gLineInfoList[1].Ia = 6;
		gLineInfoList[1].Ib = 7;
		gLineInfoList[1].Ic = 8;
		gLineInfoList[1].Ua = 9;
		gLineInfoList[1].Ub = 10;
		gLineInfoList[1].Uc = 11;
	}
	//注册实时运算单元（RTCC），此处示例简单的测量逻辑，逻辑每周波（20ms）计算一次，一般用于执行实时计算
	{
		RTCC_HANDLE rtcc = SYS_newRtcc(SYS_getSampleRate() / 50, measRtcc);
		if (NULL != rtcc)
		{
			//RTCC创建后初始化线路计算
			if (SYS_getAIChannelCount() >= 6)
			{
				initRtccLineMeas(rtcc, gLineInfoList);
			}
			if (SYS_getAIChannelCount() >= 12)
			{
				initRtccLineMeas(rtcc, gLineInfoList + 1);
			}
		}
	}



	{
		HMI_MENU* root;
		HMI_MENU* menu;

		const char* name;
		HMI_WIDGET* frame = APP_createHmi("测试装置", 240, 160, 12);
		APP_buildHmiMainFrame(frame, 0);

		root = APP_createHmiMenu("运行数据", NULL);
		name = "AI通道";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiAIPage(name, APPHMI_AIPAGE_OPT_WAVE, menu);
		name = "BI通道";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiBIPage(name, 0, menu);
		name = "遥信遥测";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiSignalViewPage(name, APP_SIGNAL_YC, 0, menu);
		name = "遥控遥调";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiSignalViewPage(name, APP_SIGNAL_YT, 0, menu);

		root = APP_createHmiMenu("日志报告", NULL);
		name = "系统日志";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiLogPage(name, LOG_TYPE_SYSTEM, menu);
		name = "运行日志";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiLogPage(name, LOG_TYPE_RUN, menu);
		name = "用户日志";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiLogPage(name, LOG_TYPE_USER, menu);

		root = APP_createHmiMenu("设备参数", NULL);
		name = "用户定值";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiSettingEditPage(name, APP_SETTING_USER, 0, menu);
		name = "系统定值";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiSettingEditPage(name, APP_SETTING_SYSTEM, 0, menu);
		name = "网口1设置";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiNetworkPage(name, 0, APPHMI_NETWORKPAGE_OPT_PWD, menu);
		name = "网口2设置";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiNetworkPage(name, 1, 0, menu);
		name = "时间设置";
		menu = APP_createHmiMenu(name, root);
		APP_createHmiDateTimePage(name, APPHMI_DATETIMEPAGE_OPT_PWD, menu);

		root = APP_createHmiMenu("关于", NULL);
		APP_createHmiVersionPage("装置信息", 0, root);

		//设置无操作10秒返回
	//	HMI_setDefaultReturnTime(10);

		APP_setSoftwareVersion(0x010001, 0x1234, "AppTest");

		APP_startHmi(5);
	}

	RunLogFile = SYS_makeLogFile("Run", 0, 5120 * 1024, 0);//2-8M,设置了5
	DispatchLogFile = SYS_makeLogFile("Dispatch", 0, 0, 0);

	//在502端口上开启ModbusTcp服务
#if ModbusTcp
	APP_startModbusTcp(502, 1, 0);
#endif
	//在默认端口上启用IEC104服务
#if IEC104
	APP_startIec104();//APP_startIec104(0, 0, 0); //APP_startIec104(0, 1, 0);

	//启用Iec104客户端
	APP_startIec104Clients();
#endif
	//启用MMS
#if MMS
	APP_startMms();

#endif

	return TRUE;
}


//这里是实时运算元件的入口，平台保证按指定间隔准确周期执行，一般用于执行实时性较高的保护逻辑，由于优先级最高，要避免阻塞和耗时过多
static void measRtcc(RTCC_HANDLE rtcc)
{
	//在RTCC中调用计算接口，周期计算线路测量指标（本示例RTCC是每周波调用一次）
	if (SYS_getAIChannelCount() >= 6)
	{
		calcRtccLineMeas(rtcc, gLineInfoList + 0, gLineMeasList + 0);
	}
	if (SYS_getAIChannelCount() >= 12)
	{
		calcRtccLineMeas(rtcc, gLineInfoList + 1, gLineMeasList + 1);
	}
#if 0
	//F_ErrorDiff
	{
		static FREQ_RATE data = { 0 };
		float val = calcFreqRate(&data, gLineMeasList[0].F, 10);//10个周波数=200ms-5
		F_ErrorDiff = val;
		//DBG_PRINTF("Rate0: %fHz/s, fa=%f, f=%f, %f\n", val, gLineMeasList[0].Fua, gLineMeasList[0].F, Fsys_real);
	}
#endif
#if PFMUNTEST
	//F_ErrorDiff//第一个正常采集，第二个版本做测试，此时采集第二个
	{
		static FREQ_RATE data = { 0 };
		float val = calcFreqRate(&data, gLineMeasList[0].F, 10);//10个周波数=200ms-5
		F_ErrorDiff = val;
		//DBG_PRINTF("Rate0: %fHz/s, fa=%f, f=%f, %f\n", val, gLineMeasList[0].Fua, gLineMeasList[0].F, Fsys_real);
	}
#endif
#if PFMTEST
	//F_ErrorDiff//
	{
		static FREQ_RATE data = { 0 };
		float val = calcFreqRate(&data, gLineMeasList[1].F, 10);//10个周波数=200ms-5
		F_ErrorDiff = val;
		//DBG_PRINTF("Rate0: %fHz/s, fa=%f, f=%f, %f\n", val, gLineMeasList[0].Fua, gLineMeasList[0].F, Fsys_real);
	}
#endif

	//实际测试通道频率数据
	SYS_setVAValue(0, gLineMeasList[0].F);//F实际录波
	SYS_setVAValue(1, gLineMeasList[0].P);//P实际录波
	SYS_setVAValue(2, gLineMeasList[0].Q);//Q实际录波
	SYS_setVAValue(3, gLineMeasList[0].Uab);//Uab实际录波
	SYS_setVAValue(4, gLineMeasList[0].Ia);//Ia实际录波
	SYS_setVAValue(5, F_ErrorDiff);//频率变化率
	//频率测试数据
	FsysAcal= gLineMeasList[0].Fua;
	FsysBcal= gLineMeasList[0].Fub;
	FsysCcal= gLineMeasList[0].Fuc;
	//Fsyscal = gLineMeasList[0].F;

#if 1
	Psyscal = gLineMeasList[0].P;
	Qsyscal = gLineMeasList[0].Q;
#endif
#if 0
	Psyscal = gLineMeasList[1].P;
	Qsyscal = gLineMeasList[1].Q;
#endif

	//开普测试529
	SysBus_Grid = gLineMeasList[0].Uab;

	ControlStrategyFunction(rtcc);
	//调用APP库进行信号同步
	APP_syncSignalMap();

	if (isWatchRunning())
	{
		setWatchValue(0, gLineMeasList[0].F);
		setWatchValue(1, gLineMeasList[0].Fua);
		setWatchValue(2, gLineMeasList[0].Fub);
		setWatchValue(3, gLineMeasList[0].Fuc);
		setWatchValue(4, Pref_SemCal);
		setWatchValue(5, Fsyscal);
		
		triggerWatch();
	}
	gRtccCnt++;
}
static void ControlStrategyFunction(RTCC_HANDLE rtcc)//主功能调用程序 
{
	CtrlStInitialize();
	DataAcquisitionFunction(rtcc);
	PBessAll_Dvc = 0;//-24.2.27
	Q_equipt = 0;
	ControlP_En = 1;
	ControlQ_En = 1;
	for (int i = 0; i < numb; i++)
	{
		StartstopControlEn[i] = 0;
		Q_battery_list[i] = Q_battery[i];
		Q_equipt += Q_battery[i];
		QBessAll_Dvc = Q_equipt;
	    PBessAll_Dvc += P_battery[i];//	-24.2.27
		P_battery_list[i] = P_battery[i];
	}
	if (PBessAll_DvcOld != PBessAll_Dvc)
	{
		PBessAll_DvcOld = PBessAll_Dvc;
	}
	if (RunSSTRef != 0)
	{
		if ((AGCRunflag == 1) || (AVCRunflag == 1) || (DVSRunflag == 1) || (PFMRunflag == 1) || (PFCRunflag == 1) || (Ispe == 1))
		{
			if ((MstEn == 0) && (SubEn == 1))//子控
			{
#if STNEN
				DeviceDisOnoffFunction();
#endif
#if STEN
				DeviceOnoffFunction();
#endif
			}
			else
			{
				if ((MstEn == 1) && (SubEn == 0))// 主控
				{
					for (int i = 0; i < numb; i++)
					{
						result_pcs_list[i][0] = 1;
						result_pcs_list[i][1] = 1;
						result_pcs_list[i][2] = 1;
						result_pcs_list[i][3] = -9999;//初始化给-9999
						result_pcs_list[i][4] = -9999;//初始化给-9999
						ZJ_Print[33] = 2;//24.1.13
					}
				}
			}
		}
		if ((MstEn == 1) && (SubEn == 0))
		{
			SwitchFunction();
		}
		else
		{
			if ((MstEn == 0) && (SubEn == 1))
			{
				if (SC_Switch == 1)
				{
					ControlP_En = 1;
					ControlQ_En = 1;
					if (RunSSTRef == 1)
					{
						GooseCtrlFlag_S = 0;
						if (GooseCtrlFlag_O == 0)
						{
							for (int i = 1; i < SYS_getTxGooseCount(); i++)
							{
								SYS_disableTxGooseByIndex(i, FALSE);
							}
							GooseCtrlFlag_O = 1;
						}
					}
					else
					{
						GooseCtrlFlag_O = 0;
						if (GooseCtrlFlag_S == 0)
						{
							for (int i = 1; i < SYS_getTxGooseCount(); i++)
							{
								SYS_disableTxGooseByIndex(i, TRUE);
							}
							GooseCtrlFlag_S = 1;
						}
					}
				}
				else
				{
					ControlP_En = 0;
					ControlQ_En = 0;
					ZJ_Print[20] = 1;//24.2.6
					GooseCtrlFlag_O = 0;
					if (GooseCtrlFlag_S == 0)
					{
						for (int i = 1; i < SYS_getTxGooseCount(); i++)
						{
							SYS_disableTxGooseByIndex(i, TRUE);
						}
						GooseCtrlFlag_S = 1;
					}
				}
			}
		}

		if ((AGCRunflag == 1) || (PFMRunflag == 1) || (Ispe == 1))
		{
			SysPOperationControlFunction();
			if (SC_Statu == 0)
			{
				P_Agc_Ref=0;
			    Pref_SemCal =0;
				Pref_pcsinc=0;	//总指令返回值
				ZJ_Print[23] = 1;
			}
		}
		if ((AVCRunflag == 1) || (DVSRunflag == 1) || (PFCRunflag == 1))
		{
			SysQOperationControlFunction();
		}
		//SysQOperationControlFunction();
		SystemPrintFunction();
		DispatchFunction(rtcc);
		DataInteraction(rtcc);//数据交互
	}
	else
	{
		//启停断链路
		{
			GooseCtrlFlag_O = 0;
			if (GooseCtrlFlag_S == 0)
			{
				for (int i = 1; i < SYS_getTxGooseCount(); i++)
				{
					SYS_disableTxGooseByIndex(i, TRUE);
				}
				GooseCtrlFlag_S = 1;
			}
		}
		SystemPrintFunction();
		DataInteraction(rtcc);
	}

	APP_syncSignalMap();
}

//#ifndef SUPPORT_MMSIAS
//void iasGetStat(void *stat)
//{
//}
//int iasInit(char* cfg_file, void *cb_reg, void **cfg_map_out)
//{
//	return -1;
//}
//int iasRun(void* arg)
//{
//	return 0;
//}
//void mmsSetDebug(void)
//{
//}
//#endif


static void CtrlStInitialize(void)
{
	if (init_pd_start == 0)
	{
		numb = 0;
		Pref_BDZFirstflag = 0;
		PfincTest = 0;
		FsyscalTrueOld1=0;
		FsyscalTrueOld2=0;
		MMSCountSetCom = 0;
		MMSCountSet = 0;
		CdpFlag = 0;
		TransformerMaxT = 0;
		TranspowerS2 = 0;
		Pccpower_SysCalMax = 0;
		TransformerMaxCal = 0;
		power_need_allcal = 0;
		CdpFlag = 0;
		TCFEn = 0;
		TCPFEn = 0;
		TCNFEn = 0;
		DVSRunflag = 0;
		VrefVal = 0;
		Vsys_deathH = 0;
		Vsys_deathL = 0;
		KVac = 0;
		MMSReadRun = 0;
		GooseCtrlFlag_O=0;
		GooseCtrlFlag_S=0;
		RecEMSEn = 0;
		RecAGCEn = 0;
		DispTest = 0;
		CTRatio=0;
	    PTRatio=0;
		IncrStepFlag = 0;
		RedcStepFlag = 0;
		PowerStepRef = 0;
		DeltpErrTJ = 0;
		PowerStepEn=0;
		IncrStep =0;
		RedcStep = 0;
		SetCThreshold = 0;
		MstCThreshold=0;
		SubCThreshold=0;
		Pref_pcsincRef = 0;
		DecFlag = 0;
		DecFlagFX = 0;
		YCBDZ = 0;
		FdCountM=0;
		Operation_sectionM=0;
		DeltFM=0;
		DeltFCompM=0;
		PfincM=0;
		SocTj = 0;
		SocMax = 0;
		SocMin = 0;
		Pref_pcsPfmM=0;
		Fsys_realMM = 0;
		IspeF_Pmax=0;
		IspeF_Pmin=0;
		TestModeIncr = 0;
		TsetModeRedc = 0;
		TestModeIncrStep = 0;
		TsetModeRedcStep = 0;
	    TsetAFMM=0;
		RunSSTRef = 0;
		P_FirstRecRefFlag = 0;
		xflag = 0;
		ByCapFlag = 0;
		ByAvgFlag = 0;
		SF_En = 0;
		AbnmlFflag = 0;
		TransRatio = 0;
		TsetSysF = 0;
		P0True = 0;
		P0TrueRef = 0;
		P0Hmi = 0;
		P0setdam = 0;
		P_Agc_RefRm = 0;
		P_Agc_RefRmOld = 0;
		P_Agc_Pfm_OldFlag = 0;
		Lfds = 0;
		Ispe = 0;
		DeltFF = 0;
		Fsys_realOldR = 0;
		Fsys_deathH = 0;
		Fsys_deathL = 0;
		Lfds_deathH = 0;
		Lfds_deathL = 0;
		Lfds_fset = 0;
		Fsys_deathHT = 0;
		Fsys_deathLT = 0;
		P_Agc_RefRpfmflagsysf = 0;
		t = 0;
		Dtime = 0;
		P_Agc_Ref_Orig = 0;
		Q_Avc_Ref_Orig = 0;
		//IspeFsysDiff = 0;
		Lfdsfirstlow = 0;
		Lfdsfirsthigh = 0;
		SF_Cal = 0;
		SF_Count = 0;
		SysVQ_old = 0;
		SysBus_Grid_old = 0;
		SysQ_Grid_old = 0;
		Q_equipt = 0;
		SysBus_Grid = 0;
		SF_StatRec = 0;
		SF_EndRec = 0;
		SF_FirstFlag = 0;
		TjModeTime=0;
		TjModeCount=0;
		Pref_pcsinctjold = 0;
		TjModeFristFlag = 0;
		PrefTjFrist = 0;
		TjModeFristFlag = 0;
		TestMode = 0;
		TestModeTime = 0;
		TestModeCount = 0;
		TestModeRun = 0;
		Testchargemax = 0;
		Testdischargemax = 0;
		Pref_pcsincAgc = 0;
		P_Agc_RefRec = 0;
		P_Pfm_RefRec = 0;
		P_Pfm_Ref = 0;
		Pref_pcsAgc = 0;
		Pref_pcsPfm = 0;
		Pref_pcsPfmRecZero=0;
		Pfm5TjModeCount=0;
		Pref_BDZflag = 0;
		Pref_pcsUpObj=0;
		Pref_pcsDownObj=0;
		Pref_pcsUpDz=0;
		Pref_pcsDownDz=0;
		Pref_pcsPfmObjRec = 0;
		DeltPfmref = 0;
		PfmTjModeTime=0;
		Pfm1TjModeTime =0;
		Pfm2TjModeTime = 0;
		Pfm3TjModeTime = 0;
		PfmTjModeCount = 0;
		PfmTjModeTime1 = 0;
		PfmTjModeCount1 = 0;
		Pref_pcsPfmObj = 0;
		Pref_pcsPfmObjFZRec = 0;
		Pref_pcsPfmObjFZRecQ = 0;
		Pref_FRec = 0;
		PfmRefTarget = 0;
		PfmRefTargetN = 0;
		PsysDam = 0;
		Pref_pcsPfmObjMax = 0;
		Pref_pcsPfmObjOld = 0;
		Pref_pcsPfmObjMaxFlag = 0;
		Pref_pcsincPfm = 0;
		Pref_pcsIspe = 0;
		Pref_pcsincIspe = 0;
		Pref_AgcCal = 0;
		Pref_SemCal = 0;
		Pref_pcsCal = 0;
		Pref_pcs_OldRef = 0;
		Pref_pcs_OldRefRec = 0;
		Prefold_AgcCal = 0;
		DeltAgcCal_Ref = 0;
		Pref_SemCal = 0;
		DeltSemCal_Ref = 0;
		Prefold_SemCal = 0;
		Pref_pcsinc_OldRef = 0;
		Pref_pcsinc_OldRefRec = 0;
		QPowerStepEn =0;
		QIncrStep = 0;
		QRedcStep = 0;
		PAgcErr = 0;
		SysBus_GridDeth = 3;
		SysBus_GridDatm = 70;
		POverThold = 0;
		AgcErr = 0;
		SysQ_Grid = 0;
		PBessAll_Sys = 0;
		SysPF = 0;
		FTempEk = 0;//Deltf
		DeltFF = 0;
		FTempEkPre = 0;
		Fsys_realold = 0;
		F_ErrorDiff = 0;
		DeltPF = 0;
		IspeFsys_death = 0;
		IspeFPErr = 0;
		IspeTJ = 0;
		IspeFsysDiff = 0;
		IspePstation = 0;
		IspePstationCk = 0;
		IspePstationMet = 0;
		SFthreld = 0;
		AbfH = 0;
		AbfL = 0;
		//f
		Pref_pcsincf = 0;
		P_AgcF_OldRef = 0;
		Fsys_datm = 50.0;
		Fsys_real = 0;
		//Fsys_death = 0.03;
		//Fsys_Adjustrate = 0.05; 
		F_Pmax = 0;
		F_Pmin = 0;
		Fsys_death = 0;
		Fsys_Adjustrate = 0;
		Pfinc = 0;
		FdCount = 0;
		FdoutCount = 0;
		DeltF = 0;
		DeltFComp = 0;
		Pref_pcsOldRef = 0;
		Operation_section = 0;
		FP_PIEN = 0;
		FregEn = 0;
		FACPort = 0;
		FACPortExpect = 0;
		Pref_pcs = 0;
		Pref_pcsinc = 0;
		PFMRunOldRef = 0;
		ControlP_En = 0;
		ControlQ_En = 0;
		P_Agc_RefRpfm = 0;
		P_Agc_RefRpfmflag = 0;
		P_Agc_Ref = 0;
		P_Pfm_Ref = 0;
		P_Pfc_Ref = 0;
		DeltAgc_Ref = 0;
		DeltPfm_Ref = 0;
		P_Pfm_OldRef = 0;
		P_Agc_OldRef = 0;
		Prefold_pcsincf = 0;
		pd_heavy_err = 0;
		pd_err = 0;
		power_need_all = 0;
		power_need_allTJ = 0;
		//qpower_need_all = 0;
		P_battery_charge_max_all = 0;
		P_battery_charge_ref = 0;
		P_battery_discharge_max_all = 0;
		P_battery_discharge_ref = 0;
		P_battery_Online_ref = 0;
		//PPI
		PPI_pOutMax = 0;
		PPI_pOutMin = 0;
		PPI_tempKi = 0;
		PPI_tempKcor = 0;
		PPI_tempKp = 0;
		PPI_TempEk = 0;
		PPI_TempEkPre = 0;
		PPI_ErrorDiff = 0;
		PPI_ErrorInte = 0;
		PvoutputFlag = 0;
		Load_shed = 0;
		AGCRemoteSource = 0; 
		TransformerMax = 0;
		ErrorRate = 0;
		P_Load = 0;
		MstEn = 0;
		SubEn = 0;
		SubNunber = 0;
		AVCRunflag = 0;
		AGCRunflag = 0;
		PFMRunflag = 0;
		PFCRunflag = 0;
		AVCRemoteSource = 0;
		RemoteModeFlag = 0;
		LocalModeFlag = 0;
		V_Avc_Ref = 0;
		Q_Avc_Ref = 0;
		PF_Avc_Ref = 0;
		Q_Avc_OldRef = 0;
		V_Avc_OldRef = 0;
		PF_Avc_OldRef = 0;
		Qref_Old = 0;
		//pd_heavy_err = 0;
		pd_err = 0;
		qpower_need_all = 0;
		Q_battery_charge_max_all = 0;
		Q_battery_charge_ref = 0;
		Q_battery_discharge_max_all = 0;
		Q_battery_discharge_ref = 0;
		VErrorRate = 0;
		QErrorRate = 0;
		overvThreshold = 0;
		overpshootThreshold = 0;
		overqshootThreshold = 0;
		Kq_v = 0;
		PBessAll_DvcOld = 0;
		PPI_pOutMax = 0;
		PPI_pOutMin = 0;
		PPI_tempKi = 0;
		PPI_tempKcor = 0;
		PPI_tempKp = 0;
		PPI_TempEk = 0;
		PPI_TempEkPre = 0;
		PPI_ErrorDiff = 0;
		PPI_ErrorInte = 0;
		PvoutputFlag = 0;
		Qref_pcsinc = 0;
		Qref_pcsincAvc = 0;
		Qref_pcsincPfc = 0;
		Qref_pcsincDvs = 0;
		QPI_pOutMax = 0;
		QPI_pOutMin = 0;
		QPI_tempKi = 0;
		QPI_tempKcor = 0;
		QPI_tempKp = 0;
		QPI_TempEk = 0;
		QPI_TempEkPre = 0;
		QPI_ErrorDiff = 0;
		QPI_ErrorInte = 0;
		QvoutputFlag = 0;
		VPI_tempKi = 0;
		VPI_tempKcor = 0;
		VPI_tempKp = 0;
		VPI_pOutMin = 0;
		VPI_pOutMax = 0;
		VPI_TempEk = 0;
		VPI_TempEkPre = 0;
		VPI_ErrorDiff = 0;
		VPI_ErrorInte = 0;
		VdCountEn = 0;
		VdCount = 0;
		QBessAll_Dvc = 0;
		PBessAll_Dvc = 0;
		VPI_pOutMinSet = 0;
		VPI_pOutMaxSet = 0;

		PI_VLimitValue = 0;
		PI_QLimitValue = 0;
		PI_PLimitValue = 0;
		EqLossFactor = 0;
		pRatio = 0;
		ErrorRate = 0;
		ChargeTimemax = 0;
		DisChargeTimemax = 0;
		FsysAcal=0;
		FsysBcal=0;
		FsysCcal=0;
		FsyscalRun1=0;
		FsyscalRun2=0;
		FsyscalTrue = 0;
		FsyscalTrueOld1 = 0;
		FsyscalTrueOld2 = 0;
		Fsyscal = 0;
		Psyscal = 0;
		Qsyscal = 0;
		alarmsys = 0;
		VlotErr = 0;
		AvcErr = 0;
		V_Qmax = 0;
		V_Qmin = 0;
		TjModeFlagx = 0;
		TjModeFlagRun = 0;
		PfmuFMin=0;
		PfmuFMax=0;
		PfmuFRate = 0;
		PfmuAcc = 0;
		PfmuPMin=0;
		PfmuPMax=0;
		PfmuPRate = 0;
		PfmuPPRate = 0;
		P_Agc_RefPmu=0;
		Pref_SemCalPmu=0;
		Pref_pcsincPmu=0;
		FsysAcalPmu=0;
		FsysBcalPmu=0;
		FsysCcalPmu=0;
		FsyscalPmu=0;
		PBessAll_SysPmu = 0;
		PSet_PfmPt=0;
		PFM1s=0;
		PFM2s=0;
		PFM3s=0;
		PFM0s =0;
		PFM_96SetEn = 0;
		PFM_96SetH=0;
		PFM_96SetM=0;
		PFM1sMax = 0;
		PfmAsdc = 0;
		Bwsc = 0;
		DelayTime = 0;
		PfmTj1sModeCount=0;
		PfmTj1sModeDownCount=0;
		PfmTj1sModeUpCount=0;
		for (int i = 0; i < 128; i++)//for (int i = 0; i < numb; i++)
		{
			P_battery[i] = 0;
			Q_battery[i] = 0;
			PCSfaultsflag[i] = 0;
			BMSfaultsflag[i] = 0;
			StartstopControlEn[i] = 0;
			SOC[i] = 0;
			EqTotalCapacity[i] = 0;
			EqResidualCapacity[i] = 0;
			i_open_PCS_list[i] = 0;
			j_open_PCS_list[i] = 0;
			i_off_PCS_list[i] = 0;
			j_off_PCS_list[i] = 0;
			flag_wait_list[i] = 0;
			flag_close_list[i] = 0;
			pd_heavy_warning_list[i] = 0;
			P_battery_list[i] = 0;
			Q_battery_list[i] = 0;
			P_list[i] = P_battery[i];
			Q_list[i] = Q_battery[i];
			pd_list[i] = 0; //Pcount
			qd_list[i] = 0; //Qcount
			P_battery_charge_max_list[i] = 0;
			P_battery_discharge_max_list[i] = 0;
			Q_battery_charge_max_list[i] = 0;
			Q_battery_discharge_max_list[i] = 0;

			PcsTotalfaultsPrint[i] = 0;

			for (int j = 0; j < 5; j++)
			{
				PcsRunMode[i][j] = 0;
				BmsRunMode[i][j] = 0;
				PcsTotalfaults[i][j] = 0;
				BatTotalfaults[i][j] = 0;
				PcsRunStateByte[i][j] = 0;
			}

			for (int j = 0; j < 20; j++)
			{
				Pcsfaults[i][j] = 0;
				Batfaults[i][j] = 0;
			}

			for (int j = 0; j < 5; j++)
			{
				result_pcs_list[i][j] = 0;
				result_pcsold_list[i][j] = 0;
				PcsInforPrint[i][j] = 0;
			}
		}
		ZJ_Print[33] = 0;
		ZJ_Print[32] = 0;
		//printf
		AGCENPrint = 0;
		AVCENPrint = 0;
		PFMENPrint = 0;
		PFCENPrint = 0;
		IspePrint = 0;
		RemoteModePrint = 0;
		LocalModePrint = 0;
		P_Agc_RefPrint = 0;
		V_Avc_RefPrint = 0;
		Q_Avc_RefPrint = 0;
		P_Pfm_RefPrint = 0;

		Fsys_realPrint = 0;
		SysQ_GridPrint = 0;
		SysBus_GridPrint = 0;
		PBessAll_SysPrint = 0;
		Kq_vPrint = 0;
		Q_linefixedPrint = 0;
		QrefPrint = 0;
		P_battery_charge_max_allPrint = 0;
		P_battery_discharge_max_allPrint = 0;
		Q_battery_charge_max_allPrint = 0;
		Q_battery_discharge_max_allPrint = 0;
		FsyscalPrint = 0;
		SC_SwitchPrint = 2;//SC_SwitchPrint = 0;
		MstEnPrint = 0;
		SubEnPrint = 0;
		secs = 0;
		secsget = 0;
		SC_Switch = 0;
		SC_Statu = 0;
		SC_StatuFlag = 0;
		SC_StatuFlagPrint = 0;

		FPrint = 0;
		F_Statu = 0;
		FPrintDz = 0;
		F_StatuDz = 0;

		VPrint = 0;
		V_Statu = 0;
		VPrintDz = 0;
		V_StatuDz = 0;
		//SYS_enableLogFileShell(RunLogFile, TRUE);
	}
	init_pd_start = 1;
}

static void DataAcquisitionFunction(RTCC_HANDLE rtcc)
{
//	FsyscalTrue =  gLineMeasList[0].F;
#if PFMUNTEST
	FsyscalTrue = gLineMeasList[0].F;
	Fsyscal = FsyscalTrue;
#endif
#if PFMTEST
	FsyscalTrue = gLineMeasList[1].F;
	Fsyscal = FsyscalTrue;
#endif

#if 0
	if(MYABS(FsyscalTrue - FsyscalTrueOld1) <= 0.003)
	{
		Fsyscal = FsyscalTrue;
	}
	else
	{
		Fsyscal = FsyscalTrueOld1;
		if (MYABS(FsyscalTrue - FsyscalTrueOld1) <= 0.3)
		{
			FsyscalTrueOld1 = FsyscalTrue;
		}
		else
		{
			if (FsyscalTrueOld1 == 0)
			{
				FsyscalTrueOld1 = FsyscalTrue;
			}
		}
	}
#endif
#if 0
	if (Test_pfm_dttj != 0)
	{
		if ((MYABS(FsyscalTrue - FsyscalTrueOld1) <= 0.003) && (MYABS(FsyscalTrue - FsyscalTrueOld2) <= 0.003))
		{
			Fsyscal = FsyscalTrue;
		}
		FsyscalTrueOld2 = FsyscalTrueOld1;
		FsyscalTrueOld1 = FsyscalTrue;
	}
	else
	{
		Fsyscal = FsyscalTrue;
	}

	{
		static float lastFreq = 50;
		float frq = Fsyscal;
		float val = frq - lastFreq;
		if (val > 0.0015 || val < -0.0015)
		{
			SYS_DATE dt;
			lastFreq = frq;
			SYS_time2Date(SYS_getRtccSeconds(rtcc), &dt);
			PfmxdDBG_PRINTF("%02d:%02d:%02d.%03d Freq1=%g\n", dt.hour, dt.minute, dt.second, SYS_getRtccNanoSeconds(rtcc) / 1000000u, frq);
		}
	}
#if 0
	if (((Fsyscal <= 46.003) || (Fsyscal >= 53.997)))
	{
		Fsyscal = 50;
	}
#endif

#endif
#ifdef _WIN32
	MMSReadRun = 0;//MMS链接数目
#else
	MMSReadRun = APP_checkMms();
#endif
	//调度指令-EMS-TEST
	DispTest = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_DynaTestMode);
#if EmsDz
	//TestMode = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_TestMode);
	TestModeTime = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_TestModeTime);
	//TestModeTime = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_TestModeTime);
	Testchargemax = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Testchargemax);
	Testdischargemax = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Testdischargemax);
	P0Hmi = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_P0Hmi);
	P0setdam = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_P0setdam);
	TransRatio = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_TransRatio);
	CdpFlag = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_Cdp);//协控直采
	CTRatio = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_CTRatio);//CT变比
	PTRatio = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_PTRatio);//PT变比


	//P_Agc_Ref = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Dispatch_Pref);//获取有功调度指令        之前 =APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, Dispatch_Pref);//获取有功调度指令
	//V_Avc_Ref = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Dispatch_Vref);//获取电压调度指令
	//Q_Avc_Ref = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Dispatch_Qref);//获取无功调度指令
    //AGCRemoteSource = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Dispatch_Source);//调度指令来源 0风场 1网侧（非仅AGC）
	//Load_shed = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Dispatch_Load_shed);//精准切负荷指令
	//P_Pfm_Ref = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Dispatch_Pfmref);//快频指令
	RunSSTRef= APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_SST);//功能策略启停-定值测试
	//TsetSysF = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_TsetSysF);//测试频率-定值测试
	//*****************************一次调频测试性能23.22-实际关闭*********************************
	//Fsyscal = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_TsetSysF);//测试频率-定值测试-测试主备机控制用
	//*****************************一次调频测试性能23.22-实际关闭*********************************
#endif
	RecEMSEn = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_RecEMS);//接收EMS下发
	RecAGCEn = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_RecAGC);//接收主站AGC下发
	PowerStepEn = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_PowerStepEn);//功率阶跃控制
	IncrStep = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_IncrStep);//放电爬坡步长
	RedcStep = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_RedcStep);//放电退坡步长



	QPowerStepEn = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_QPowerStepEn);//有功功率阶跃控制
	QIncrStep = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_QIncrStep);//充电有功爬坡步长
	QRedcStep = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_QRedcStep);//充电有功退坡步长


	MstEn = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, MSTEN);//主控
	SubEn = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, SUBEN);//子控
	numb = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, NumberSum);//受控总数-2023.7.11
	SubNunber = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, SUBNumber);//子控序列号
	AGCRunflag = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, AGCEN);//AGC使能
	AVCRunflag = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, AVCEN);//AVC使能
	PFMRunflag = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, PFMEN);//PFM使能
	PFCRunflag = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, PFCMEN);//PFC使能
	DVSRunflag = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, DVSMEN);//DVS使能、动态调压

	SF_En = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_SlipFEN);//滑差控制使能
	AbnmlFflag =  APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_AbnmlFflag);//频率异常使能
	Lfds = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_Lfds);//大频差使能
	Ispe = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_Ispe);//惯量支撑使能

	RemoteModeFlag = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Remote);//远方使能
	LocalModeFlag = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Local);//就地使能
	ByCapFlag = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, BY_Cap);//按容量
	ByAvgFlag = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, BY_Avg);//均分
	MstCThreshold = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_MstCThreshold);//主控下发阈值
	SubCThreshold = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_SubCThreshold);//子控下发阈值
	VPI_tempKp = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_V_KP);//调节参数
	VPI_tempKi = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_V_KI);//调节参数
	VPI_tempKcor = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_V_KD);//调节参数
	PPI_tempKp = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_P_KP);//调节参数
	PPI_tempKi = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_P_KI);//调节参数
	PPI_tempKcor = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_P_KD);//调节参数
	QPI_tempKp = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Q_KP);//调节参数
	QPI_tempKi = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Q_KI);//调节参数
	QPI_tempKcor = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Q_KD);//调节参数
	TransformerMax = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Transformercap);//变压器容限
	EqLossFactor = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Losscoefficient);
	pRatio = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, ActP_prop);
	TCFEn = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_TCF);
	TCPFEn = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_TCPF);
	TCNFEn = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_TCNF);
	SC_Switch = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Switch_SC);
	POverThold = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_OverThold);//有功调节超调阈值
	AgcErr = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_AgcErr);//AGC考核阈值
	Fsys_death = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Fsys_death);//调频死区
	Fsys_Adjustrate = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Fsys_Adjustrate);//调差率
	Fsys_deathH = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Fsys_deathH);//一次调频死区上限
	Fsys_deathL = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Fsys_deathL);//一次调频死区下限
	Lfds_deathH = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Lfds_deathH);//大频差死区上限
	Lfds_deathL = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Lfds_deathL);//大频差死区下限
	Lfds_fset = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Lfds_fset);//大频差反向滞回定值

	IspeFsys_death = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_IspeFsys_death);//惯量支撑频率死区
	IspeFPErr = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_IspeFPErr);//惯量支撑有功误差率
	IspeTJ = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_IspeTJ);//惯量时间常数-二次调频出死区后压板功能定值
	IspeFsysDiff = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_IspeFsysDiff);//惯量频率变化率
	IspePstation = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_IspePstation);//惯量-整站额定有功-2023.8.22增加惯量支撑最大/最小
	IspePstationCk= APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_IspePstation);//整站额定
	SFthreld = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_SFthreld);//滑差闭锁值
	AbfH = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_AbfH);//频率异常上限值
	AbfL = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_AbfL);//频率异常下限值

	F_Pmax = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_FsysMax);//频率-有功最大限制、有功
	F_Pmin = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_FsysMin);//频率-有功最小限制、有功
	IspeF_Pmax = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_IspeF_Pmax);//惯量支撑频率-有功最大限制、有功
	IspeF_Pmin = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_IspeF_Pmin);//惯量支撑频率-有功最大限制、有功

	VrefVal = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_VrefVal);//电压基准值-改成了二次调频出死区的值

#if PMU_EN
	PfmuFMax = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Vsys_deathH);//电压死区上限-频率最大限值对应-20MA
	PfmuFMin = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Vsys_deathL);//电压死区下限-频率最小限值对应-4MA
	PfmuAcc= APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Vac);//电压调差系数-精度变化系数
	PfmuPMax = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_VsysMax);//电压最大限制-功率最大限值对应-20MA
	PfmuPMin = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_VsysMin);//电压最小限制-功率最小限值对应-4MA
#endif
#if PMU_UNEN
	Vsys_deathH = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Vsys_deathH);//电压死区上限
	Vsys_deathL = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Vsys_deathL);//电压死区下限
	KVac = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Vac);//电压调差系数
	VPI_pOutMaxSet = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_VsysMax);//电压最大限制
	VPI_pOutMinSet = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_VsysMin);//电压最小限制
#endif


	V_Qmax = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_QsysMax);//无功最大限制
	V_Qmin = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_QsysMin);//无功最小限制
	VlotErr = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_VltoErr);//电压偏差
	AvcErr = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_AvcErr);//无功偏差
	overvThreshold = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_VOverThold);//电压超调阈值
	overqshootThreshold = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_QOverThold);//无功超调阈值

	//pfmctl
	
	PSet_PfmPt=	APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_PfmPt);//性能调节-1
	PFM0s = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_PFM_1);//0.5
	PFM1s = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_PFM_2);//0.2
	PFM2s = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_PFM_3);//0.2
	PFM3s = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_PFM_4);//0.1

	PfmTjModeTime = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, PFM_SetTime);
	Pfm1TjModeTime = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, PFM_SetTime1);
	Pfm2TjModeTime = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, PFM_SetTime2);
	Pfm3TjModeTime = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, PFM_SetTime3);
	PFM_96SetEn = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_PFM_96SetEn);
	PFM1sMax= APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, USRSET120);
	PfmAsdc= APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, USRSET121);
	Bwsc= APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, USRSET129);
	DelayTime = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, USRSET130);

#if 1
		//soc
	SocTj = APP_getRtccSettingInt32(rtcc, APP_SETTING_USER, Set_SocPt);
	SocMax = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_SocMax);
	SocMin = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_SocMin);
#endif


	if (PFM_96SetEn != 0)
	{
		uint32_t sec96;
		uint32_t msec96;
		SYS_DATE date96;
		SYS_getTime(&sec96, &msec96, NULL);
		msec96 /= 1000000;
		SYS_time2Date(sec96, &date96);

		PFM_96SetH = date96.hour;
		PFM_96SetM=  date96.minute;
        
		if (PFM_96SetM <= 15)
		{
			IspePstationMet = APP_getRtccSettingFloat32(rtcc, APP_SETTING_SYSTEM, (SYSSET1+(PFM_96SetH)*4));
		}
		else
		{
			if ((PFM_96SetM > 15) && (PFM_96SetM <= 30))
			{
				IspePstationMet = APP_getRtccSettingFloat32(rtcc, APP_SETTING_SYSTEM, ((SYSSET1 + (PFM_96SetH) * 4)+1));
			}
			else if ((PFM_96SetM > 30) && (PFM_96SetM <= 45))
			{
				IspePstationMet = APP_getRtccSettingFloat32(rtcc, APP_SETTING_SYSTEM, ((SYSSET1 + (PFM_96SetH) * 4)+2));
			}
			else
			{
				IspePstationMet = APP_getRtccSettingFloat32(rtcc, APP_SETTING_SYSTEM, ((SYSSET1 + (PFM_96SetH) * 4) + 3));
			}

		}
		IspePstation = IspePstationMet * 0.1;

	}



	if ((MstEn == 1) && (SubEn == 0))//主控
	{
		
#if EmsCom
		//RunSSTRef= APP_getRtccSignalInt32(rtcc, APP_SIGNAL_YT, Dispatch_SSTRef);//功能策略启停调度-调度类
		TestMode = APP_getRtccSignalInt32(rtcc, APP_SIGNAL_YT, Dispatch_TestModeRef);
		TsetSysF = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_TsetSysFref);
		TestModeIncr= APP_getRtccSignalInt32(rtcc, APP_SIGNAL_YT, Dispatch_TestModeIncr);
		TsetModeRedc = APP_getRtccSignalInt32(rtcc, APP_SIGNAL_YT, Dispatch_TsetModeRedc);
		TestModeIncrStep = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_TestModeIncrStep);
		TsetModeRedcStep = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_TsetModeRedcStep);
		TsetAFMM= APP_getRtccSignalInt32(rtcc, APP_SIGNAL_YT, Dispatch_TsetAFMM);

#if MKREFDZ
		//P_Agc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Pref);     
		//Q_Avc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Qref);

		P_Agc_Ref = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Dispatch_Pref);
		Q_Avc_Ref = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Dispatch_Qref);

		V_Avc_Ref = -9999;// APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Vref);
		AGCRemoteSource = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Source);
		Load_shed = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Load_shed);
		P_Pfm_Ref = -9999; //APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Pfmref);
		P_Pfc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Pfcref);
#endif

#if MKREFGC
		if ((RecEMSEn == 1) && (RecAGCEn == 0))//if (RecEMSEn == 1)
		{
			P_Agc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Pref_EMS);
			V_Avc_Ref = -9999;
			Q_Avc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Qref_EMS);
			Load_shed = 0;
			P_Pfm_Ref = -9999;
		}
		else
		{
			if ((RecEMSEn == 0) && (RecAGCEn == 1))//if ((RecAGCEn == 1) || ((RecEMSEn == 1) && (RecAGCEn == 1)))
			{
#if  AGVCMW
				P_Agc_Ref_Orig = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Pref);
				if (P_Agc_Ref_Orig != -9999)
				{
					P_Agc_Ref = P_Agc_Ref_Orig * 1000;
				}
				else
				{
					P_Agc_Ref = -9999;
				}
				Q_Avc_Ref_Orig = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Qref);
				if (Q_Avc_Ref_Orig != -9999)
				{
					Q_Avc_Ref = Q_Avc_Ref_Orig * 1000;
				}
				else
				{
					Q_Avc_Ref = -9999;
				}
#endif
#if AGVCKW
				P_Agc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Pref);
				Q_Avc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Qref);
#endif
				V_Avc_Ref = -9999;
				Load_shed = 0;
				P_Pfm_Ref = -9999;
#if 0
				P_Agc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Pref);
				V_Avc_Ref = -9999;
				Q_Avc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Qref);
				Load_shed = 0;
				P_Pfm_Ref = -9999;
#endif
			}
		}
#endif

#endif 		
		//主备信息
		//本侧协控信息
#ifdef _WIN32
		CntlrInfo[0] = 0;//硬件故障 
#else
		CntlrInfo[0] = (0 != (SYS_getCheckWarned() & APP_CHECK_MASK));//硬件故障(不含IO含通讯故障)
		//CntlrInfo[0] = (0 != (SYS_getCheckWarned() & 0x01ff));//硬件故障(含IO)CntlrInfo[0] = (0 != (SYS_getCheckWarned() & 0x03ff))
		CntlrInfo[1] =  SYS_isTesting();//系统检修
#endif
		//CntlrInfo[1] = 0;//SYS_isTesting();//系统检修
		//CntlrInfo[1] = SYS_checkRxGooseByIndex(CHECK_GOOSE_LINKLOST);

		//对侧协控信息
		CntlrInfoOs[0] = SYS_getRtccMIValue(rtcc, OsScstatuYXMI);  //对侧主备状态                  
		CntlrInfoOs[1] = SYS_getRtccMIValue(rtcc, OsHwfatYXMI); //对侧硬件故障状态 
		CntlrInfoOs[2] = (SYS_getMIQuality(OsComfatYXMI) & SYS_DATAQ_INVALD); //对侧通讯故障                         
		CntlrInfoOs[3] = SYS_getRtccMIValue(rtcc, OsOverhaulYXMI);  //对侧检修状态    
	}
	else
	{
		if ((MstEn == 0) && (SubEn == 1))
		{
#if CKREFGC
			if ((RecEMSEn == 1)&&(RecAGCEn == 0))
			{
				P_Agc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Pref_EMS);
				V_Avc_Ref = -9999;
				Q_Avc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Qref_EMS);
				Load_shed = 0;
				P_Pfm_Ref = -9999;
			}
			else
			{
				if((RecEMSEn == 0)&& (RecAGCEn == 1))
				{
					P_Agc_Ref = SYS_getRtccMIValue(rtcc, Dispatch_PMS1PrefMI + ((SubNunber - 1) * 9));
					V_Avc_Ref = -9999;
					Q_Avc_Ref = SYS_getRtccMIValue(rtcc, Dispatch_PMS1QrefMI + ((SubNunber - 1) * 9));
					Load_shed = 0;
					P_Pfm_Ref = -9999;
				}
			}
#endif

#if CKREFDZ

			P_Agc_Ref = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Dispatch_Pref);
			Q_Avc_Ref = APP_getRtccSettingFloat32(rtcc, APP_SETTING_USER, Set_Dispatch_Qref);
		//	P_Agc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Pref);
			V_Avc_Ref = -9999;
		//	Q_Avc_Ref = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YT, Dispatch_Qref);
			Load_shed = 0;
			P_Pfm_Ref = -9999;
#endif
#if 0
			P_Agc_Ref = SYS_getRtccMIValue(rtcc, Dispatch_PMS1PrefMI + ((SubNunber - 1) * 9));
			V_Avc_Ref = -9999;
			Q_Avc_Ref = SYS_getRtccMIValue(rtcc, Dispatch_PMS1QrefMI + ((SubNunber - 1) * 9));
			Load_shed = 0;
			P_Pfm_Ref = -9999;
#endif
		}
	}

	if (CdpFlag == 1)
	{
		PBessAll_Sys = Psyscal * CTRatio * PTRatio;// APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, Station_P); 
		Fsys_real = Fsyscal;
		SysQ_Grid = Qsyscal * CTRatio * PTRatio; //APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, Station_Q); 
		SysBus_Grid = gLineMeasList[0].Uab * PTRatio;// APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, Station_V); 

		if (PBessAll_Sys > 0)
		{
			P_Load = PBessAll_Sys;
		}
		else
		{
			P_Load = 0;
		}
	}
	else
	{
		PBessAll_Sys = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, Station_P); 
		Fsys_real = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, Station_F);
		SysQ_Grid = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, Station_Q); 
		SysBus_Grid = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, Station_V); 
		if (PBessAll_Sys > 0)
		{
			P_Load = PBessAll_Sys;
		}
		else
		{
			P_Load = 0;
		}
	}
	if (TCFEn == 1)
	{
		if (TCNFEn != 0)
		{
			TransformerMaxT = TransformerMax * pRatio;
			TranspowerS2 = TransformerMaxT * TransformerMaxT - SysQ_Grid * SysQ_Grid;
			Pccpower_SysCalMax = SYS_sqrt(TranspowerS2);
			if (TransformerMaxT >= Pccpower_SysCalMax)
			{
				TransformerMaxCal = Pccpower_SysCalMax;
			}
			else
			{
				TransformerMaxCal = TransformerMaxT;
			}
		}
		if (TCPFEn != 0)
		{
			TransformerMaxCal = TransformerMax * pRatio;
		}
	}

	P_battery_charge_max_all = 0;
	P_battery_discharge_max_all = 0;
	Q_battery_charge_max_all = 0;
	Q_battery_discharge_max_all = 0;
	EqResidualCapacityall = 0;
	EqTotalCapacityall = 0;
	EqSocMearAll = 0;
	Totaldischarge = 0;
	Totalcharge = 0;
	alarmsys = 0;
	for (int i = 0; i < numb; i++)
	{
		PcsRunMode[i][3] = 0;
		PcsRunMode[i][4] = 0;
		PcsTotalfaults[i][0] = 0;
	}
	for (int i = 0; i < numb; i++)
	{
		if ((MstEn == 0) && (SubEn == 1))//子控
		{
			P_battery[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_P + (i * 10)); //PCS有功功率KW
			Q_battery[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_Q + (i * 10)); //PCS无功功率KW
#if PCSCabDZ
			P_battery_charge_max_list[i] = Testchargemax;
			P_battery_discharge_max_list[i] = Testdischargemax;

			Q_battery_charge_max_list[i] = Testchargemax;  
			Q_battery_discharge_max_list[i] = Testdischargemax; 
#endif

#if PCSCabGC
#if 0
			P_battery_charge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_Chargecab + (i * 10)); //最大充电能力
			P_battery_discharge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_Dischargecab + (i * 10)); //最大放电能力

			Q_battery_charge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_MaxIncreasableQ + (i * 10)); //最大可增无功
			Q_battery_discharge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_MaxDecreasableQ + (i * 10)); //最大可减无功
#endif
#if P_DIR
			P_battery_charge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_Chargecab + (i * 10)); //最大充电能力
			P_battery_discharge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_Dischargecab + (i * 10)); //最大放电能力
#endif
#if P_DIR_FEN
			P_battery_charge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_Chargecab + (i * 10)); //最大充电能力
			if (P_battery_charge_max_list[i] > 0)
			{
				P_battery_charge_max_list[i] = P_battery_charge_max_list[i] * (-1);
			}

			P_battery_discharge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_Dischargecab + (i * 10)); //最大放电能力
			if (P_battery_discharge_max_list[i] < 0)
			{
				P_battery_discharge_max_list[i] = P_battery_discharge_max_list[i] * (-1);
			}
#endif
#if Q_DIR
			Q_battery_charge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_MaxIncreasableQ + (i * 10));
			Q_battery_discharge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_MaxDecreasableQ + (i * 10));
#endif
#if Q_DIR_FEN
			Q_battery_charge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_MaxIncreasableQ + (i * 10)); 
			if (Q_battery_charge_max_list[i] > 0)
			{
				Q_battery_charge_max_list[i] = Q_battery_charge_max_list[i] * (-1);
			}

			Q_battery_discharge_max_list[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, PCS1_MaxDecreasableQ + (i * 10)); 
			if (Q_battery_discharge_max_list[i] < 0)
			{
				Q_battery_discharge_max_list[i] = Q_battery_discharge_max_list[i] * (-1);
			}

#endif

#endif 
			SOC[i] = APP_getRtccSignalFloat32(rtcc, APP_SIGNAL_YC, BMS1_SOC + (i * 10)); 

			//////具体数采遥信
			//PCS运行状态-遥测点位
			////PcsRunStateByte[i][0]=APP_getRtccSignalInt32(rtcc, APP_SIGNAL_YC, PCS1_Run + (i * 10));//并网运行状态字 0=停机 1=待机 2=充电 3=放电 4=故障 5=零功率状态
			////if (PcsRunStateByte[i][0] == 0)//停机
			////{
			////	PcsRunMode[i][3] = 1;
			////}
			////else
			////{
			////	if (PcsRunStateByte[i][0] == 4)//故障
			////	{
			////		PcsTotalfaults[i][0] = 1;
			////	}
			////	else                         //运行
			////	{
			////		PcsRunMode[i][4] = 1;
			////	}
			////}

			//遥信点位暂时未开放*********************23.9.24**************
			//遥信点位
			PcsRunMode[i][3] = APP_getRtccSignalInt32(rtcc, APP_SIGNAL_YC, PCS1_Stop + (i * 10));//状态停机
#if PCSYXDZ
			PcsRunMode[i][3] = 0;
#endif		
			PcsRunMode[i][4] = APP_getRtccSignalInt32(rtcc, APP_SIGNAL_YC, PCS1_Run + (i * 10));//并网运行
#if PCSYXDZ
			PcsRunMode[i][4] = 1;
#endif
			//PCS运行总故障
			PcsTotalfaults[i][0] = APP_getRtccSignalInt32(rtcc, APP_SIGNAL_YC, PCS1_Fault + (i * 10));
#if PCSYXDZ
			PcsTotalfaults[i][0] = 0;
#endif		
#if STEN
			//PCS站端保护-计算为0
			if (PcsTotalfaults[i][0] != 0)
			{
				P_battery_charge_max_list[i] = 0; 
				P_battery_discharge_max_list[i] = 0; 
				Q_battery_charge_max_list[i] = 0; 
				Q_battery_discharge_max_list[i] = 0; 
			}
#endif
#if STNEN
			if (SocTj != 0)
			{
				if (SOC[i] >= SocMax)
				{
					P_battery_charge_max_list[i] = 0; 
				}
				if (SOC[i] <= SocMin)
				{
					P_battery_discharge_max_list[i] = 0; 
				}
			}
			if ((PcsTotalfaults[i][0] != 0) || (PcsRunMode[i][3] != 0) || ((PcsRunMode[i][3] == 0) && (PcsRunMode[i][4] == 0)) || ((PcsRunMode[i][3] != 0) && (PcsRunMode[i][4] != 0)))
			{
				P_battery_charge_max_list[i] = 0; 
				P_battery_discharge_max_list[i] = 0; 
				Q_battery_charge_max_list[i] = 0; 
				Q_battery_discharge_max_list[i] = 0; 
			}
#endif
		}
		else
		{
			if ((MstEn == 1) && (SubEn == 0))//主控
			{
				P_battery[i] = SYS_getRtccMIValue(rtcc, PMS1_PMI + (i * 9));
				Q_battery[i] = SYS_getRtccMIValue(rtcc, PMS1_QMI + (i * 9)); 
			
//test
#if PMSCabDZ
				P_battery_charge_max_list[i] = Testchargemax;
				P_battery_discharge_max_list[i] = Testdischargemax;

				Q_battery_charge_max_list[i] = Testchargemax; 
				Q_battery_discharge_max_list[i] = Testdischargemax; 
#endif

#if PMSCabGC
				P_battery_charge_max_list[i] = SYS_getRtccMIValue(rtcc, PMS1_ChargecabMI + (i * 9)); 
				P_battery_discharge_max_list[i] = SYS_getRtccMIValue(rtcc, PMS1_DischargecabMI + (i * 9)); 

				Q_battery_charge_max_list[i] = SYS_getRtccMIValue(rtcc, PMS1_MaxIncreasableQMI + (i * 9));  
				Q_battery_discharge_max_list[i] = SYS_getRtccMIValue(rtcc, PMS1_MaxDecreasableQMI + (i * 9)); 

				SOC[i] = SYS_getRtccMIValue(rtcc, PMS1_SOCMI + (i * 9)); 
#endif
			}
		}

		P_battery_charge_max_all += P_battery_charge_max_list[i];
		P_battery_discharge_max_all += P_battery_discharge_max_list[i];
		Q_battery_charge_max_all += Q_battery_charge_max_list[i];
		Q_battery_discharge_max_all += Q_battery_discharge_max_list[i];
		EqSocMearAll += SOC[i];

	}

	//	//显示2
	//	//整站SOC
	EqSocMearAll = EqSocMearAll / numb;
	////显示3
	//Totaldischarge = EqResidualCapacityall;
	//Totalcharge = EqTotalCapacityall- EqResidualCapacityall;
	//ChargeTimemax = (Totalcharge / P_battery_charge_max_all) * 60;
	//DisChargeTimemax = (Totaldischarge / P_battery_discharge_max_all) * 60;



	SysV_Diff = SysBus_Grid - SysBus_Grid_old; //压差
	if ((SysBus_Grid_old == 0) || (SysQ_Grid_old == 0))
	{
		SysVQ_old = 0;
	}
	else
	{
		SysVQ_old = SysQ_Grid_old / SysBus_Grid_old; //前一时刻的vq系数
	}
	if ((SysBus_Grid == 0) || (SysQ_Grid == 0))
	{
		SysVQ = 0;
	}
	else
	{
		SysVQ = SysQ_Grid / SysBus_Grid; //当前时刻VQ系数
	}
	SysVQ_Diff = SysVQ - SysVQ_old; //VQ偏差

	if ((SysV_Diff == 0) || (SysVQ_Diff == 0))
	{
		K_imp = 0;
	}
	else
	{
		K_imp = SysV_Diff / SysVQ_Diff;
	}
	if (K_imp != 0)
	{
		Kq_v = 1 / K_imp;
	}
#if 0
	if (MYABS(SysBus_Grid - SysBus_Grid_old) >= 300)
	{
		SysBus_Grid_old = SysBus_Grid;
	}
	if (MYABS(SysQ_Grid - SysQ_Grid_old) >= 200)
	{
		SysQ_Grid_old = SysQ_Grid;
	}
#endif

}
static void DeviceDisOnoffFunction(void)
{
	for (int i = 0; i < numb; i++)
	{
		pd_heavy_err = 0;

		if (pd_heavy_err == 0)
		{
			result_pcs_list[i][0] = 1;
			result_pcs_list[i][2] = 1;
			result_pcs_list[i][3] = 0;
		}

	}
	for (int i = 0; i < numb; i++)
	{
		if (result_pcs_list[i][0] == 1)
		{
			if (PcsTotalfaults[i][0] != 0)
			{
				result_pcs_list[i][1] = 0;
				result_pcs_list[i][2] = 0;
				StartstopControlEn[i] = 1;
				ZJ_Printl[i][21] = 1;
			}
			else
			{
				result_pcs_list[i][1] = 1;
				result_pcs_list[i][2] = 1;
				result_pcs_list[i][3] = 0;
			}

		}

		if ((result_pcs_list[i][0] == 1) && (result_pcs_list[i][1] == 1))
		{
			if ((PcsRunMode[i][3] == 1) || ((PcsRunMode[i][3] == 0) && (PcsRunMode[i][4] == 0)) || ((PcsRunMode[i][3] != 0) && (PcsRunMode[i][4] != 0)))
			{
				StartstopControlEn[i] = 1;
				ZJ_Printl[i][21] = 2;
			}
			else
			{
				i_open_PCS_list[i] = 0;
				j_open_PCS_list[i] = 0;
				result_pcs_list[i][3] = -9999;
				ZJ_Print[33] = 1;//24.1.13
				ZJ_Printl[i][21] = 3;
			}
		}

	}
}

static void DeviceOnoffFunction(void)
{
	for (int i = 0; i < numb; i++)
	{
		pd_heavy_err = 0;

		if (pd_heavy_err == 0)
		{
			result_pcs_list[i][0] = 1;
			result_pcs_list[i][2] = 1;
			result_pcs_list[i][3] = 0;
		}

	}
	for (int i = 0; i < numb; i++)
	{
		if (result_pcs_list[i][0] == 1)
		{
			if (PcsTotalfaults[i][0] != 0)
			{
				result_pcs_list[i][1] = 0;
				result_pcs_list[i][2] = 0;
				if (PcsRunMode[i][3] == 0)
				{
					if ((i_off_PCS_list[i] < 25) && (j_off_PCS_list[i] == 1))
					{
						i_off_PCS_list[i]++;
						result_pcs_list[i][3] = -9999;
					}
					else
					{
						i_off_PCS_list[i] = 0;
						j_off_PCS_list[i] = 1;
						result_pcs_list[i][3] = -8888;
					}
					StartstopControlEn[i] = 1;
					ZJ_Printl[i][21] = 3;
				}
				else
				{
					i_off_PCS_list[i] = 0;
					j_off_PCS_list[i] = 0;
					result_pcs_list[i][2] = 0;
					result_pcs_list[i][3] = -9999;
				}
			}
			else
			{
				result_pcs_list[i][1] = 1;
				result_pcs_list[i][2] = 1;
				result_pcs_list[i][3] = 0;
			}

		}

		if ((result_pcs_list[i][0] == 1) && (result_pcs_list[i][1] == 1))
		{
			if (PcsRunMode[i][3] == 1)
			{
				if ((i_open_PCS_list[i] < 25) && (j_open_PCS_list[i] == 1))
				{
					i_open_PCS_list[i]++;
					result_pcs_list[i][3] = -9999;
				}
				else
				{
					i_open_PCS_list[i] = 0;
					j_open_PCS_list[i] = 1;
					result_pcs_list[i][3] = -7777;
				}
				StartstopControlEn[i] = 1;
				ZJ_Printl[i][21] = 4;
			}
			else
			{
				i_open_PCS_list[i] = 0;
				j_open_PCS_list[i] = 0;
				result_pcs_list[i][3] = -9999;
			}
		}

	}

}

static void SwitchFunction(void)
{
	if (TestMode == 1)
	{
		
#if Testsetdz
		TestModeTime = 3;
	//	if ((TestModeCount) * 1 >= TestModeTime)
#endif
		if ((TestModeCount) * 0.02>= TestModeTime)//if ((TestModeCount) * 2 >= TestModeTime)//if ((TestModeCount) * 0.02 >= TestModeTime)
		{
			TestModeCount = (TestModeTime / 0.02) + 1;
			//TestModeCount = TestModeTime;
			TestModeRun = 1;
			TestModeRunFlag = 0;
		}
		else
		{
			TestModeRun = 1;
			//Fsyscal = TsetSysF;
			Fsys_real=TsetSysF;
			TestModeCount++;
			TestModeRunFlag = 1;
		}
	}
	else
	{
		TestModeRun = 1;
		TestModeCount = 0;
		TestModeRunFlag = 0;
	}
	if (TestModeRunFlag == 1)
	{
		if (TestModeIncr == 1)
		{
			Fsys_real -= TestModeIncrStep;
		}
		else
		{
			if (TsetModeRedc == 1)
			{
				Fsys_real += TsetModeRedcStep;
			}
		}
		if (TsetAFMM == 1)
		{
			if (Fsys_realMM == 0)
			{
				Fsys_realMM = 49.7;
			}
			else
			{
				if (Fsys_realMM <= 50.3)
				{
					Fsys_realMM += 0.00005;
				}
				else
				{
					Fsys_realMM = 50.3;
				}
			}
			SysPFMOperationControlFunctionMM();
#if 0
			SYS_printf("TestModeIncr=%d,TsetModeRedc = %d,TestModeCount = %d\n", TestModeIncr, TsetModeRedc,TestModeCount);
			SYS_printf("Fsys_realMM=%f,Pref_pcsPfmM=%f\n", Fsys_realMM, Pref_pcsPfmM);
#endif
		}
	}

	if (TestModeRun != 0)
	{
       
#if 1
		if ((CntlrInfo[0] == 1) || (CntlrInfo[1] == 1))
		{
			ControlP_En = 0;
			ControlQ_En = 0;
			SC_Statu = 0;
			SC_StatuFlag = 1;
			if ((CntlrInfo[1] == 1) && (CntlrInfo[0] == 0))
			{
				if ((CntlrInfoOs[0] == 1) && (CntlrInfoOs[2] == 1))
				{
					ControlP_En = 1;
					ControlQ_En = 1;
					SC_Statu = 1;
					SC_StatuFlag = 2;
				}
			}
	}
		else 
		{
			if (CntlrInfoOs[0] == 0)
			{
				if (SC_Statu == 0)
				{
					if (SC_Switch == 1)
					{
						ControlP_En = 1;
						ControlQ_En = 1;
						SC_Statu = 1;
						SC_StatuFlag = 3;
					}
					else
					{
						if ((CntlrInfoOs[1] == 1) || (CntlrInfoOs[2] == 1) || (CntlrInfoOs[3] == 1))
						{
							ControlP_En = 1;
							ControlQ_En = 1;
							SC_Statu = 1;
							SC_StatuFlag = 4;
						}
						else
						{
							ControlP_En = 0;
							ControlQ_En = 0;
							SC_Statu = 0;
							SC_StatuFlag = 5;
						}

					}
				}
				else
				{
					
					if ((SC_Switch == 1) || ((SC_Switch == 0) && ((CntlrInfoOs[1] == 1) || (CntlrInfoOs[2] == 1) || (CntlrInfoOs[3] == 1))))
					{
						ControlP_En = 1;
						ControlQ_En = 1;
						SC_Statu = 1;
					}
					else 
					{
						ControlP_En = 0;
						ControlQ_En = 0;
						SC_Statu = 0;
					}
				}
			}
			else
			{
				if (CntlrInfoOs[2] == 0)
				{
					ControlP_En = 0;
					ControlQ_En = 0;
					SC_Statu = 0;
					SC_StatuFlag = 6;
				}
				else          
				{
					ControlP_En = 1;
					ControlQ_En = 1;
					SC_Statu = 1;
					SC_StatuFlag = 7;
				}
			}
		}
#endif

#if Dvc
		if (SC_Statu == 0)
		{
			GooseCtrlFlag_O = 0;
			if (GooseCtrlFlag_S == 0)
			{
				for (int i = 1; i < SYS_getTxGooseCount(); i++)
				{
					SYS_disableTxGooseByIndex(i, TRUE);
				}
				GooseCtrlFlag_S = 1;
			}

		}
		else
		{
			if (RunSSTRef == 1)
			{
				GooseCtrlFlag_S = 0;
				if (GooseCtrlFlag_O == 0)
				{
					for (int i = 1; i < SYS_getTxGooseCount(); i++)
					{
						SYS_disableTxGooseByIndex(i, FALSE);
					}
					GooseCtrlFlag_O = 1;
				}
			}
			else
			{
				GooseCtrlFlag_O = 0;
				if (GooseCtrlFlag_S == 0)
				{
					for (int i = 1; i < SYS_getTxGooseCount(); i++)
					{
						SYS_disableTxGooseByIndex(i, TRUE);
					}
					GooseCtrlFlag_S = 1;
				}
			}
		}
#if 0
		if (SC_Statu == 0)
		{
			GooseCtrlFlag_O = 0;
			if (GooseCtrlFlag_S == 0)
			{
				for (int i = 1; i < SYS_getTxGooseCount(); i++)
				{
					SYS_disableTxGooseByIndex(i, TRUE);
				}
				GooseCtrlFlag_S = 1;
			}
			
		}
		else
		{
			GooseCtrlFlag_S = 0;
			if (GooseCtrlFlag_O == 0)
			{
				for (int i = 1; i < SYS_getTxGooseCount(); i++)
				{
					SYS_disableTxGooseByIndex(i, FALSE);
				}
				GooseCtrlFlag_O = 1;
			}
		}
#endif
#endif
	}
	else
	{
		ControlP_En = 0;
		ControlQ_En = 0;
		ZJ_Print[20] = 7;
	}
}

#if ZJOM
static void SysPFMOperationControlFunctionMM(void)
{
	DeltFM = Fsys_realMM - Fsys_datm;
	DeltFCompM= MYABS(DeltFM);
	if ((Fsys_realMM <= (Fsys_datm - Fsys_deathL)) || (Fsys_realMM >= (Fsys_datm + Fsys_deathH)))
	{
		if (++FdCountM > 0)
		{
			FdCountM = 0;
			if (Fsys_realMM <= AbfL)
			{
				if (AbnmlFflag != 0)
				{
					Operation_sectionM = 0;
				}
				else
				{
					Operation_sectionM = 1;
				}
			}
			else if (((Fsys_realMM > AbfL) && (Fsys_realMM <= (Fsys_datm - Fsys_deathL))) || ((Fsys_realMM >= (Fsys_datm + Fsys_deathH)) && (Fsys_realMM < AbfH)))//else if (((Fsys_real >Lfds_deathL) && (Fsys_real <= 49.97)) || ((Fsys_real >= 50.03) && (Fsys_real < Lfds_deathH)))//浙江电科院49.8-50.2：一次调频正常运行区间
			{
				Operation_sectionM = 1;
			}
			else if (Fsys_realMM >= AbfH)
			{
				if (AbnmlFflag != 0)
				{
					Operation_sectionM = 0;
				}
				else
				{
					Operation_sectionM = 1;
				}
			}
			else
			{
				;
			}
		}
		switch (Operation_sectionM)
		{
		case 0:
			if (AbnmlFflag != 0)
			{
				PfincM = 0;
				Pref_pcsPfmM = PfincM;
			}
			break;
		case 1:
			    if (Fsys_realMM <= (Fsys_datm - Fsys_deathL))
				{
					PfincM = (P_battery_discharge_max_all * ((-1) * DeltFM - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);
					Pref_pcsPfmM = PfincM;
				}
				if (Fsys_realMM >= (Fsys_datm + Fsys_deathH))
				{
					PfincM = (P_battery_charge_max_all * (DeltFM - Fsys_deathH)) / (Fsys_datm * Fsys_Adjustrate);
					Pref_pcsPfmM = PfincM;
				}
			break;
		default:
			PfincM = 0;
			Pref_pcsPfmM = 0;
			break;
		}
	}
	else
	{
		PfincM = 0;
		Pref_pcsPfmM = PfincM;
	}
}
#endif
static void SysPOperationControlFunction(void)
{
	Pref_pcs = 0;
	Pref_pcsinc = 0;
	PI_PLimitValue = 0;
	overpshootThreshold = POverThold;
	ErrorRate = AgcErr;
	PPI_EN = 0;
	PACPI_En = 0;
	PACPortOut = 0;
	PACPortExpect = 0;
	PACPort = 0;
	if (AGCRunflag == 1)
	{
#if ZJNewPK1 
		if (((Ispe == 1) && ((Fsys_real <= (Fsys_datm - IspeFsys_death)) && (Fsys_real >= (Fsys_datm + IspeFsys_death)))) ||
			((PFMRunflag == 1) && ((Fsys_real <= (Fsys_datm - Fsys_deathL)) || (Fsys_real >= (Fsys_datm + Fsys_deathH)))))
		{
			P_Agc_RefRpfmflagsysf = 1;//进入动作区
		}
		else
		{
			P_Agc_RefRpfmflagsysf = 0;
			P_Agc_RefRpfmflag = 0;
		}
#endif
#if ZJNewPK2
		if (((Ispe == 1) && ((Fsys_real <= (Fsys_datm - IspeFsys_death)) && (Fsys_real >= (Fsys_datm + IspeFsys_death)))) ||
			((PFMRunflag == 1) && ((Fsys_real <= (Fsys_datm - Fsys_deathL)) || (Fsys_real >= (Fsys_datm + Fsys_deathH)))))
		{
			P_Agc_RefRpfmflagsysf = 1;
			P_Agc_RefRpfmflag = 1;
		}
		else
		{
			P_Agc_RefRpfmflagsysf = 0;
			P_Agc_RefRpfmflag = 0;
		}
#endif
		if ((RemoteModeFlag == 1) && (LocalModeFlag == 0)) 
		{
			////if (P_Agc_Ref != -9999) 
			////{
			////	Pref_pcsinc = P_Agc_Ref;
			////	PPI_EN = 0;//PPI_EN = 1;
			////	
			////}
			////else
			////{
			////	ControlP_En = 0;
			////}
			if ((P_Agc_Ref == -9999) && (P_Pfm_Ref == -9999))
			{
				ControlP_En = 0;
			}
			else
			{
				if ((P_Agc_Ref != -9999) && (P_Pfm_Ref != -9999))
				{
					if (P_Agc_OldRef != P_Agc_Ref)
					{
						DeltAgc_Ref = P_Agc_Ref - P_Agc_OldRef;
						P_Agc_OldRef = P_Agc_Ref;
					}
					else
					{
						DeltAgc_Ref = 0;
					}
					if (P_Pfm_OldRef != P_Pfm_Ref)
					{
						DeltPfm_Ref = P_Pfm_Ref - P_Pfm_OldRef;
						P_Pfm_OldRef = P_Pfm_Ref;
					}
					else
					{
						DeltPfm_Ref = 0;
					}
					if (((DeltAgc_Ref >= 0) && (DeltPfm_Ref >= 0)) || ((DeltAgc_Ref <= 0) && (DeltPfm_Ref <= 0)))//if (((DeltAgc_Ref >= 0) && (DeltPfm_Ref >= 0)) || ((DeltAgc_Ref < 0) && (DeltPfm_Ref <0)))
					{
						Pref_pcsincAgc = P_Agc_Ref + P_Pfm_Ref;
						P_Agc_RefRec = P_Agc_Ref;
						P_Pfm_RefRec = P_Pfm_Ref;
					}
					else
					{
						Pref_pcsincAgc = P_Agc_RefRec + P_Pfm_Ref;
					}
				}
				else
				{
					if (P_Pfm_Ref != -9999)
					{
						Pref_pcsincAgc = P_Pfm_Ref;
						if (P_Pfm_OldRef != P_Pfm_Ref)
						{
							P_Pfm_OldRef = P_Pfm_Ref;
						}
					}
					else
					{
						Pref_pcsincAgc = P_Agc_Ref;
						if (P_Agc_OldRef != P_Agc_Ref)
						{
							P_Agc_OldRef = P_Agc_Ref;
						}
					}

				}
				PPI_EN = 0;
			}
		}
		else if ((RemoteModeFlag == 0) && (LocalModeFlag == 1))
		{
			if (P_Agc_Ref != -9999) 
			{
				//Pref_pcsinc = 0;
				if (P_Agc_OldRef != P_Agc_Ref)
				{
					Pref_pcsincAgc = P_Agc_Ref;
					Pref_pcsAgc = P_Agc_Ref;
					P_Agc_OldRef = P_Agc_Ref;
					PPI_EN = 0;
#if ZJNewPK1
					if (P_Agc_RefRpfmflagsysf != 0)
					{
						P_Agc_RefRpfmflag = 1;
					}
#endif
				}
				else
				{
					Pref_pcsAgc = P_Agc_Ref;
					PPI_EN = 1;
				}

			}
		}
		else
		{
			ControlP_En = 0;
			P_Agc_RefRpfmflag = 0;
		}
	}

	if (PFMRunflag == 1)
	{
#if 0
#ifdef _WIN32
		P_battery_charge_max_all = -180000;
		P_battery_discharge_max_all = 180000;
#endif
#endif
#if 0		
		if (0 != Test_pfm_flag)
		{
			P_battery_charge_max_all = -200000;
			P_battery_discharge_max_all = 200000;
			//Fsys_real = 50.1;//test
		}
#endif
		DeltF = Fsys_real - Fsys_datm;
		DeltFComp = MYABS(DeltF);

		if (PSet_PfmPt != 0)
		{
			if ((Fsys_real <= (Fsys_datm - Fsys_deathL)) || (Fsys_real >= (Fsys_datm + Fsys_deathH)))
			{
				if (Pref_BDZflag == 1)
				{
					if (Fsys_real <= (Fsys_datm - Fsys_deathL))
					{
						if (Pref_pcsDownObj == 0)
						{
							Pref_pcsDownObj = 1;
						}
						Pref_pcsUpObj = 0;
					}
					if (Fsys_real >= (Fsys_datm + Fsys_deathH))
					{
						if (Pref_pcsUpObj == 0)
						{
							Pref_pcsUpObj = 1;
						}
						Pref_pcsDownObj = 0;
					}
				}
				else
				{
					if (Pref_BDZFirstflag == 0)
					{
#if 0
						if (Fsys_real <= (Fsys_datm - Fsys_deathL))
						{
							if (Pref_pcsDownObj == 0)
							{
								Pref_pcsDownObj = 1;
							}
							Pref_pcsUpObj = 0;
						}
						if (Fsys_real >= (Fsys_datm + Fsys_deathH))
						{
							if (Pref_pcsUpObj == 0)
							{
								Pref_pcsUpObj = 1;
							}
							Pref_pcsDownObj = 0;
						}
#endif
#if 1
						if ((Fsys_real >= AbfL) && (Fsys_real <= AbfH))
						{
							if (Fsys_real <= (Fsys_datm - Fsys_deathL))
							{
								if (Pref_pcsDownObj == 0)
								{
									Pref_pcsDownObj = 1;
								}
								Pref_pcsUpObj = 0;
							}
							if (Fsys_real >= (Fsys_datm + Fsys_deathH))
							{
								if (Pref_pcsUpObj == 0)
								{
									Pref_pcsUpObj = 1;
								}
								Pref_pcsDownObj = 0;
							}
							Pref_BDZFirstflag = 1;
						}
#endif
						
					}
				}
				Pref_BDZflag = 0;

			}
			else
			{
				Pref_pcsUpObj = 0;
				Pref_pcsDownObj = 0;
				Pref_BDZflag = 1;
			}
			if ((Fsys_real <= (Fsys_datm - Fsys_deathL)) || (Fsys_real >= (Fsys_datm + Fsys_deathH)))//if ((Fsys_real <= (Fsys_datm - Fsys_death)) || (Fsys_real >= (Fsys_datm + Fsys_death)))//if (DeltFComp> Fsys_death)
			{
				if (++FdCount > 0)
				{
					FdCount = 0;
					FregEn = 1;
					if (Fsys_real <= AbfL)
					{
						Operation_section = 0;
					}
					else if ((Fsys_real > AbfL) && (Fsys_real <= Lfds_deathL))//else if ((Fsys_real > 45) && (Fsys_real <= 49.8))
					{
						if (Lfds == 1)
						{
							Lfdsfirstlow = 1;
							Lfdsfirsthigh = 0;
							Operation_section = 1;
						}
						else
						{
							Operation_section = 2;
						}

					}
					else if (((Fsys_real > Lfds_deathL) && (Fsys_real <= (Fsys_datm - Fsys_deathL))) || ((Fsys_real >= (Fsys_datm + Fsys_deathH)) && (Fsys_real < Lfds_deathH)))//else if (((Fsys_real >Lfds_deathL) && (Fsys_real <= 49.97)) || ((Fsys_real >= 50.03) && (Fsys_real < Lfds_deathH)))//浙江电科院49.8-50.2：一次调频正常运行区间
					{
						if (Lfds == 1)
						{
							if (Lfdsfirstlow == 1)
							{
								if (Lfds_deathL - Fsys_real < Lfds_fset)//if (49.8 - Fsys_real < 0.01)
								{
									Operation_section = 1;
									if (Fsys_real - Lfds_deathL >= Lfds_fset)
									{
										Lfdsfirstlow = 0;
										Operation_section = 2;
									}
								}
								else
								{
									Lfdsfirstlow = 0;
									Operation_section = 2;
								}
							}
							else
							{
								Operation_section = 2;
							}
							if (Lfdsfirsthigh == 1)
							{
								if (Lfds_deathH - Fsys_real < Lfds_fset)
								{
									Operation_section = 3;
								}
								else
								{
									Lfdsfirsthigh = 0;
									Operation_section = 2;
								}
							}
						}
						else
						{
							Operation_section = 2;
						}
					}
					else if ((Fsys_real >= Lfds_deathH) && (Fsys_real < AbfH))
					{
						if (Lfds == 1)
						{
							Lfdsfirstlow = 0;
							Lfdsfirsthigh = 1;
							Operation_section = 3;
						}
						else
						{
							Operation_section = 2;
						}

					}
					else if (Fsys_real >= AbfH)//else if (Fsys_real >= 55)
					{
						Operation_section = 0;
					}
					else
					{
						;
					}
				}
				switch (Operation_section)
				{
				case 0:
					if (AbnmlFflag != 0)
					{
						Pfinc = 0;
						Pref_pcsPfmObj= Pfinc;
					}
					break;
				case 1:   
					Pfinc = F_Pmax;
					Pref_pcsPfmObj = Pfinc;
					break;
				case 2:
					if (Lfds == 1)
					{
						if ((Fsys_real >= Lfds_deathL) && (Fsys_real <= (Fsys_datm - Fsys_deathL)))
						{
#if UnPStation
							Pfinc = (P_battery_discharge_max_all * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);	// Pfinc = (P_battery_discharge_max_all * ((-1) * DeltF - Fsys_death)) / (Fsys_datm * Fsys_Adjustrate);		
#endif	
#if PStation
							Pfinc = (IspePstation * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);
							PfincTest = (IspePstation * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);
#endif					
							Pref_pcsPfmObj = Pfinc;
						}
						if (Fsys_real >= (Fsys_datm + Fsys_deathH) && (Fsys_real <= Lfds_deathH))
						{
#if UnPStation						
							Pfinc = (P_battery_charge_max_all * (DeltF - Fsys_deathH)) / (Fsys_datm * Fsys_Adjustrate); //Pfinc = (P_battery_charge_max_all * (DeltF - Fsys_death)) / (Fsys_datm * Fsys_Adjustrate);
#endif
#if PStation
							Pfinc = ((-1) * IspePstation * (DeltF - Fsys_deathH)) / (Fsys_datm * Fsys_Adjustrate);
#endif
							Pref_pcsPfmObj = Pfinc;
						}
					}
					else
					{
						if (Fsys_real <= (Fsys_datm - Fsys_deathL))//if (Fsys_real <= (Fsys_datm + Fsys_deathL))
						{
#if UnPStation
							Pfinc = (P_battery_discharge_max_all * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);	// Pfinc = (P_battery_discharge_max_all * ((-1) * DeltF - Fsys_death)) / (Fsys_datm * Fsys_Adjustrate);	
#endif
#if PStation
							Pfinc = (IspePstation * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);

#endif
							//Pref_pcsPfm = Pfinc;
							Pref_pcsPfmObj = Pfinc;
							//Pref_pcsUpObj = 0;
							//Pref_pcsDownObj = 1;
						}

						if (Fsys_real >= (Fsys_datm + Fsys_deathH))
						{
#if UnPStation
							Pfinc = (P_battery_charge_max_all * (DeltF - Fsys_deathH)) / (Fsys_datm * Fsys_Adjustrate); //Pfinc = (P_battery_charge_max_all * (DeltF - Fsys_death)) / (Fsys_datm * Fsys_Adjustrate);
#endif
#if PStation
							Pfinc = ((-1) * IspePstation * (DeltF - Fsys_deathH)) / (Fsys_datm * Fsys_Adjustrate);
#endif
							//Pref_pcsPfm = Pfinc;
							Pref_pcsPfmObj = Pfinc;
						}
					}
					break;
				case 3:     
					Pfinc = F_Pmin;
					Pref_pcsPfmObj = Pfinc;
					break;
				default:
					Pfinc = 0;
					Pref_pcsPfmObj = 0;
					break;
				}
				
#if 1
				Pref_pcsPfmObjFZRecQ = Pref_pcsPfmObj;
				if (PfmAsdc != 0)
				{

					if (Pref_pcsPfmObj > 0)
					{
						percet30 = 0;
						if (Pref_pcsPfmObj > 0.3 * IspePstationCk)
						{
							IspePstation = IspePstationCk + IspePstation;
							Pref_pcsPfmObj=(IspePstation* ((-1)* DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);
							Pref_pcsPfmObjFZRec= (IspePstation * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);
							percet30 = 1;
						}
#if 0
						else
						{
							IspePstation = Bwsc;
							Pref_pcsPfmObj = (IspePstation * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);
							Pref_pcsPfmObjFZRec = (IspePstation * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);
						}
#endif
					}
#if 0
					if (Pref_pcsPfmObj < 0)
					{
						IspePstation = Bwsc;
						Pref_pcsPfmObj = ((-1) * IspePstation * (DeltF - Fsys_deathH)) / (Fsys_datm * Fsys_Adjustrate);
						Pref_pcsPfmObjFZRec = ((-1) * IspePstation * (DeltF - Fsys_deathH)) / (Fsys_datm * Fsys_Adjustrate);
					}
#endif

					if (Pref_pcsPfmObj >= 0)
					{
						if (Pref_pcsPfmObj > Bwsc)
						{
							Pref_pcsPfmObj = Bwsc;
						}
					}
					else
					{
						if (Pref_pcsPfmObj <((-1.0)* Bwsc))
						{
							Pref_pcsPfmObj = (-1.0) * Bwsc;
						}
					}
				}

#endif

#if 1
				if (PFM1sMax != 0)
				{
					if (Pref_pcsDownObj != 0)
					{
						PfmTj1sModeUpCount = 0;
						if (((PfmTj1sModeDownCount++) * 0.02) <= DelayTime) //if(((PfmTj1sModeDownCount++)*0.02)<=1)
						{
							Pref_pcsPfmObjMaxFlag = 0;
							if (Pref_pcsPfmObj - Pref_pcsPfmObjOld >= 20)
							{
								Pref_pcsPfmObjMaxFlag = 1;
								Pref_pcsPfmObjMax = Pref_pcsPfmObj;
								Pref_FRec = Fsys_real;
								PsysDam = PBessAll_Sys;
								PfmRefTarget = PsysDam + Pref_pcsPfmObj;
								Pref_pcsPfmObjOld = Pref_pcsPfmObj;
							}
                        }
						else
						{
							//PfmTj1sModeDownCount = 0;
							Pref_pcsPfmObjMaxFlag = 0;
							//Pref_pcsPfmObjMax = Pref_pcsPfmObj;
							//Pref_FRec = Fsys_real;
						}
					}
					if (Pref_pcsUpObj != 0)
					{
						PfmTj1sModeDownCount = 0;
						if (((PfmTj1sModeUpCount++) * 0.02) <= DelayTime) //if (((PfmTj1sModeUpCount++) * 0.02) <= 1)
						{
							Pref_pcsPfmObjMaxFlag = 0;
							if (Pref_pcsPfmObj - Pref_pcsPfmObjOld <= -20)
							{
								Pref_pcsPfmObjMaxFlag = 1;
								Pref_pcsPfmObjMax = Pref_pcsPfmObj;
								Pref_FRec = Fsys_real;
								PsysDam = PBessAll_Sys;
								PfmRefTarget = PsysDam + Pref_pcsPfmObj;
								Pref_pcsPfmObjOld = Pref_pcsPfmObj;
							}
						}
						else
						{
							//PfmTj1sModeUpCount = 0;
							Pref_pcsPfmObjMaxFlag = 0;
						}
					}
					if ((Pref_pcsUpObj == 0) && (Pref_pcsDownObj == 0))
					{
						PfmTj1sModeDownCount = 0;
						PfmTj1sModeDownCount = 0;
					}
					//Pref_pcsPfmObjOld = Pref_pcsPfmObj;
				}
				else
				{
					Pref_FRec = 0;
					Pref_pcsPfmObjMaxFlag = 0;
					Pref_pcsPfmObjMax = 0;
					PfmTj1sModeUpCount = 0;
					PfmTj1sModeDownCount = 0;
					Pref_FRec = 0;
				}
#endif
				if ((Pref_pcsDownObj != 0)|| (Pref_pcsUpObj != 0))
				{
					if (Pref_pcsDownObj != 0)
					{
						if (Pref_pcsUpDz == 0)
						{
							if ((Pref_pcsDownDz == 0)||(Pref_pcsPfmObjMaxFlag!=0))
							{
								Pref_pcsPfmObjRec = Pref_pcsPfmObj;
								Pref_pcsDownDz = 1;
							}
						}
					}
					if (Pref_pcsUpObj != 0)
					{
						if (Pref_pcsDownDz == 0)
						{
							if ((Pref_pcsUpDz == 0) || (Pref_pcsPfmObjMaxFlag != 0))//if (Pref_pcsUpDz == 0)
							{
								Pref_pcsPfmObjRec = Pref_pcsPfmObj;
								Pref_pcsUpDz = 1;
							}
						}
					}
				}
				
				if ((Pref_pcsDownDz != 0) || (Pref_pcsUpDz != 0))
				{
					DeltPfmref = PsysDam - PBessAll_Sys;
					if (Pref_pcsDownDz != 0)
					{
						PfmTjModeCount1 = 0;
						if (((PfmTjModeCount) * 0.02) <= PfmTjModeTime)
						{
							if (((PfmTjModeCount) * 0.02) < Pfm1TjModeTime)
							{
								Pref_pcsPfm = PFM0s * (Pref_pcsPfmObjRec+DeltPfmref);
							}
							if (((PfmTjModeCount) * 0.02) >= Pfm1TjModeTime)
							{
								Pref_pcsPfm = (PFM0s+PFM1s)* (Pref_pcsPfmObjRec + DeltPfmref);
							}
							if (((PfmTjModeCount) * 0.02) >= Pfm2TjModeTime)
							{
								Pref_pcsPfm = (PFM0s + PFM1s+ PFM2s) * (Pref_pcsPfmObjRec + DeltPfmref);
							}
							if (((PfmTjModeCount) * 0.02) >= Pfm3TjModeTime)
							{
								Pref_pcsPfm = (PFM0s + PFM1s + PFM2s + PFM3s) * (Pref_pcsPfmObjRec + DeltPfmref);
								Pref_pcsDownDz = 0;
								Pref_pcsDownObj = 0;
								Pref_FRec = 0;
								Pref_pcsPfmObjMax = 0;
							}

							PfmTjModeCount++;
						}
						else
						{
							PfmTjModeCount = 0;
						}
					}
					//updz
					if (Pref_pcsUpDz != 0)
					{
						PfmTjModeCount = 0;
						if (((PfmTjModeCount1) * 0.02) <= PfmTjModeTime)
						{
							if (((PfmTjModeCount1) * 0.02) < Pfm1TjModeTime)
							{
								Pref_pcsPfm = PFM0s * (Pref_pcsPfmObjRec + DeltPfmref);
							}
							if (((PfmTjModeCount1) * 0.02) >= Pfm1TjModeTime)
							{
								Pref_pcsPfm = (PFM0s + PFM1s) * (Pref_pcsPfmObjRec + DeltPfmref); 
							}
							if (((PfmTjModeCount1) * 0.02) >= Pfm2TjModeTime)
							{
								Pref_pcsPfm = (PFM0s + PFM1s + PFM2s) * (Pref_pcsPfmObjRec + DeltPfmref); 
							}
							if (((PfmTjModeCount1) * 0.02) >= Pfm3TjModeTime)
							{
								Pref_pcsPfm = (PFM0s + PFM1s + PFM2s + PFM3s) * (Pref_pcsPfmObjRec + DeltPfmref); 
								Pref_pcsUpDz = 0;
								Pref_pcsUpObj = 0;
							}
							PfmTjModeCount1++;
						}
						else
						{
							PfmTjModeCount1 = 0;
						}
					}
				}
				else
				{
					PfmTjModeCount = 0;
					PfmTjModeCount1 = 0;
					Pref_pcsPfm = Pref_pcsPfmObj;
				}

#if 1	
				if (Pref_pcsPfm >= 0)
				{
					if (Pref_pcsPfm >= F_Pmax)
					{
						Pref_pcsPfm = F_Pmax;
					}
				}
				else
				{
					if (Pref_pcsPfm <= F_Pmin)
					{
						Pref_pcsPfm = F_Pmin;
					}
				}
#endif
				Pref_pcsPfmRecZero = Pref_pcsPfm;
				Pfm5TjModeCount = 0;
				TestRunCount[1] = 0;
			}
			else
			{
#if 1
			Pfinc = 0;
			if (fabs(Pfinc - Pref_pcsPfm) < 80)
			{
				if (Pref_pcsPfm == 0)
				{
					FregEn = 0;
					TestRunCount[1] = 1;
				}
				else
				{
					Pref_pcsPfm = 0;
					Pfm5TjModeCount = 0;
					TestRunCount[1] = 2;
				}
			}
			else
			{
				if (((Pfm5TjModeCount) * 0.02) < 1)
				{
					Pref_pcsPfm = 0.5 * Pref_pcsPfmRecZero;
					TestRunCount[1] = 3;
				}
				if (((Pfm5TjModeCount) * 0.02) >= 1)
				{
					Pref_pcsPfm = 0.3 * Pref_pcsPfmRecZero;
					TestRunCount[1] = 4;
				}
				if (((Pfm5TjModeCount) * 0.02) >= 2)
				{

					if (Pref_pcsPfm == 0)
					{
						FregEn = 0;
						TestRunCount[1] = 5;
					}
					else
					{
						Pref_pcsPfm = Pfinc;
						TestRunCount[1] = 6;
					}
				}
				Pfm5TjModeCount++;

			}

#endif
			}

		}
		else
		{
			if ((Fsys_real <= (Fsys_datm - Fsys_deathL)) || (Fsys_real >= (Fsys_datm + Fsys_deathH)))
			{
				if (++FdCount > 0)
				{
					FdCount = 0;
					FregEn = 1;
					if (Fsys_real <= AbfL)
					{
						Operation_section = 0;
					}
					else if ((Fsys_real > AbfL) && (Fsys_real <= Lfds_deathL))
					{
						if (Lfds == 1)
						{
							Lfdsfirstlow = 1;
							Lfdsfirsthigh = 0;
							Operation_section = 1;
						}
						else
						{
							Operation_section = 2;
						}
					}
					else if (((Fsys_real > Lfds_deathL) && (Fsys_real <= (Fsys_datm - Fsys_deathL))) || ((Fsys_real >= (Fsys_datm + Fsys_deathH)) && (Fsys_real < Lfds_deathH)))//else if (((Fsys_real >Lfds_deathL) && (Fsys_real <= 49.97)) || ((Fsys_real >= 50.03) && (Fsys_real < Lfds_deathH)))//浙江电科院49.8-50.2：一次调频正常运行区间
					{
						if (Lfds == 1)
						{
							if (Lfdsfirstlow == 1)
							{
								if (Lfds_deathL - Fsys_real < Lfds_fset)
								{
									Operation_section = 1;
									if (Fsys_real - Lfds_deathL >= Lfds_fset)
									{
										Lfdsfirstlow = 0;
										Operation_section = 2;
									}
								}
								else
								{
									Lfdsfirstlow = 0;
									Operation_section = 2;
								}
							}
							else
							{
								Operation_section = 2;
							}
							if (Lfdsfirsthigh == 1)
							{
								if (Lfds_deathH - Fsys_real < Lfds_fset)
								{
									Operation_section = 3;
								}
								else
								{
									Lfdsfirsthigh = 0;
									Operation_section = 2;
								}
							}
						}
						else
						{
							Operation_section = 2;
						}
					}
					else if ((Fsys_real >= Lfds_deathH) && (Fsys_real < AbfH))
					{
						if (Lfds == 1)
						{
							Lfdsfirstlow = 0;
							Lfdsfirsthigh = 1;
							Operation_section = 3;
						}
						else
						{
							Operation_section = 2;
						}
					}
					else if (Fsys_real >= AbfH)
					{
						Operation_section = 0;
					}
					else
					{
						;
					}
				}
				switch (Operation_section)
				{
				case 0:
					if (AbnmlFflag != 0)
					{
						Pfinc = 0;
						Pref_pcsPfm = Pfinc;
					}
					break;
				case 1:
					//Pfinc = P_battery_discharge_max_all * 0.2;     
					Pfinc = F_Pmax;// P_battery_discharge_max_all;
					/*if (P_battery_discharge_max_all > F_Pmax)
					{
						Pfinc = F_Pmax;
					}*/
					Pref_pcsPfm = Pfinc;
					break;
				case 2:
					if (Lfds == 1)
					{
						if ((Fsys_real >= Lfds_deathL) && (Fsys_real <= (Fsys_datm - Fsys_deathL)))
						{
	#if UnPStation
							Pfinc = (P_battery_discharge_max_all * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);		
	#endif	
	#if PStation
							Pfinc = (IspePstation * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);
							PfincTest= (IspePstation * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);
	#endif					
							Pref_pcsPfm = Pfinc;
						}
						if (Fsys_real >= (Fsys_datm + Fsys_deathH) && (Fsys_real <= Lfds_deathH))
						{
	#if UnPStation						
							Pfinc = (P_battery_charge_max_all * (DeltF - Fsys_deathH)) / (Fsys_datm * Fsys_Adjustrate);
	#endif
	#if PStation
							Pfinc = ((-1) * IspePstation * (DeltF - Fsys_deathH)) / (Fsys_datm * Fsys_Adjustrate);
	#endif
							Pref_pcsPfm = Pfinc;
						}
					}
					else
					{
						if (Fsys_real <= (Fsys_datm - Fsys_deathL))//if (Fsys_real <= (Fsys_datm + Fsys_deathL))
						{
	#if UnPStation
							Pfinc = (P_battery_discharge_max_all * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);	
	#endif
	#if PStation
							Pfinc = (IspePstation * ((-1) * DeltF - Fsys_deathL)) / (Fsys_datm * Fsys_Adjustrate);

	#endif
							Pref_pcsPfm = Pfinc;
						}

						if (Fsys_real >= (Fsys_datm + Fsys_deathH))
						{
	#if UnPStation
							Pfinc = (P_battery_charge_max_all * (DeltF - Fsys_deathH)) / (Fsys_datm * Fsys_Adjustrate); //Pfinc = (P_battery_charge_max_all * (DeltF - Fsys_death)) / (Fsys_datm * Fsys_Adjustrate);
	#endif
	#if PStation
							Pfinc = ((-1) * IspePstation * (DeltF - Fsys_deathH)) / (Fsys_datm * Fsys_Adjustrate);
	#endif
							Pref_pcsPfm = Pfinc;
						}

					}
					break;
				case 3:
					//Pfinc = P_battery_charge_max_all * 0.2;    
					Pfinc = F_Pmin;// P_battery_charge_max_all;
					/*if (P_battery_charge_max_all < F_Pmin)
					{
						Pfinc = F_Pmin;
					}*/
					Pref_pcsPfm = Pfinc;
					break;
				default:
					Pfinc = 0;
					Pref_pcsPfm = 0;
					break;
				}
	#if 1		
				if (Pref_pcsPfm >= 0)
				{
					if (Pref_pcsPfm >= F_Pmax)
					{
						Pref_pcsPfm = F_Pmax;
					}
				}
				else
				{
					if (Pref_pcsPfm <= F_Pmin)
					{
						Pref_pcsPfm = F_Pmin;
					}
				}
	#endif

			}
			else
			{
				Pfinc = 0;
				Pref_pcsPfm = Pfinc;
				Pref_pcsincPfm = Pfinc;
				FregEn = 0;
			}
		}
		if (SF_En != 0)
		{
			if (MYABS(F_ErrorDiff) >= SFthreld)
			{
				Pref_pcsPfm = 0;
			}
		}

		if ((RemoteModeFlag == 0) && (LocalModeFlag == 1))
		{
			PPI_EN = 1;
		}
		else
		{
			if ((RemoteModeFlag == 1) && (LocalModeFlag == 0))
			{
				//Pref_pcsincPfm = Pfinc;
				Pref_pcsincPfm = Pref_pcsPfm;
				PPI_EN = 0;
			}
			else
			{
				ControlP_En = 0;
			}
		}
		if (gRtccCnt % 50 == 0)
		{
			uint32_t sec;
			uint32_t msec;
			SYS_DATE date;
			SYS_getTime(&sec, &msec, NULL);
			msec /= 1000000;
			SYS_time2Date(sec, &date);

#if 1
			PfmtjDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
			PfmtjDBG_PRINTF("FPSet=%d,FPFirst=%d,UpObj=%d,DownObj=%d\n", PSet_PfmPt, Pref_BDZFirstflag, Pref_pcsUpObj, Pref_pcsDownObj);
			PfmtjDBG_PRINTF("FZRecQ=%f,FZRec=%f,percet30=%d,Maxtarget=%f\n",Pref_pcsPfmObjFZRecQ, Pref_pcsPfmObjFZRec, percet30,PfmRefTarget);
			PfmtjDBG_PRINTF("Pref_pcsPfm=%f,PfmObjRec=%f，PfmObj=%f\n", Pref_pcsPfm, Pref_pcsPfmObjRec, Pref_pcsPfmObj);
			PfmtjDBG_PRINTF("PfmTjModeCount1=%d\n", PfmTjModeCount1);
			PfmtjDBG_PRINTF("Pref_pcsUpDz=%d,Pref_pcsDownDz=%d\n", Pref_pcsUpDz, Pref_pcsDownDz);
			PfmtjDBG_PRINTF("F=%f，Fflag=%d,Ppfm=%f,Psys=%f\n", Fsyscal, Operation_section, Pref_pcsPfm, PBessAll_Sys);

#endif
		}
	}
	if (Ispe == 1)
	{
		DecFlag = 0;
		DecFlagFX = 0;
		DeltFF = Fsys_real - Fsys_datm;
		if ((Fsys_real <= (Fsys_datm - IspeFsys_death)) || (Fsys_real >= (Fsys_datm + IspeFsys_death)))
		{
			if ((F_ErrorDiff == 0) || (DeltFF * F_ErrorDiff < 0))
			{
				DeltPF = 0;
				DecFlag = 1;
				if ((DeltFF * F_ErrorDiff < 0))
				{
					DecFlagFX = 1;
				}
			}
			else
			{
				DeltPF = (-1) * (IspeTJ / Fsys_datm) * F_ErrorDiff * IspePstation;
				DecFlag = 2;
			}
		}
		else
		{
			DeltPF = 0;
			DecFlag = 3;
		}
		if (DeltPF >= 0)
		{
			if (DeltPF > IspeF_Pmax)
			{
				DeltPF = IspeF_Pmax;
			}
		}
		else
		{
			if (DeltPF < IspeF_Pmin)
			{
				DeltPF = IspeF_Pmin;
			}
		}
		if (SF_En != 0)
		{
			if (MYABS(F_ErrorDiff) >= SFthreld)
			{
				DeltPF = 0;
			}
		}

		if ((RemoteModeFlag == 0) && (LocalModeFlag == 1))
		{
			Pref_pcsIspe = DeltPF;
			PPI_EN = 1;
		}
		else
		{
			if ((RemoteModeFlag == 1) && (LocalModeFlag == 0))
			{
				Pref_pcsincIspe = DeltPF;
				PPI_EN = 0;
			}
			else
			{
				ControlP_En = 0;
			}
		}
		Fsys_realold = Fsys_real;
		Fsys_realold_tick = SYS_getSampleCnt();
	}

#if ZJNewPK2
	if (((Ispe == 1) && ((Fsys_real <= (Fsys_datm - IspeFsys_death)) && (Fsys_real >= (Fsys_datm + IspeFsys_death))) && (Fsys_real > 10)) ||
		((PFMRunflag == 1) && ((Fsys_real <= (Fsys_datm - Fsys_deathL)) || (Fsys_real >= (Fsys_datm + Fsys_deathH))) && (Fsys_real > 10)))
	{
#if 0
		if (P0Hmi == 1)
		{
			P0True = P0setdam;
		}
		else
		{
			if (P0True == 0)
			{
				P0True = PBessAll_Dvc;
				//P0True = PBessAll_Sys;
			}
		}
#endif
#if 1
#if 0	
		if (P0True == 0)
		{
			P0True = PBessAll_Dvc;
			//P0True = PBessAll_Sys;
		}
#endif
		if (P0True == 0)
		{
			P0True = PBessAll_Sys;
			//P0True = PBessAll_Sys;
		}
#endif
	}
	else
	{
		P0True = 0;
	}

	if (P_Agc_RefRpfmflag != 0)
	{
		P_Agc_RefRpfm = P_Agc_Ref;
		if (P_FirstRecRefFlag == 0)
		{
			P0TrueRef = P0True;
			P_FirstRecRefFlag = 1;
		}

		if (PPI_EN == 0)
		{
			if (P_Agc_RefRpfm != Pref_pcsincAgc)
			{
				Pref_pcsincAgc = P_Agc_RefRpfm;
			}
		}
		else
		{
			if (P_Agc_RefRpfm != Pref_pcsAgc)
			{
				Pref_pcsAgc = P_Agc_RefRpfm;
			}
		}
	}
	else
	{
		if (P_Agc_RefRmOld != P_Agc_Ref)
		{
			P_Agc_RefRmOld = P_Agc_Ref;
		}
		P_Agc_Pfm_OldFlag = 0;
		P_FirstRecRefFlag = 0;
	}
#endif

	if((RemoteModeFlag == 0) && (LocalModeFlag !=0))
	{
		if (FregEn != 0)
		{
			if (PPI_EN!=0)
			{
				PPI_EN = 0;
			}
		}
	}

#if 1
	YCBDZ = 0;
	if (SF_En != 0)
	{
		if (MYABS(F_ErrorDiff) >= SFthreld)
		{
			YCBDZ = 1;
		}

	}
	if (AbnmlFflag != 0)
	{
		if ((Fsys_real <= AbfL) || (Fsys_real >= AbfH))
		{
			YCBDZ = 1;
		}
	}

#endif
	if ((AGCRunflag == 1) && ((PFMRunflag == 0) && (Ispe == 0)))
	{
		if (PPI_EN == 0)
		{
			Pref_pcsinc = Pref_pcsincAgc;
		}
		else
		{
			Pref_pcs = Pref_pcsAgc;
		}
	}
	else
	{
		if ((AGCRunflag == 0) && ((PFMRunflag == 1) && (Ispe == 0)))
		{
			if (PPI_EN == 0)
			{
				Pref_pcsinc = Pref_pcsincPfm;
				if (YCBDZ == 1)
				{
					Pref_pcsinc = 0;
					ZJ_Print[23] = 2;
				}
			}
			else
			{
				Pref_pcs = Pref_pcsPfm;
				if (YCBDZ == 1)
				{
					Pref_pcs = 0;
				}
			}
		}
		if ((AGCRunflag == 0) && ((PFMRunflag == 0) && (Ispe == 1)))
		{
			if (PPI_EN == 0)
			{
				Pref_pcsinc = Pref_pcsincIspe;
				if (YCBDZ == 1)
				{
					Pref_pcsinc = 0;
					ZJ_Print[23] = 3;
				}
			}
			else
			{
				Pref_pcs = Pref_pcsIspe;
			}
		}
		if ((AGCRunflag == 1) && (PFMRunflag == 1) && (Ispe == 0))
		{
			if (PPI_EN == 0)
			{
				Pref_AgcCal = Pref_pcsincAgc;
				Pref_SemCal = Pref_pcsincPfm;
				if (YCBDZ == 1)
				{
					Pref_SemCal = 0;
				}
				OperationComparisonCtrl();
				Pref_pcsinc = Pref_pcsCal;
			}
			else
			{
				Pref_AgcCal = Pref_pcsAgc;
				Pref_SemCal = Pref_pcsPfm;
				if (YCBDZ == 1)
				{
					Pref_SemCal = 0;
				}
				OperationComparisonCtrl();
				Pref_pcs = Pref_pcsCal;
			}
		}
		if ((AGCRunflag == 1) && (PFMRunflag == 0) && (Ispe == 1))
		{
			if (PPI_EN == 0)
			{
				Pref_AgcCal = Pref_pcsincAgc;
				Pref_SemCal = Pref_pcsincIspe;
				if (YCBDZ == 1)
				{
					Pref_SemCal = 0;
				}
				OperationComparisonCtrl();
				Pref_pcsinc = Pref_pcsCal;
			}
			else
			{
				Pref_AgcCal = Pref_pcsAgc;
				Pref_SemCal = Pref_pcsIspe;
				if (YCBDZ == 1)
				{
					Pref_SemCal = 0;
				}
				OperationComparisonCtrl();
				Pref_pcs = Pref_pcsCal;
			}
		}
		if ((AGCRunflag == 0) && (PFMRunflag == 1) && (Ispe == 1))
		{
			if (PPI_EN == 0)
			{
				Pref_pcsinc = Pref_pcsincPfm + Pref_pcsincIspe;
				if (YCBDZ == 1)
				{
					Pref_pcsinc = 0;
					ZJ_Print[23] = 4;
				}
			}
			else
			{
				Pref_pcs = Pref_pcsPfm + Pref_pcsIspe;
				if (YCBDZ == 1)
				{
					Pref_pcs = 0;
				}
			}
		}
		if ((AGCRunflag == 1) && (PFMRunflag == 1) && (Ispe == 1))
		{
			if (PPI_EN == 0)
			{
				Pref_AgcCal = Pref_pcsincAgc;
				Pref_SemCal = (Pref_pcsincPfm + Pref_pcsincIspe);
				if (YCBDZ == 1)
				{
					Pref_SemCal = 0;
				}
				OperationComparisonCtrl();
				Pref_pcsinc = Pref_pcsCal;
			}
			else
			{
				Pref_AgcCal = Pref_pcsAgc;
				Pref_SemCal = (Pref_pcsPfm + Pref_pcsIspe);
				if (YCBDZ == 1)
				{
					Pref_SemCal = 0;
				}
				OperationComparisonCtrl();
				Pref_pcs = Pref_pcsCal;
			}
		}
		if ((AGCRunflag == 0) && (PFMRunflag == 0) && (Ispe == 0))
		{
			if (PPI_EN == 0)
			{
				Pref_pcsinc = 0;
				ZJ_Print[23] = 5;
			}
			else
			{
				Pref_pcs = 0;
			}
		}

	}

	if (PPI_EN == 1)
	{
		if (Pref_pcs == 0)
		{
			PACPI_En = 0;
			PACPort = 0;
			PACPortExpect = 0;
			PPI_TempEk = 0;
			PPI_TempEkPre = 0;
			PPI_ErrorInte = 0;
			PPI_ErrorDiff = 0;
			PACPortOut = 0;
			Pref_pcsinc = 0;
			ZJ_Print[23] = 6;
		}
		else
		{
#if PBessAll_SysDZ
			if (MYABS(Pref_pcs - (PBessAll_Sys + PBessAll_Dvc)) / MYABS(Pref_pcs) <= ErrorRate)
#endif		
#if PBessAll_DvcDZ
			if (MYABS(Pref_pcs - PBessAll_Dvc) / MYABS(Pref_pcs) <= ErrorRate) 
#endif	
			{
				PACPI_En = 0;
				PACPort = 0;
				PACPortExpect = 0;
				PPI_TempEk = 0;
				PPI_TempEkPre = 0;
				PPI_ErrorInte = 0;
				PPI_ErrorDiff = 0;
				PACPortOut = 0;
				Pref_pcsinc = Pref_pcs;
			}
			else
			{
				PACPI_En = 1;
#if PBessAll_SysDZ
				PACPort = (PBessAll_Sys+ PBessAll_Dvc);
#endif
#if PBessAll_DvcDZ
				PACPort = PBessAll_Dvc; 
#endif
				PACPortExpect = Pref_pcs;
				//	PPI_pOutMax = P_battery_discharge_max_all;
				//	PPI_pOutMin = P_battery_charge_max_all;
				PPI_pOutMax = F_Pmax;
				PPI_pOutMin = F_Pmin;

			}
		}
	}
	if (PACPI_En == 1)
	{
		PPI_TempEk = PACPortExpect - PACPort;
		PPI_ErrorDiff = PPI_TempEk - PPI_TempEkPre;
		PPI_ErrorInte += PPI_TempEk;
		PPI_TempEkPre = PPI_TempEk;
#if 1
		if (PPI_TempEk != 0)
		{
			if (MYABS(PPI_ErrorInte) / MYABS(PPI_TempEk) > 0.15)
			{
				PPI_ErrorInte = 0;
			}
			if ((MYABS(PPI_ErrorDiff) * PPI_tempKcor) / MYABS(PPI_TempEk) > 0.15)
			{
				PPI_ErrorDiff = 0;
			}

		}
#endif
		PACPortOut = PPI_TempEk * PPI_tempKp + PPI_ErrorInte * PPI_tempKi + PPI_ErrorDiff * PPI_tempKcor;
		//PACPortOut = PPI_TempEk * 1 + PPI_ErrorInte * 0.001 + PPI_ErrorDiff * 0.001;
		if (PACPortOut > PPI_pOutMax)
		{
			PACPortOut = PPI_pOutMax;
		}
		else
		{
			if (PACPortOut < PPI_pOutMin)
			{
				PACPortOut = PPI_pOutMin;
			}
		}
		Pref_pcsinc = PACPortOut + PBessAll_Dvc;
		if (MYABS(Pref_pcs) != 0)
		{
			if (MYABS(Pref_pcsinc - Pref_pcs) / MYABS(Pref_pcs) >= overpshootThreshold) 
			{
				Pref_pcsinc = Pref_pcs;
			}
		}
		else
		{
			Pref_pcsinc = 0;
			ZJ_Print[23] = 7;
		}
	}
	if (Load_shed == 0)
	{
		if (P0Hmi!= 0)
		{
			if ((RecEMSEn == 0) && (RecAGCEn == 1))
			{
				if (((AGCRunflag == 1) && (PFMRunflag == 1))|| (PFMRunflag == 1))
				{
#if 1
					if (FregEn != 0)
					{
						if (MYABS(Pref_pcsinc) < 150000)
						{
							if (Pref_pcsinc > 0)
							{
								Pref_pcsinc = Pref_pcsinc + Testchargemax;
							}
							if (Pref_pcsinc < 0)
							{
								Pref_pcsinc = Pref_pcsinc + Testchargemax;
							}
						}
						else
						{
							if (Pref_pcsinc > 0)
							{
								Pref_pcsinc = Pref_pcsinc + Testdischargemax;
							}
							if (Pref_pcsinc < 0)
							{
								Pref_pcsinc = Pref_pcsinc + Testdischargemax;
							}
						}
					}
				
#endif
				}
			}
#if 1
			if ((RecEMSEn ==1) && (RecAGCEn == 0))
			{
				if ((AGCRunflag == 1) && (PFMRunflag == 0))
				{
					if (Pref_pcsinc > 0)
					{
						Pref_pcsinc = Pref_pcsinc + QRedcStep;
					}
					if (Pref_pcsinc < 0)
					{
						Pref_pcsinc = Pref_pcsinc + QIncrStep;
					}
				}
			}
#endif
	
			if (Pref_pcsinc == 0)
			{
				Pref_pcsinc = 0;
				PvoutputFlag = 0;
				ZJ_Print[23] = 8;
			}
			else if (Pref_pcsinc < 0)
			{
				if (Pref_pcsinc <= P_battery_charge_max_all)
				{
					Pref_pcsinc = P_battery_charge_max_all;
				}
				PvoutputFlag = -1;
			}
			else
			{
				if (Pref_pcsinc >= P_battery_discharge_max_all)
				{
					Pref_pcsinc = P_battery_discharge_max_all;
				}
				PvoutputFlag = 1;
			}
		}
		else
		{
#if 1

			if (Pref_pcsinc >= 0)
			{
				if (Pref_pcsinc >= F_Pmax)//if (Pref_pcsinc >= F_Pmax)
				{
					Pref_pcsinc = F_Pmax;
				}
			}
			else
			{
				if (Pref_pcsinc <= F_Pmin)//if (Pref_pcsinc <= F_Pmin)
				{
					Pref_pcsinc = F_Pmin;
				}
			}

#endif
			if (Pref_pcsinc == 0)
			{
				Pref_pcsinc = 0;
				PvoutputFlag = 0;
				ZJ_Print[23] = 9;
			}
			else if (Pref_pcsinc < 0)
			{
				if (Pref_pcsinc <= P_battery_charge_max_all)
				{
					Pref_pcsinc = P_battery_charge_max_all;
				}
				PvoutputFlag = -1;
				ZJ_Print[23] = 10;
			}
			else
			{
				if (Pref_pcsinc >= P_battery_discharge_max_all)
				{
					Pref_pcsinc = P_battery_discharge_max_all;
				}
				PvoutputFlag = 1;
				ZJ_Print[23] = 11;
			}
		}
		
	}
	else
	{
		Pref_pcsinc = P_battery_discharge_max_all;//Pref_pcsinc = P_battery_discharge_max_all;-test
		PvoutputFlag = 1;
	}

	if ((MstEn == 1) && (SubEn == 0))
	{
#if 1
		if ((RemoteModeFlag == 1) && (LocalModeFlag == 0))
		{
			if (IspeTJ != 0)
			{
				if (Pref_pcsinc != Pref_pcsinctjoldFrist)
				{
					Pref_pcsinctjoldFrist = Pref_pcsinc;
					PrefTjFrist = 1;
#if 0
					Pref_pcsincRef = Pref_pcsinc * 0.2;
#endif
#if 1
					if (Pref_pcsincRef == 0)
					{
						Pref_pcsincRef = Pref_pcsinc * VrefVal; //Pref_pcsincRef = Pref_pcsinc * 0.2;
					}
					else
					{
						DeltpErrTJ = Pref_pcsincRef - Pref_pcsinc;
						if (DeltpErrTJ > 0)
						{
							Pref_pcsincRef = Pref_pcsincRef - MYABS(VrefVal * DeltpErrTJ); 
						}
						else if (DeltpErrTJ < 0)
						{
							Pref_pcsincRef = Pref_pcsincRef + MYABS(VrefVal * DeltpErrTJ);
						}
						else
						{
							Pref_pcsincRef = Pref_pcsinc;
						}
					}
#endif
				}
				else
				{
					PrefTjFrist = 0;
				}
			}
			else
			{
				PrefTjFrist = 0;
			}
			//if (PrefTjFrist == 0)
			//{
			if ((PowerStepEn == 1) && ((FregEn == 0)))
				{
#if 1
					if (PrefTjFrist == 0)
					{
		
					//	{
							//time
							if (((TjModeCount) * 0.02) <= TestModeTime)
							{
								TjModeFlag = 0;//tjf
								if (TjModeFristFlag == 0)
								{
									TjModeFlag = 1;
									TjModeFlagx = 1;
									TjModeFristFlag = 1;//tj1
								}
								TjModeCount++;
							}
							else
							{
								TjModeCount = 0;
								TjModeFlag = 1;
								TjModeFlagx = 1;
							}
							if (Pref_pcsinc != Pref_pcsinctjold)
							{
								if (Pref_pcsinc > Pref_pcsinctjold)
								{
									IncrStepFlag = 1;
									RedcStepFlag = 0;
								}
								else
								{
									IncrStepFlag = 0;
									RedcStepFlag = 1;
								}
								Pref_pcsinctjold = Pref_pcsinc;
								TjModeFlag = 1;
							}

							if (TjModeFlag != 0)//if (TjModeFlagRun == 1)
							{
								if (Pref_pcsincRef != Pref_pcsinc)
								{
									if (IncrStepFlag == 1)
									{
										if (((Pref_pcsinc - Pref_pcsincRef) >= 0.7 * IncrStep) && ((Pref_pcsinc - Pref_pcsincRef) < IncrStep))
										{
											Pref_pcsincRef = Pref_pcsinc;
										}
										else
										{
											Pref_pcsincRef += IncrStep;
										}

										if (Pref_pcsincRef >= Pref_pcsinc)
										{
											Pref_pcsincRef = Pref_pcsinc;
										}
									}
									else
									{
										if (RedcStepFlag == 1)
										{
											if (((Pref_pcsinc - Pref_pcsincRef) <= 0.7 * RedcStep) && ((Pref_pcsinc - Pref_pcsincRef) > RedcStep))
											{
												Pref_pcsincRef = Pref_pcsinc;
											}
											else
											{
												Pref_pcsincRef += RedcStep;
											}

											if (Pref_pcsincRef <= Pref_pcsinc)
											{
												Pref_pcsincRef = Pref_pcsinc;
											}
										}
									}
								}
								else
								{
									IncrStepFlag = 0;
									RedcStepFlag = 0;
									Pref_pcsincRef = Pref_pcsinc;
								}
							}
							else
							{
								Pref_pcsincRef = 1 * Pref_pcsincRef;
							}
					    }
			
				  // }
#endif
	    
                }
				else
				{
				   Pref_pcsinctjold = Pref_pcsinc;
				}
			//}
		}


#endif
		if (gRtccCnt % 50 == 0)
		{
			uint32_t sec;
			uint32_t msec;
			SYS_DATE date;
			SYS_getTime(&sec, &msec, NULL);
			msec /= 1000000;
			SYS_time2Date(sec, &date);

#if 1
			TjDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
			TjDBG_PRINTF("Pref_pcsinc=%f，Pref_pcsinctjold=%f,Pref_pcsincRef=%f，爬IncrStep=%f，退RedcStep=%f\n", Pref_pcsinc, Pref_pcsinctjold, Pref_pcsincRef, IncrStep, RedcStep);
			TjDBG_PRINTF("爬=%d，退=%d\n", IncrStepFlag, RedcStepFlag);
			TjDBG_PRINTF("偏差=%f，AGC%=%f,FregEn=%d,time=%d\n", (Pref_pcsinc - PBessAll_Sys), PAgcErr, FregEn, TestModeTime);
			TjDBG_PRINTF("P=%f，Q=%f,Psys=%f\n", PBessAll_Dvc, QBessAll_Dvc, PBessAll_Sys);
			TjDBG_PRINTF("tjc=%d，tjf=%d，tj1=%d，Fst=%d\n", TjModeCount, TjModeFlag, TjModeFristFlag, PrefTjFrist);
			TjDBG_PRINTF("ZJNew=%d,DpErrTJ=%f\n",  ZJ_Print[25], DeltpErrTJ);
			
#endif
		}
	}
	
	if ((YCBDZ == 0)||(YCBDZ == 1))//（主控-子控，子控-pcs）
	{
		//限定-当什么条件之下进行以下模块的控制，当什么条件之下进行部分机组精调
		//条件-场站各类型PCS性能（精度&响应时间）去动调调控机组
		//机组数量-取决于当前偏差量、当前精调机组（能力值、工况）(固定静态；后续动态数量)
		//模块功能-机组数量确定之后，N,然后把机组2对应映射到1（对应模块）
		//调优调参控制参数，可以开放出来

		//AparTjPowerDistributionFunction();-部分机组调节

		PowerDistributionFunction();
	}
}
static void OperationComparison(void)
{
	if (Prefold_pcsincf != Pref_pcsincf)
	{
		DeltAgc_Ref = Pref_pcsincf - Prefold_pcsincf;
	}
	else
	{
		DeltAgc_Ref = 0;
	}
	if (P_Pfm_OldRef != Pfinc)
	{
		DeltPfm_Ref = Pfinc - P_Pfm_OldRef;
		//P_Pfm_OldRef = P_Pfm_Ref;
	}
	else
	{
		DeltPfm_Ref = 0;
	}
	if (((DeltAgc_Ref >= 0) && (DeltPfm_Ref >= 0)) || ((DeltAgc_Ref < 0) && (DeltPfm_Ref < 0)))
	{
		Pref_pcs = Pref_pcsincf + Pfinc;
	}
	else
	{
		Pref_pcs = Prefold_pcsincf + Pfinc;
	}
	if (PBessAll_DvcOld != PBessAll_Dvc)
	{
		Prefold_pcsincf = Pref_pcsincf;
		P_Pfm_OldRef = Pfinc;
	}
}
#if ZJNewPK1
static void OperationComparisonCtrl(void)
{

	DeltAgcCal_Ref = Pref_AgcCal - P0True;
	DeltSemCal_Ref = Pref_SemCal; //DeltSemCal_Ref = Pref_SemCal - P0True;
	if ((DeltAgcCal_Ref != 0) && (DeltSemCal_Ref != 0))
	{
		if (P_Agc_RefRpfmflag == 0)
		{
			DeltAgcCal_Ref = 0;
			DeltSemCal_Ref = Pref_SemCal; //DeltSemCal_Ref = Pref_SemCal - P0True;
		}

	}
	if (((DeltAgcCal_Ref >= 0) && (DeltSemCal_Ref >= 0)) || ((DeltAgcCal_Ref <= 0) && (DeltSemCal_Ref <= 0)))//if (((DeltAgcCal_Ref >= 0) && (DeltSemCal_Ref >= 0)) || ((DeltAgcCal_Ref <= 0) && (DeltSemCal_Ref <= 0)))
	{
		Pref_pcsCal = P0True + Pref_SemCal + DeltAgcCal_Ref; //Pref_pcsCal = P0True + Pref_SemCal+(Pref_AgcCal - P0True);
		xflag = 1;
		/*Prefold_AgcCal = Pref_AgcCal;
		Prefold_SemCal = Pref_SemCal;*/
	}
	else
	{
		Pref_pcsCal = P0True + Pref_SemCal;
		xflag = 2;
		//Pref_pcsCal = Prefold_AgcCal + Pref_SemCal;
		//Pref_pcsCal = Prefold_AgcCal + Prefold_SemCal;
	}
}
#endif

#if ZJNewPK2
static void OperationComparisonCtrl(void)
{

#if 1
	//Pref_AgcCal = 500;//test
	//DeltAgcCal_Ref = Pref_AgcCal - P0TrueRef;
	DeltAgcCal_Ref = Pref_AgcCal - Prefold_AgcCal;
//	DeltAgcCal_Ref = Pref_AgcCal - P0TrueRef;
	DeltSemCal_Ref = Pref_SemCal;

	if (((DeltAgcCal_Ref >= 0) && (DeltSemCal_Ref >= 0)) || ((DeltAgcCal_Ref <= 0) && (DeltSemCal_Ref <= 0)))//if (((DeltAgcCal_Ref >= 0) && (DeltSemCal_Ref >= 0)) || ((DeltAgcCal_Ref <= 0) && (DeltSemCal_Ref <= 0)))
	{
		Pref_pcsCal = Pref_AgcCal + Pref_SemCal;
		Prefold_AgcCal = Pref_AgcCal;
		P0TrueRef = Pref_AgcCal;
		xflag = 1;
	}
	else
	{
		Pref_pcsCal = (P0TrueRef - P0True) + Pref_SemCal + P0True;
		xflag = 2;

	}
#endif
}
#endif

static void PowerDistributionFunction(void)
{
	if (ControlP_En == 1)  //if ((ControlP_En == 1) || (ControlP_En == 2))  
	{
		if (PvoutputFlag == -1)
		{
			power_need_all = 0;
			power_need_allcal = 0;
			P_battery_Online_ref = 0;
			P_battery_charge_ref = 0;
			P_battery_discharge_ref = 0;
#if 1
			if ((MstEn == 1) && (SubEn == 0))
			{
				if ((PowerStepEn == 1) && ((FregEn == 0)))//if((PowerStepEn == 1) && ((xflag != 2)))//if (PowerStepEn == 1)
				{
					power_need_allcal = Pref_pcsincRef;
				}
				else
				{
					power_need_allcal = Pref_pcsinc;
				}
			}
			else
			{
				power_need_allcal = Pref_pcsinc;
			}
			//power_need_all = Pref_pcsinc;

			if (TCFEn == 1)
			{
#if 0
				if ((-1) * power_need_allcal + P_Load < TransformerMaxCal)
				{
					power_need_all = power_need_allcal;
				}
				else
				{
					power_need_all = (-1) * TransformerMaxCal + P_Load;
				}
#endif
				if ((-1) * power_need_allcal < TransformerMaxCal)
				{
					power_need_all = power_need_allcal;
				}
				else
				{
					power_need_all = (-1) * TransformerMaxCal;
				}
			}
			else
			{
				power_need_all = power_need_allcal;
				ZJ_Print[32] = 1;//24.1.13
			}
#endif
			for (int i = 0; i < numb; i++)
			{
				if ((result_pcs_list[i][0] == 1.0) && (result_pcs_list[i][1] == 1.0) && (StartstopControlEn[i] == 0))
				{
					if (P_battery_charge_max_all == 0.0)
					{
						P_battery_charge_ref = 0;
						if ((MYABS(P_battery_list[i] - P_battery_charge_ref) < 1) && (MYABS(P_battery_list[i]) < 1))
						{
							result_pcs_list[i][3] = -9999;
							ZJ_Print[33] = 3;//24.1.13
						}
						if((MstEn == 1)&&(SubEn==0))//23.9.18
						{
							SetCThreshold = MstCThreshold;
						}
						else
						{
							if ((MstEn == 0) && (SubEn == 1))
							{
								SetCThreshold = SubCThreshold;
							}
						}
						if (MYABS(P_battery_list[i] - P_battery_charge_ref) >= SetCThreshold)//	if (MYABS(P_battery_list[i] - P_battery_charge_ref) > 3)
						{
							if ((MYABS(P_list[i] - P_battery_charge_ref) < 1) && pd_list[i] < 3)
							{
								pd_list[i]++;
								result_pcs_list[i][3] = -9998;
							}
							pd_list[i] = 0;
							P_list[i] = P_battery_charge_ref;
							result_pcs_list[i][3] = P_battery_charge_ref;
						}
						else
						{
							pd_list[i] = 0;
							result_pcs_list[i][3] = -9999;
							ZJ_Print[33] = 4;
						}
					}
					else
					{
						if (ByAvgFlag == 0)
						{
							P_battery_charge_ref = power_need_all * (P_battery_charge_max_list[i] / P_battery_charge_max_all);
						}
						else
						{
							if (ByCapFlag == 0)
							{
								if (numb == 0)
								{
									P_battery_charge_ref = 0;
								}
								else
								{
									P_battery_charge_ref = power_need_all / numb;
								}
							}
						}
						if ((MYABS(P_battery_list[i] - P_battery_charge_ref) < 1) && (MYABS(P_battery_list[i]) < 1))
						{
							result_pcs_list[i][3] = -9999;
							ZJ_Print[33] = 5;//24.1.13
						}
						if ((MstEn == 1) && (SubEn == 0))//23.9.18
						{
							SetCThreshold = MstCThreshold;
						}
						else
						{
							if ((MstEn == 0) && (SubEn == 1))
							{
								SetCThreshold = SubCThreshold;
							}
						}
						if (MYABS(P_battery_list[i] - P_battery_charge_ref) >= SetCThreshold)//if (MYABS(P_battery_list[i] - P_battery_charge_ref) > 3)
						{
							if ((MYABS(P_list[i] - P_battery_charge_ref) < 1) && pd_list[i] < 3)
							{
								pd_list[i]++;
								result_pcs_list[i][3] = -9998;
							}
							pd_list[i] = 0;
							P_list[i] = P_battery_charge_ref;
							result_pcs_list[i][3] = P_battery_charge_ref;
						}
						else
						{
							pd_list[i] = 0;
							result_pcs_list[i][3] = -9999;
							ZJ_Print[33] = 6;//24.1.13
						}
					}
				}

			}

		}

		if (PvoutputFlag == 0)
		{
			for (int i = 0; i < numb; i++)
			{
#if 1
				P_battery_Online_ref = 0;
				P_battery_charge_ref = 0;
				P_battery_discharge_ref = 0;
				if ((MstEn == 1) && (SubEn == 0))
				{
					SetCThreshold = MstCThreshold;
				}
				else
				{
					if ((MstEn == 0) && (SubEn == 1))
					{
						SetCThreshold = SubCThreshold;
					}
				}

				if ((result_pcs_list[i][0] == 1.0) && (result_pcs_list[i][1] == 1.0) && (StartstopControlEn[i] == 0))
				{
					if ((MstEn == 1) && (SubEn == 0))
					{
						if ((PowerStepEn == 1) && ((FregEn == 0)))//if ((PowerStepEn == 1) && ((xflag != 2)))//if (PowerStepEn == 1) 24.1.25
						{
							power_need_allTJ = Pref_pcsincRef;

							if (power_need_allTJ >= 0)
							{
								P_battery_Online_ref= power_need_allTJ * (P_battery_discharge_max_list[i] / P_battery_discharge_max_all);
							}
							else
							{
								P_battery_Online_ref = power_need_allTJ * (P_battery_charge_max_list[i] / P_battery_charge_max_all);
							}

						}
						else
						{
							P_battery_Online_ref = 0;
						}
					}
					else
					{
						P_battery_Online_ref = 0;
						ZJ_Print[32] = 2;//24.1.13
					}
					
					if (MYABS(P_battery_list[i] - P_battery_Online_ref) < SetCThreshold)
					{
						pd_list[i] = 0;
						result_pcs_list[i][3] = -9999;
						ZJ_Print[33] = 8;//24.1.13
					}
					else
					{
						if (((MYABS(P_list[i] - P_battery_Online_ref) < 1)) && pd_list[i] < 3)
						{
							pd_list[i]++;
							result_pcs_list[i][3] = -9998;
						}
						pd_list[i] = 0;
						P_list[i] = P_battery_Online_ref;
						result_pcs_list[i][3] = P_battery_Online_ref;
					}
				}
#endif

			}
		}
		if (PvoutputFlag == 1)
		{
			power_need_all = 0;
			P_battery_Online_ref = 0;
			P_battery_charge_ref = 0;
			P_battery_discharge_ref = 0;

			if ((MstEn == 1) && (SubEn == 0))
			{
				if ((PowerStepEn == 1) && ((FregEn == 0)))
				{
					power_need_all = Pref_pcsincRef;
				}
				else
				{
					power_need_all = Pref_pcsinc;
				}
			}
			else
			{
				power_need_all = Pref_pcsinc;
				ZJ_Print[32] = 3;
			}
			if (power_need_all >= P_battery_discharge_max_all)
			{
				power_need_all = P_battery_discharge_max_all;
			}
			for (int i = 0; i < numb; i++)
			{
				if ((result_pcs_list[i][0] == 1.0) && (result_pcs_list[i][1] == 1.0) && (StartstopControlEn[i] == 0))
				{
					if (P_battery_discharge_max_all > 0)
					{
						if (ByAvgFlag == 0)
						{
							P_battery_discharge_ref = power_need_all * (P_battery_discharge_max_list[i] / P_battery_discharge_max_all);
						}
						else
						{
							if (ByCapFlag == 0)
							{
								if (numb == 0)
								{
									P_battery_discharge_ref = 0;
								}
								else
								{
									P_battery_discharge_ref = power_need_all / numb;
								}
							}
						}
						//P_battery_discharge_ref = power_need_all * (P_battery_discharge_max_list[i] / P_battery_discharge_max_all);
						if ((MYABS(P_battery_list[i] - P_battery_discharge_ref) < 1) && (MYABS(P_battery_list[i]) < 1))
						{
							result_pcs_list[i][3] = -9999;
							ZJ_Print[33] = 9;//24.1.13
						}

						if ((MstEn == 1) && (SubEn == 0))//23.9.18
						{
							SetCThreshold = MstCThreshold;
						}
						else
						{
							if ((MstEn == 0) && (SubEn == 1))
							{
								SetCThreshold = SubCThreshold;
							}
						}

						if (MYABS(P_battery_list[i] - P_battery_discharge_ref) < SetCThreshold)//if (MYABS(P_battery_list[i] - P_battery_discharge_ref) < 3)
						{
							pd_list[i] = 0;
							result_pcs_list[i][3] = -9999;
							ZJ_Print[33] = 10;
						}
						else
						{
							if ((MYABS(P_list[i] - P_battery_discharge_ref) < 1) && pd_list[i] < 3)
							{
								pd_list[i]++;
								result_pcs_list[i][3] = -9998;
							}
							pd_list[i] = 0;
							P_list[i] = P_battery_discharge_ref;
							result_pcs_list[i][3] = P_battery_discharge_ref;
						}

					}
					else
					{
						P_battery_discharge_ref = 0;
						if ((MYABS(P_battery_list[i] - P_battery_discharge_ref) < 1) && (MYABS(P_battery_list[i]) < 1))
						{
							result_pcs_list[i][3] = -9999;
							ZJ_Print[33] = 11;//24.1.13
						}
						if ((MstEn == 1) && (SubEn == 0))//23.9.18
						{
							SetCThreshold = MstCThreshold;
						}
						else
						{
							if ((MstEn == 0) && (SubEn == 1))
							{
								SetCThreshold = SubCThreshold;
							}
						}
						//24.2.1
						if (MYABS(P_battery_list[i] - P_battery_discharge_ref) < SetCThreshold)//if (MYABS(P_battery_list[i] - P_battery_discharge_ref) < 3)
						{
							pd_list[i] = 0;
							result_pcs_list[i][3] = -9999;
							ZJ_Print[33] = 12;//24.1.13
						}
						else
						{
							if ((MYABS(P_list[i] - P_battery_discharge_ref) < 1) && pd_list[i] < 3)
							{
								pd_list[i]++;
								result_pcs_list[i][3] = -9998;
							}
							pd_list[i] = 0;
							P_list[i] = P_battery_discharge_ref;
							result_pcs_list[i][3] = P_battery_discharge_ref;
						}
					}
				}
			}
		}
	}
	else
	{
		for (int i = 0; i < numb; i++)
		{
			result_pcs_list[i][3] = -3333;
		}
	}
}


static void SysQOperationControlFunction(void)
{

	if (AVCRunflag == 1)
	{
#if 1
		Q_linefixed = SysQ_Grid - Q_equipt;
		//ControlQ_En = 1;
		if ((RemoteModeFlag == 1) && (LocalModeFlag == 0))
		{
			if ((Q_Avc_Ref == -9999) && (V_Avc_Ref != -9999))
			{
				VAvcMode_flag = 1;
				QAvcMode_flag = 0;
			}
			else if ((Q_Avc_Ref != -9999) && (V_Avc_Ref == -9999))
			{
				VAvcMode_flag = 0;
				QAvcMode_flag = 1;
			}
			else
			{
				VAvcMode_flag = 0;
				QAvcMode_flag = 0;
				ControlQ_En = 0;
				ZJ_Print[20] = 8;//24.2.6
			}
			if (QAvcMode_flag == 1)
			{
				Qref_pcsincAvc = Q_Avc_Ref;
				QPI_EN = 0;
			}
			else
			{
				if (VAvcMode_flag == 1)
				{
					if (Kq_v != 0.0)
					{
						Qref = (V_Avc_Ref * V_Avc_Ref - SysBus_Grid * SysBus_Grid) * Kq_v;
#if Dvsc
						if (SysBus_Grid < (SysBus_GridDatm - SysBus_GridDeth))
						{
							Qref = ((SysBus_GridDatm - SysBus_GridDeth) - SysBus_Grid) * Kq_v;
						}
						else
						{
							if (((SysBus_GridDatm - SysBus_GridDeth) <= SysBus_Grid) && (SysBus_Grid <= (SysBus_GridDatm + SysBus_GridDeth)))
							{
								Qref = 0;
							}
							else
							{
								Qref = ((SysBus_GridDatm + SysBus_GridDeth) - SysBus_Grid) * Kq_v;
							}

						}
#endif
					}
					else
					{
						Qref = Qref_Old;
					}
					Qref = 1 * Qref;
					Qref_pcsincAvc = Qref + (Q_linefixed)+QBessAll_Dvc;
					if (Qref != 0.0)
					{
						Qref_Old = Qref;
					}
					QPI_EN = 0;
				}
			}
		}
		else if ((RemoteModeFlag == 0) && (LocalModeFlag == 1))
		{
			if ((Q_Avc_Ref == -9999) && (V_Avc_Ref != -9999))
			{
				VAvcMode_flag = 1;
				QAvcMode_flag = 0;
			}
			else if ((Q_Avc_Ref != -9999) && (V_Avc_Ref == -9999))
			{
				//Q_Avc_Ref = 1000;//T
				VAvcMode_flag = 0;
				QAvcMode_flag = 1;
			}
			else
			{
				VAvcMode_flag = 0;
				QAvcMode_flag = 0;
				ControlQ_En = 0;
				ZJ_Print[20] = 9;//24.2.6
			}
			if (QAvcMode_flag == 1)
			{
				if (Q_Avc_OldRef != Q_Avc_Ref)
				{
					Q_Avc_Ref = 1 * Q_Avc_Ref;
					Qref_pcsincAvc = Q_Avc_Ref;
					Q_Avc_OldRef = Q_Avc_Ref;
				}
				else
				{
					Q_Avc_Ref = 1 * Q_Avc_Ref;
					Qref_pcs = Q_Avc_Ref;
					VPI_EN = 0;
					QPI_EN = 1;
				}
			}
			else
			{
				if (VAvcMode_flag == 1)
				{
					if (V_Avc_OldRef != V_Avc_Ref)
					{
						if (Kq_v != 0.0)
						{
							Qref = (V_Avc_Ref * V_Avc_Ref - SysBus_Grid * SysBus_Grid) * Kq_v;
							Qref = 1 * Qref;
						}
						else
						{
							Qref = Qref_Old;
						}
						Qref_pcsincAvc = Qref + (Q_linefixed)+QBessAll_Dvc;
						if (Qref != 0.0)
						{
							Qref_Old = Qref;
						}

						V_Avc_OldRef = V_Avc_Ref;

					}
					else
					{
						VPI_EN = 1;
						QPI_EN = 1;
					}
				}
			}
		}
		else
		{
			ControlQ_En = 0;
			ZJ_Print[20] = 10;//24.2.6
		}


		if (VPI_EN == 1)
		{
			if (MYABS(V_Avc_Ref - SysBus_Grid) < VlotErr)
			{
				VdCountEn = 0;
				if (VdCount++ > 1)
				{
					VdCount = 0;
					VACPI_En = 0;
					VACPort = 0;
					VACPortExpect = 0;
					VPI_TempEk = 0;
					VPI_TempEkPre = 0;
					VPI_ErrorInte = 0;
					VPI_ErrorDiff = 0;
					VACPortOut = 0;
					if (Kq_v != 0.0)
					{
						Qref = (V_Avc_Ref * V_Avc_Ref - SysBus_Grid * SysBus_Grid) * Kq_v;
						Qref = 1 * Qref;
					}
					else
					{
						Qref = Qref_Old;
					}

					if (Qref != 0.0)
					{
						Qref_Old = Qref;
					}
				}
			}
			else
			{
				VdCount = 0;
				if (VdCountEn++ > 1)
				{
					VdCountEn = 0;
					VACPI_En = 1;
					VACPort = SysBus_Grid;
					VACPortExpect = V_Avc_Ref;
					VPI_pOutMax = VPI_pOutMaxSet;
					VPI_pOutMin = VPI_pOutMinSet;
				}
			}
			if (VACPI_En == 1)
			{
				VPI_TempEk = VACPortExpect - VACPort;
				VPI_ErrorDiff = VPI_TempEk - VPI_TempEkPre;
				VPI_ErrorInte += VPI_TempEk;
				VPI_TempEkPre = VPI_TempEk;
				VACPortOut = VPI_TempEk * VPI_tempKp + VPI_ErrorInte * VPI_tempKi + VPI_ErrorDiff * VPI_tempKcor;
				if (VACPortOut > VPI_pOutMax)
				{
					VACPortOut = VPI_pOutMax;
				}
				else
				{
					if (VACPortOut < VPI_pOutMin)
					{
						VACPortOut = VPI_pOutMin;
					}
				}
				Vref_pcsinc = VACPortOut + SysBus_Grid;
				if (MYABS(V_Avc_Ref) != 0)
				{
					if ((MYABS(Vref_pcsinc - V_Avc_Ref) / MYABS(V_Avc_Ref)) > overvThreshold) 
					{
						Vref_pcsinc = V_Avc_Ref;
					}
				}
				else
				{
					Vref_pcsinc = 0;
				}
				if (Kq_v != 0.0)
				{
					Qref = (Vref_pcsinc * Vref_pcsinc - SysBus_Grid * SysBus_Grid) * Kq_v;
					Qref = 1 * Qref;
				}
				else
				{
					Qref = Qref_Old;
				}

				if (Qref != 0.0)
				{
					Qref_Old = Qref;
				}

			}
			Qref_pcs = Qref + (Q_linefixed)+QBessAll_Dvc;
		}
		if (QPI_EN == 1) //V-Q
		{
			if (Qref_pcs == 0)
			{
				QACPI_En = 0;
				QACPort = 0;
				QACPortExpect = 0;
				QPI_TempEk = 0;
				QPI_TempEkPre = 0;
				QPI_ErrorInte = 0;
				QPI_ErrorDiff = 0;
				QACPortOut = 0;
				Qref_pcsincAvc = 0;
			}
			else
			{
#if QBessAll_SysDZ
				if (MYABS(Qref_pcs - (SysQ_Grid+ QBessAll_Dvc)) / MYABS(Qref_pcs) <= AvcErr)
#endif
#if QBessAll_DvcDZ
				if (MYABS(Qref_pcs - QBessAll_Dvc) / MYABS(Qref_pcs) <= AvcErr)//if (MYABS(Qref_pcs - QBessAll_Dvc) / MYABS(Qref_pcs) <= AvcErr)
#endif
				{
					QACPI_En = 0;
					QACPort = 0;
					QACPortExpect = 0;
					QPI_TempEk = 0;
					QPI_TempEkPre = 0;
					QPI_ErrorInte = 0;
					QPI_ErrorDiff = 0;
					QACPortOut = 0;
					Qref_pcsincAvc = Qref_pcs;
				}
				else
				{
					QACPI_En = 1;
#if QBessAll_SysDZ
					QACPort=(SysQ_Grid + QBessAll_Dvc);//2024.1.26修正 QACPort = SysQ_Grid; //QACPort = QBessAll_Dvc;
#endif
#if QBessAll_DvcDZ
					QACPort = QBessAll_Dvc; //QACPort = QBessAll_Dvc;
#endif	
					QACPortExpect = Qref_pcs;
					QPI_pOutMax = V_Qmax;
					QPI_pOutMin = V_Qmin;
				}
			}
			if (QACPI_En == 1)
			{
				QPI_TempEk = QACPortExpect - QACPort;
				QPI_ErrorDiff = QPI_TempEk - QPI_TempEkPre;
				QPI_ErrorInte += QPI_TempEk;
				QPI_TempEkPre = QPI_TempEk;

				if (QPI_TempEk != 0)
				{
					if (MYABS(QPI_ErrorInte) / MYABS(QPI_TempEk) > 0.15)//0.15、3
					{
						QPI_ErrorInte = 0;
					}

					if ((MYABS(QPI_ErrorDiff) * QPI_tempKcor) / MYABS(QPI_TempEk) > 0.15)
					{
						QPI_ErrorDiff = 0;
					}
				}

				QACPortOut = QPI_TempEk * QPI_tempKp + QPI_ErrorInte * QPI_tempKi + QPI_ErrorDiff * QPI_tempKcor;
				if (QACPortOut > QPI_pOutMax)
				{
					QACPortOut = QPI_pOutMax;
				}
				else
				{
					if (QACPortOut < QPI_pOutMin)
					{
						QACPortOut = QPI_pOutMin;
					}
				}
				Qref_pcsincAvc = QACPortOut + QBessAll_Dvc;
				if (MYABS(QACPortExpect) != 0)
				{
					if (MYABS(Qref_pcsincAvc - QACPortExpect) / MYABS(QACPortExpect) >= overqshootThreshold)
					{
						Qref_pcsincAvc = QACPortExpect;
					}
				}
				else
				{
					Qref_pcsincAvc = 0;
				}
			}
		}
#endif
	}
	if (PFCRunflag == 1)
	{
		PF_Avc_Ref = P_Pfc_Ref;
		Q_linefixed = SysQ_Grid - Q_equipt;
		if ((RemoteModeFlag == 1) && (LocalModeFlag == 0))
		{
			if (PF_Avc_Ref != -9999)
			{
				QPFAvcMode_flag = 1;
			}
			else
			{
				QPFAvcMode_flag = 0;
				//ControlQ_En = 0;
			}
			if (QPFAvcMode_flag == 1)
			{
				PBessAll_Sys2 = PBessAll_Sys * PBessAll_Sys;
				SysQ_Grid2 = SysQ_Grid * SysQ_Grid;
				Q_Fixed_GridRef2 = (PBessAll_Sys2 / PF_Avc_Ref) - PBessAll_Sys2;
				Q_Fixed_GridRef = SYS_sqrt(Q_Fixed_GridRef2);
				Qref_pcsincPF = Q_Fixed_GridRef;
				Qref_pcsincPfc = Qref_pcsincPF;
				QPI_EN = 0;//
			}
		}
		else if ((RemoteModeFlag == 0) && (LocalModeFlag == 1))
		{
			if (PF_Avc_Ref != -9999)
			{
				if (PF_Avc_OldRef != PF_Avc_Ref)
				{
					PBessAll_Sys2 = PBessAll_Sys * PBessAll_Sys;
					SysQ_Grid2 = SysQ_Grid * SysQ_Grid;
					Q_Fixed_GridRef2 = (PBessAll_Sys2 / PF_Avc_Ref) - PBessAll_Sys2;
					Q_Fixed_GridRef = SYS_sqrt(Q_Fixed_GridRef2);
					Qref_pcsincPF = Q_Fixed_GridRef;
					Qref_pcsincPfc = Qref_pcsincPF;
					Q_Avc_OldRef = Q_Avc_Ref;
					QPI_EN = 0;//
				}
				else
				{
					PBessAll_Sys2 = PBessAll_Sys * PBessAll_Sys;
					SysQ_Grid2 = SysQ_Grid * SysQ_Grid;
					Q_Fixed_GridRef2 = (PBessAll_Sys2 / PF_Avc_Ref) - PBessAll_Sys2;
					Q_Fixed_GridRef = SYS_sqrt(Q_Fixed_GridRef2);
					Qref_pcsincPF = Q_Fixed_GridRef;
					Qref_pcsincPfc = Qref_pcsincPF;
					Q_Avc_OldRef = Q_Avc_Ref;
					QPI_EN = 1;
				}
			}
			else
			{
				Qref_pcsincPF = 0;
				Qref_pcsincPfc = Qref_pcsincPF;
				//Qref_pcsinc = 0;//
			}
		}
	}

	if (DVSRunflag == 1)
	{
		SysBus_GridDatm = VrefVal;
		if (SysBus_Grid < (SysBus_GridDatm - Vsys_deathL))
		{
			Qref = ((SysBus_GridDatm - Vsys_deathL) - SysBus_Grid) * KVac;
		}
		else
		{
			if (((SysBus_GridDatm - Vsys_deathL) <= SysBus_Grid) && (SysBus_Grid <= (SysBus_GridDatm + Vsys_deathH)))
			{
				Qref = 0;
			}
			else
			{
				Qref = ((SysBus_GridDatm + Vsys_deathH) - SysBus_Grid) * KVac;
			}
		}
#if QYQcontrl
		if (Qref < 0)
		{
			Qref = (-1) * Qref;
			Qref_pcsincDvs = Qref + QBessAll_Dvc; //Qref_pcsinc = Qref + (Q_linefixed)+QBessAll_Dvc;
		}
#endif
		//Qref_pcsincDvs = Qref + QBessAll_Dvc; //Qref_pcsinc = Qref + (Q_linefixed)+QBessAll_Dvc;
	}

	if ((AVCRunflag == 1) && (PFCRunflag == 1) && (DVSRunflag == 1))
	{
		Qref_pcsinc = Qref_pcsincAvc + Qref_pcsincPfc + Qref_pcsincDvs;
	}
	else
	{
		if ((AVCRunflag == 1) && (PFCRunflag == 1) && (DVSRunflag == 0))
		{
			Qref_pcsinc = Qref_pcsincAvc + Qref_pcsincPfc;
		}
		else if ((AVCRunflag == 1) && (PFCRunflag == 0) && (DVSRunflag == 1))
		{
			Qref_pcsinc = Qref_pcsincAvc + Qref_pcsincDvs;
		}
		else if ((AVCRunflag == 0) && (PFCRunflag == 1) && (DVSRunflag == 1))
		{
			Qref_pcsinc = Qref_pcsincPfc + Qref_pcsincDvs;
		}
		else if ((AVCRunflag == 0) && (PFCRunflag == 0) && (DVSRunflag == 1))
		{
			Qref_pcsinc = Qref_pcsincDvs;
		}
		else if ((AVCRunflag == 1) && (PFCRunflag == 0) && (DVSRunflag == 0))
		{
			Qref_pcsinc = Qref_pcsincAvc;
		}
		else if ((AVCRunflag == 0) && (PFCRunflag == 1) && (DVSRunflag == 0))
		{
			Qref_pcsinc = Qref_pcsincPfc;
		}
		else
		{
			Qref_pcsinc = 0;
		}
	}

#if 1
	if (Qref_pcsinc == 0.0)
	{
		QvoutputFlag = 0;
	}
	else if (Qref_pcsinc < 0.0)
	{
		if (Qref_pcsinc <= Q_battery_charge_max_all)
		{
			Qref_pcsinc = Q_battery_charge_max_all;
		}
		QvoutputFlag = -1;
	}
	else
	{
		if (Qref_pcsinc >= Q_battery_discharge_max_all)
		{
			Qref_pcsinc = Q_battery_discharge_max_all;
		}
		QvoutputFlag = 1;
	}
#endif 
	AvcPowerDistributionFunction();
}

static void AvcPowerDistributionFunction(void)
{
	if ((ControlQ_En == 1) || (ControlQ_En == 2))
	{
		if (QvoutputFlag == -1)
		{
			qpower_need_all= Qref_pcsinc;
			//power_need_all = Qref_pcsinc;
			for (int i = 0; i < numb; i++)
			{
				if ((result_pcs_list[i][0] == 1.0) && (result_pcs_list[i][1] == 1.0) && (StartstopControlEn[i] == 0))
				{
					if (Q_battery_discharge_max_all == 0.0)
					{
						//log_msg("ChargeRun_Cap0");
						Q_battery_discharge_ref = 0;
						if ((MYABS(Q_battery_list[i] - Q_battery_discharge_ref) < 1) && (MYABS(Q_battery_list[i]) < 1))
						{
							result_pcs_list[i][4] = -9999;
						}
						if (MYABS(Q_battery_list[i] - Q_battery_discharge_ref) > 3)
						{
							if ((MYABS(Q_list[i] - Q_battery_discharge_ref) < 1) && qd_list[i] < 3)
							{
								qd_list[i]++;
								result_pcs_list[i][4] = -9998;
							}
							qd_list[i] = 0;
							Q_list[i] = Q_battery_discharge_ref;
							result_pcs_list[i][4] = Q_battery_discharge_ref;
						}
						else
						{
							qd_list[i] = 0;
							result_pcs_list[i][4] = -9999;
						}
					}
					else
					{
						if (ByAvgFlag == 0)
						{
							//Q_battery_discharge_ref = power_need_all * (Q_battery_discharge_max_list[i] / Q_battery_discharge_max_all);
							Q_battery_discharge_ref = qpower_need_all * (Q_battery_discharge_max_list[i] / Q_battery_discharge_max_all);
						}
						else
						{
							if (ByCapFlag == 0)
							{
								if (numb == 0)
								{
									Q_battery_discharge_ref = 0;
								}
								else
								{
									//Q_battery_discharge_ref = power_need_all / numb;
									Q_battery_discharge_ref = qpower_need_all / numb;
								}
							}
						}
						//Q_battery_discharge_ref = power_need_all * (Q_battery_discharge_max_list[i] / Q_battery_discharge_max_all);
						if ((MYABS(Q_battery_list[i] - Q_battery_discharge_ref) < 1) && (MYABS(Q_battery_list[i]) < 1))
						{
							result_pcs_list[i][4] = -9999;
						}
						if (MYABS(Q_battery_list[i] - Q_battery_discharge_ref) > 3)
						{
							if ((MYABS(Q_list[i] - Q_battery_discharge_ref) < 1) && qd_list[i] < 3)
							{
								qd_list[i]++;
								result_pcs_list[i][4] = -9998;
							}
							qd_list[i] = 0;
							Q_list[i] = Q_battery_discharge_ref;
							result_pcs_list[i][4] = Q_battery_discharge_ref;
						}
						else
						{
							qd_list[i] = 0;
							result_pcs_list[i][4] = -9999;
						}
					}
				}

			}

		}
		//********************************************************************************************************************************
		if (QvoutputFlag == 0)
		{
			for (int i = 0; i < numb; i++)
			{
				//StartstopControlEn[i] = 0;
				if ((result_pcs_list[i][0] == 1.0) && (result_pcs_list[i][1] == 1.0) && (StartstopControlEn[i] == 0))
				{
					Q_battery_charge_ref = 0;

					if (MYABS(Q_battery_list[i]) < 3)
					{
						qd_list[i] = 0;
						result_pcs_list[i][4] = -9999;
					}
					else
					{
						if (((MYABS(Q_list[i] - Q_battery_charge_ref) < 1)) && qd_list[i] < 3)
						{
							qd_list[i]++;
							result_pcs_list[i][4] = -9998;
						}
						qd_list[i] = 0;
						Q_list[i] = Q_battery_charge_ref;
						result_pcs_list[i][4] = Q_battery_charge_ref;
					}
				}
		}
	}
		//******************************************************************************************************************************
		if (QvoutputFlag == 1)
		{
			//power_need_all = Qref_pcsinc;
			qpower_need_all = Qref_pcsinc;
			for (int i = 0; i < numb; i++)
			{
				if ((result_pcs_list[i][0] == 1.0) && (result_pcs_list[i][1] == 1.0) && (StartstopControlEn[i] == 0))
				{
					if (Q_battery_charge_max_all != 0)
					{
						if (ByAvgFlag == 0)
						{
							//Q_battery_charge_ref = power_need_all * (Q_battery_charge_max_list[i] / Q_battery_charge_max_all);
							Q_battery_charge_ref = qpower_need_all * (Q_battery_charge_max_list[i] / Q_battery_charge_max_all);
						}
						else
						{
							if (ByCapFlag == 0)
							{
								if (numb == 0)
								{
									Q_battery_charge_ref = 0;
								}
								else
								{
									//Q_battery_charge_ref = power_need_all / numb;
									Q_battery_charge_ref = qpower_need_all / numb;
								}
							}
						}
						//	Q_battery_charge_ref = power_need_all * (Q_battery_charge_max_list[i] / Q_battery_charge_max_all);
						if ((MYABS(Q_battery_list[i] - Q_battery_charge_ref) < 1) && (MYABS(Q_battery_list[i]) < 1))
						{
							result_pcs_list[i][4] = -9999;
						}

						if (MYABS(Q_battery_list[i] - Q_battery_charge_ref) < 3)
						{
							qd_list[i] = 0;
							result_pcs_list[i][4] = -9999;
						}
						else
						{
							if ((MYABS(Q_list[i] - Q_battery_charge_ref) < 1) && qd_list[i] < 3)
							{
								qd_list[i]++;
								result_pcs_list[i][4] = -9998;
							}
							qd_list[i] = 0;
							Q_list[i] = Q_battery_charge_ref;
							result_pcs_list[i][4] = Q_battery_charge_ref;
						}
					}

					else
					{
						Q_battery_charge_ref = 0;
						if ((MYABS(Q_battery_list[i] - Q_battery_charge_ref) < 1) && (MYABS(Q_battery_list[i]) < 1))
						{
							result_pcs_list[i][4] = -9999;
						}
						if (MYABS(Q_battery_list[i] - Q_battery_charge_ref) < 3)
						{
							qd_list[i] = 0;
							result_pcs_list[i][4] = -9999;
						}
						else
						{
							if ((MYABS(Q_list[i] - Q_battery_charge_ref) < 1) && qd_list[i] < 3)
							{
								qd_list[i]++;
								result_pcs_list[i][4] = -9998;
							}
							qd_list[i] = 0;
							Q_list[i] = Q_battery_charge_ref;
							result_pcs_list[i][4] = Q_battery_charge_ref;
						}
					}
				}
}
			}

	}
	else
	{
		for (int i = 0; i < numb; i++)        
		{
			result_pcs_list[i][4] = -3333;
		}
	}

}


static void DispatchFunction(RTCC_HANDLE rtcc)
{
	if ((MstEn == 1) && (SubEn == 0))
	{
		for (int i = 0; i < numb; i++)
		{

			if ((ControlP_En == 1) && ((AGCRunflag == 1) && (PFMRunflag == 0) && (Ispe == 0) && (P_Agc_Ref == -9999)))
			{
				APP_setRtccSignalFloat32(rtcc, APP_SIGNAL_YT, PMS1_Pref + (i * 2), -9999);
			}
			else
			{
				if ((result_pcs_list[i][3] != -9998) && (result_pcs_list[i][3] != -9999) && (result_pcs_list[i][3] != -3333))
				{
					APP_setRtccSignalFloat32(rtcc, APP_SIGNAL_YT, PMS1_Pref + (i * 2), result_pcs_list[i][3]);
#if Ref
#if ZJNewPK2
					if (SYS_getRtccSecondPts(rtcc) < 80)//if (TestRunCountCal[i][15]++ > TestDelTime)
					{
						uint32_t sec;
						uint32_t msec;
						SYS_DATE date;
						SYS_getTime(&sec, &msec, NULL);
						msec /= 1000000;
						SYS_time2Date(sec, &date);

						DBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
						DBG_PRINTF("#%d号PMS，主控有功下发指令=%f,频率值=%f,计算标记=%d,进入前的指令=%f,P0True=%f,xflag=%d，TsetSysF=%f,测试模式标记%d,测试模式状态=%d\n", i + 1, result_pcs_list[i][3], Fsyscal, P_Agc_RefRpfmflag, P_Agc_RefRmOld, P0True, xflag, TsetSysF, TestMode, TestModeRunFlag);
						DBG_PRINTF("原始指令:AGVC_P=%f,AGVC_Q=%f\n", P_Agc_Ref_Orig, Q_Avc_Ref_Orig);
						DBG_PRINTF("主控：总Pref_pcs=%f,F_Pmax=%f,F_Pmin=%f,Lfds=%d,一次Pref_pcsPfm=%f,调度Pref_pcsAgc=%f,一次调频使能=%d,本侧状态=%d,本侧标记=%d\n", Pref_pcs, F_Pmax, F_Pmin, Lfds, Pref_pcsPfm, P_Agc_Ref, Operation_section, SC_Statu, SC_StatuFlag);
						DBG_PRINTF("对侧：硬件故障=%d,通讯故障=%d,检修=%d,本侧开=%d,本侧关=%d\n", CntlrInfoOs[1], CntlrInfoOs[2], CntlrInfoOs[3], GooseCtrlFlag_O, GooseCtrlFlag_S);
						DBG_PRINTF("对侧：阶跃控制=%d,增步长=%d,减步长=%d,爬坡步长=%f,退坡步长=%f,主控阈值=%f\n", PowerStepEn, IncrStepFlag, RedcStepFlag, IncrStep, RedcStep, MstCThreshold);
						SDBG_PRINTF("考核点：有功=%f，无功=%f，电压=%f，频率=%f，站用电=%f\n", PBessAll_Sys, SysQ_Grid, SysBus_Grid, Fsyscal, P_Load);
						if (MMSReadRun > 0)
						{
							MMSCountSetCom = 0;
							if (MMSCountSet == 0)
							{
								MMSCountSet = 1;
								SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
								SYS_printfLogFile(RunLogFile, "MMS链接正常=%d\n", MMSCountSet);
							}

							MMSDBG_PRINTF("MMS链接正常，当前链接数=%d\n", MMSReadRun);
						}
						else
						{
							MMSCountSet = 0;
							if (MMSCountSetCom == 0)
							{
								MMSCountSetCom = 1;
								SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
								SYS_printfLogFile(RunLogFile, "MMS链接不正常=%d\n", MMSCountSetCom);
							}

							MMSDBG_PRINTF("MMS链接不正常，当前链接数=%d\n", MMSReadRun);
						}
						TestRunCountCal[i][15] = 0;
					}
#endif
#endif
				}
			}

			if ((ControlQ_En == 1) && (AVCRunflag == 1) && (V_Avc_Ref == -9999) && (Q_Avc_Ref == -9999))
			{
				//SYS_setRtccMOValue(rtcc, PMS1_QrefMO + (i * 2), -9999);
				//SYS_setRtccMOValue(rtcc, PMS1_Qref + (i * 2), -9999);
				APP_setRtccSignalFloat32(rtcc, APP_SIGNAL_YT, PMS1_Qref + (i * 2), -9999);
			}
			else
			{
				if ((result_pcs_list[i][4] != -9998) && (result_pcs_list[i][4] != -9999) && (result_pcs_list[i][4] != -3333))
				{
					//SYS_setRtccMOValue(rtcc, PMS1_QrefMO + (i * 2), result_pcs_list[i][4]);
					//SYS_setRtccMOValue(rtcc, PMS1_Qref + (i * 2), result_pcs_list[i][4]);
					APP_setRtccSignalFloat32(rtcc, APP_SIGNAL_YT, PMS1_Qref + (i * 2), result_pcs_list[i][4]);
#if Ref
					if (SYS_getRtccSecondPts(rtcc) < 80)//if (TestRunCountCal[i][9]++ > TestDelTime)
					{
						uint32_t sec;
						uint32_t msec;
						SYS_DATE date;
						SYS_getTime(&sec, &msec, NULL);
						msec /= 1000000;
						SYS_time2Date(sec, &date);
						QDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
						QDBG_PRINTF("主控：Q_Avc_Ref=%f,V_Avc_Ref=%f,AVC=%d,本侧状态=%d,本侧标记=%d\n", Q_Avc_Ref, V_Avc_Ref,AVCRunflag, SC_Statu, SC_StatuFlag);
						//主子合一的版本暂时未更新-无功阶跃功能
						//QDBG_PRINTF("主控：Q_Avc_Ref=%f,V_Avc_Ref=%f,无功Ref=%f,AVC=%d,本侧状态=%d,本侧标记=%d\n", Q_Avc_Ref, V_Avc_Ref, Qref_pcsincRef, AVCRunflag, SC_Statu, SC_StatuFlag);
						//QDBG_PRINTF("无功：阶跃控制=%d,增步长=%d,减步长=%d,爬坡步长=%f,退坡步长=%f,主控阈值=%f\n", QPowerStepEn, QIncrStepFlag, QRedcStepFlag, QIncrStep, QRedcStep, MstCThreshold);
						QDBG_PRINTF("#%d号PCS，协控无功下发指令=%f\n", i + 1, result_pcs_list[i][4]);
						//TestRunCountCal[i][9] = 0;
					}
#endif
				}

			}
		}
	}
	if ((MstEn == 0) && (SubEn == 1))
	{
		if (SYS_getRtccSecondPts(rtcc) < 80)
		{
			uint32_t sec;
			uint32_t msec;
			SYS_DATE date;
			SYS_getTime(&sec, &msec, NULL);
			msec /= 1000000;
			SYS_time2Date(sec, &date);

			DBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
			DBG_PRINTF("子控：接收指令：P_Agc_Ref=%f,Q_Avc_Ref=%f,手动=%d,主站=%d\n", P_Agc_Ref, Q_Avc_Ref, RecEMSEn, RecAGCEn);
			SDBG_PRINTF("考核点：有功=%f，无功=%f，电压=%f，频率=%f，站用电=%f\n", PBessAll_Sys, SysQ_Grid, SysBus_Grid, Fsyscal, P_Load);
			if (MMSReadRun > 0)
			{
				MMSDBG_PRINTF("MMS链接正常，当前链接数=%d\n", MMSReadRun);
			}
			else
			{
				MMSDBG_PRINTF("MMS链接不正常，当前链接数=%d\n", MMSReadRun);
			}
		}
		for (int i = 0; i < numb; i++)
		{
			if ((result_pcs_list[i][3] == -7777) || (result_pcs_list[i][3] == -8888))
			{
				if (result_pcs_list[i][3] == -7777)
				{
					if (result_pcs_list[i][3] != result_pcsold_list[i][3])
					{
						 APP_setRtccSignalInt32(rtcc, APP_SIGNAL_YK, PCS1_SST + (i * 1), 1); ////SYS_setRtccMOValue(rtcc, PCS1_SSTMO + (i * 3), 1);;   //start--FFAA--1
						result_pcsold_list[i][3] = result_pcs_list[i][3];
					}
					else
					{
						APP_updateRtccSignalInt32(rtcc, APP_SIGNAL_YK, PCS1_SST + (i * 1), 1, 0);//SYS_setRtccMOValue(rtcc, PCS1_SSTMO + (i * 3), 1); //
					}
				}
				else
				{
					if (result_pcs_list[i][3] != result_pcsold_list[i][3])
					{
						APP_setRtccSignalInt32(rtcc, APP_SIGNAL_YK, PCS1_SST + (i * 1), 0); //SYS_setRtccMOValue(rtcc, PCS1_SSTMO +(i*3) , 0);   //stop--FF55--0 //104也是通过系统MO出去，需要设置关联
						result_pcsold_list[i][3] = result_pcs_list[i][3];
					}
					else
					{
						APP_updateRtccSignalInt32(rtcc, APP_SIGNAL_YK, PCS1_SST + (i * 1), 0, 0);
					}
				}
#if Ref
				if (SYS_getRtccSecondPts(rtcc) < 80)//if (TestRunCountCal[i][15]++ > TestDelTime)
				{
					uint32_t sec;
					uint32_t msec;
					SYS_DATE date;
					SYS_getTime(&sec, &msec, NULL);
					msec /= 1000000;
					SYS_time2Date(sec, &date);
					PCSSTRefDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
					PCSSTRefDBG_PRINTF("#%dPCS,启停下发指令=%f\n", i + 1, result_pcs_list[i][3]);
					TestDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
					TestDBG_PRINTF("总#%dPCS,目标=%f,dis=%f,char=%f,Flag=%d\n", numb, power_need_all, P_battery_discharge_max_all, P_battery_charge_max_all, ZJ_Print[33]);
					TestDBG_PRINTF("目标运行=%d,Refinc=%f,Refincref=%f\n",  ZJ_Print[32], Pref_pcsinc, Pref_pcsincRef);

				}
#endif

			}
			else
			{
				if (ControlP_En == 1)//if ((ControlP_En == 1) || (ControlP_En == 2))
				{
					if ((result_pcs_list[i][3] != -9998) && (result_pcs_list[i][3] != -9999) && (result_pcs_list[i][3] != -7777) && (result_pcs_list[i][3] != -8888) && (result_pcs_list[i][3] != -3333))
					{
						if (result_pcs_list[i][3] != result_pcsold_list[i][3])
						{
							APP_setRtccSignalFloat32(rtcc, APP_SIGNAL_YT, PCS1_Pref + (i * 2), result_pcs_list[i][3]);   //SYS_setRtccMOValue(rtcc, PCS1_Pref + (i * 2), result_pcs_list[i][3]);
							result_pcsold_list[i][3] = result_pcs_list[i][3];
						}
						else
						{
							APP_updateRtccSignalFloat32(rtcc, APP_SIGNAL_YT, PCS1_Pref + (i * 2), result_pcs_list[i][3], 0);
						}

#if Ref
						if (SYS_getRtccSecondPts(rtcc) < 80)//if (TestRunCountCal[i][15]++ > TestDelTime)
						{
							uint32_t sec;
							uint32_t msec;
							SYS_DATE date;
							SYS_getTime(&sec, &msec, NULL);
							msec /= 1000000;
							SYS_time2Date(sec, &date);
							PCSPRefDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
							PCSPRefDBG_PRINTF("#%dPCS,有功功率下发指令=%f,P=%f\n", i + 1, result_pcs_list[i][3], P_battery[i]);
							TestDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
							TestDBG_PRINTF("总#%dPCS,目标=%f,dis=%f,char=%f,Flag=%d\n", numb, power_need_all, P_battery_discharge_max_all, P_battery_charge_max_all, ZJ_Print[33]);
							TestDBG_PRINTF("闭锁=%d\n", ZJ_Print[31]);
							TestDBG_PRINTF("AGC=%d,AVC=%d,PFM=%d\n", AGCRunflag, AVCRunflag, PFMRunflag);
						}
#endif
					}
					else
					{
						if (SYS_getRtccSecondPts(rtcc) < 80)//if (TestRunCountCal[i][15]++ > TestDelTime)
						{
							uint32_t sec;
							uint32_t msec;
							SYS_DATE date;
							SYS_getTime(&sec, &msec, NULL);
							msec /= 1000000;
							SYS_time2Date(sec, &date);
							PCSPRefDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
							PCSPRefDBG_PRINTF("#%dPCS,Pref=%f,P=%f\n", i + 1, result_pcs_list[i][3], P_battery[i]);
						}
					}
				}

				if (ControlQ_En == 1)//if ((ControlQ_En == 1) || (ControlQ_En == 2))
				{
					if (StartstopControlEn[i] != 1)
					{
						if ((result_pcs_list[i][4] != -9998) && (result_pcs_list[i][4] != -9999) && (result_pcs_list[i][4] != -7777) && (result_pcs_list[i][4] != -8888) && (result_pcs_list[i][4] != -3333))
						{
							if (result_pcs_list[i][4] != result_pcsold_list[i][4])
							{
								APP_setRtccSignalFloat32(rtcc, APP_SIGNAL_YT, PCS1_Qref + (i * 2), result_pcs_list[i][4]);   // SYS_setRtccMOValue(rtcc, PCS1_Qref + (i * 2), result_pcs_list[i][4]);   //Qerf
								result_pcsold_list[i][4] = result_pcs_list[i][4];
							}
							else
							{
								APP_updateRtccSignalFloat32(rtcc, APP_SIGNAL_YT, PCS1_Qref + (i * 2), result_pcs_list[i][4], 0);
							}

#if Ref
							if (SYS_getRtccSecondPts(rtcc) < 80)//if (TestRunCountCal[i][15]++ > TestDelTime)
							{
								uint32_t sec;
								uint32_t msec;
								SYS_DATE date;
								SYS_getTime(&sec, &msec, NULL);
								msec /= 1000000;
								SYS_time2Date(sec, &date);
								PCSQRefDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
								PCSQRefDBG_PRINTF("#%dPCS,无功功率下发指令=%f,Q=%f,Q_En=%d,标记=%d\n", i + 1, result_pcs_list[i][4], Q_battery[i], ControlQ_En, ZJ_Print[20]);
								PCSQRefDBG_PRINTF("#%dPCS,SSCL==%d,SL标记=%d\n", i + 1, StartstopControlEn[i], ZJ_Printl[i][21]);
							}
#endif
						}
						else
						{
							if (SYS_getRtccSecondPts(rtcc) < 80)//if (TestRunCountCal[i][15]++ > TestDelTime)
							{
								uint32_t sec;
								uint32_t msec;
								SYS_DATE date;
								SYS_getTime(&sec, &msec, NULL);
								msec /= 1000000;
								SYS_time2Date(sec, &date);
								PCSQRefDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
								PCSQRefDBG_PRINTF("#%dPCS,Qref=%f,Q=%f,Q_En=%d,标记=%d\n", i + 1, result_pcs_list[i][4], Q_battery[i], ControlQ_En, ZJ_Print[20]);
								PCSQRefDBG_PRINTF("#%dPCS,SSCL==%d,SL标记=%d\n", i + 1, StartstopControlEn[i], ZJ_Printl[i][21]);
							}
						}
					}
				}
				else
				{
					if (SYS_getRtccSecondPts(rtcc) < 80)//if (TestRunCountCal[i][15]++ > TestDelTime)
					{
						uint32_t sec;
						uint32_t msec;
						SYS_DATE date;
						SYS_getTime(&sec, &msec, NULL);
						msec /= 1000000;
						SYS_time2Date(sec, &date);
						PCSQRefDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
						PCSQRefDBG_PRINTF("#%dPCS,Qref=%f,Q=%f,Q_En=%d,标记=%d\n", i + 1, result_pcs_list[i][4], Q_battery[i],  ControlQ_En, ZJ_Print[20]);
						PCSQRefDBG_PRINTF("#%dPCS,SSCL==%d,SL标记=%d\n", i + 1, StartstopControlEn[i], ZJ_Printl[i][21]);
					}

				}
			}
		}
	}
}


static void DataInteraction(RTCC_HANDLE rtcc)
{
	if ((MstEn == 1) && (SubEn == 0))
	{
		SYS_setRtccMOValue(rtcc, ScstatuYXMO, SC_Statu);
		SYS_setRtccMOValue(rtcc, HwfatYXMO, CntlrInfo[0]);
		SYS_setRtccMOValue(rtcc, ComfatYXMO, CntlrInfo[1]);
		for (int i = 0; i < numb; i++)
		{
			SYS_setRtccMOValue(rtcc, PMS1_PrefMO + ((PMS2_PrefMO - PMS1_PrefMO) * i), APP_getSignalFloat32(APP_SIGNAL_YT, PMS1_Pref + ((PMS2_Pref - PMS1_Pref) * i)));
			SYS_setRtccMOValue(rtcc, PMS1_QrefMO + ((PMS2_QrefMO - PMS1_QrefMO) * i), APP_getSignalFloat32(APP_SIGNAL_YT, PMS1_Qref + ((PMS2_Qref - PMS1_Qref) * i)));
		}
	}
	else
	{
		if ((MstEn == 0) && (SubEn == 1))
		{
			if (RunSSTRef != 0)
			{
				if (SC_Switch != 0)
				{
					//子到主
					SYS_setRtccMOValue(rtcc, PMS1_PMO + (SubNunber - 1) * 7, PBessAll_Dvc);//P
					SYS_setRtccMOValue(rtcc, PMS1_QMO + (SubNunber - 1) * 7, QBessAll_Dvc);//Q
					SYS_setRtccMOValue(rtcc, PMS1_ChargecabMO + (SubNunber - 1) * 7, P_battery_charge_max_all);//充电
					SYS_setRtccMOValue(rtcc, PMS1_DischargecabMO + (SubNunber - 1) * 7, P_battery_discharge_max_all);//放电
					SYS_setRtccMOValue(rtcc, PMS1_MaxIncreasableQMO + (SubNunber - 1) * 7, Q_battery_charge_max_all);//可增
					SYS_setRtccMOValue(rtcc, PMS1_MaxDecreasableQMO + (SubNunber - 1) * 7, Q_battery_discharge_max_all);//可减
					SYS_setRtccMOValue(rtcc, PMS1_SOCMO + (SubNunber - 1) * 7, EqSocMearAll);//soc
					ZJ_Print[31] = 1;
				}
				else
				{
					SYS_setRtccMOValue(rtcc, PMS1_PMO + (SubNunber - 1) * 7, PBessAll_Dvc);//P
					SYS_setRtccMOValue(rtcc, PMS1_QMO + (SubNunber - 1) * 7, QBessAll_Dvc);//Q
					SYS_setRtccMOValue(rtcc, PMS1_ChargecabMO + (SubNunber - 1) * 7, 0);//充电
					SYS_setRtccMOValue(rtcc, PMS1_DischargecabMO + (SubNunber - 1) * 7, 0);//放电
					SYS_setRtccMOValue(rtcc, PMS1_MaxIncreasableQMO + (SubNunber - 1) * 7, 0);//可增
					SYS_setRtccMOValue(rtcc, PMS1_MaxDecreasableQMO + (SubNunber - 1) * 7, 0);//可减
					SYS_setRtccMOValue(rtcc, PMS1_SOCMO + (SubNunber - 1) * 7, EqSocMearAll);//soc
					ZJ_Print[31] = 2;
				}
			
			}
			else
			{
				SYS_setRtccMOValue(rtcc, PMS1_PMO + (SubNunber - 1) * 7, PBessAll_Dvc);//P
				SYS_setRtccMOValue(rtcc, PMS1_QMO + (SubNunber - 1) * 7, QBessAll_Dvc);//Q
				SYS_setRtccMOValue(rtcc, PMS1_ChargecabMO + (SubNunber - 1) * 7, 0);//充电
				SYS_setRtccMOValue(rtcc, PMS1_DischargecabMO + (SubNunber - 1) * 7, 0);//放电
				SYS_setRtccMOValue(rtcc, PMS1_MaxIncreasableQMO + (SubNunber - 1) * 7, 0);//可增
				SYS_setRtccMOValue(rtcc, PMS1_MaxDecreasableQMO + (SubNunber - 1) * 7, 0);//可减
				SYS_setRtccMOValue(rtcc, PMS1_SOCMO + (SubNunber - 1) * 7, EqSocMearAll);//soc
				ZJ_Print[31] = 3;
			}
			
			for (int i = 0; i < numb; i++)
			{
				SYS_setRtccMOValue(rtcc, PCS1_SSTMO + (3 * i), APP_getSignalInt32(APP_SIGNAL_YK, PCS1_SST + (1 * i)));//st
				SYS_setRtccMOValue(rtcc, PCS1_PrefMO + (3 * i), APP_getSignalFloat32(APP_SIGNAL_YT, PCS1_Pref + (2 * i)));//p
				SYS_setRtccMOValue(rtcc, PCS1_QrefMO + (3 * i), APP_getSignalFloat32(APP_SIGNAL_YT, PCS1_Qref + (2 * i)));//q
			}




		}
	}
#if 1
	//上送给调度遥测
	APP_setSignalFloat32(APP_SIGNAL_YC, StationD_Chargecab, P_battery_charge_max_all);//AGC实时调节下限==整站最大总充电能力
	APP_setSignalFloat32(APP_SIGNAL_YC, StationD_Dischargecab, P_battery_discharge_max_all);//AGC实时调节上限=整站最大总放电能力
	APP_setSignalFloat32(APP_SIGNAL_YC, StationD_MaxIncreasableQ, Q_battery_charge_max_all);//整站可增无功
	APP_setSignalFloat32(APP_SIGNAL_YC, StationD_MaxDecreasableQ, Q_battery_discharge_max_all);//整站可减无功
	APP_setSignalFloat32(APP_SIGNAL_YC, StationD_EqSocMearAll, EqSocMearAll);//整站SOC量测
	APP_setSignalFloat32(APP_SIGNAL_YC, StationD_ChargeTimemax, ChargeTimemax);//整站最大充电时间
	APP_setSignalFloat32(APP_SIGNAL_YC, StationD_DisChargeTimemax, DisChargeTimemax);//整站最大放电时间
	APP_setSignalFloat32(APP_SIGNAL_YC, StationD_PBessAll_Dvc, PBessAll_Dvc);//整站总有功出力
	APP_setSignalFloat32(APP_SIGNAL_YC, StationD_QBessAll_Dvc, QBessAll_Dvc);//整站总无功出力
	if (P_Agc_Ref != -9999)
	{
		APP_setSignalFloat32(APP_SIGNAL_YC, StationD_PAgc_Ref, P_Agc_Ref);
	}
#if 0
	if (Pref_SemCal != -9999)
	{
		APP_setSignalFloat32(APP_SIGNAL_YC, StationD_Pfm_Ref, Pref_SemCal);
	}
#endif
	APP_setSignalFloat32(APP_SIGNAL_YC, StationD_Pfm_Ref, Pref_pcsPfm);

	
	
	if ((PowerStepEn == 1) && ((FregEn == 0)))
	{
		if (Pref_pcsincRef != -9999)
		{
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_Pref_pcsinc, Pref_pcsincRef);
		}
	}
	else
	{
		if (Pref_pcsinc != -9999)
		{
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_Pref_pcsinc, Pref_pcsinc);
		}
	}
	APP_setSignalFloat32(APP_SIGNAL_YC, StationD_QAvc_RefQY, Q_Avc_Ref);
#endif

#if 1
#define LIMIT_AO_VALUE(a) do { (a) = (a) < 0 ? 0 : (a); (a) = (a) > 16 ? 16 : (a); } while(0)
	//Rate = (20ma - 4mA) / (52Hz - 48Hz)
	PfmuFRate = 16 / (PfmuFMax - PfmuFMin);
	PfmuPRate =  16/(PfmuPMax - PfmuPMin) ;
	PfmuPPRate = 16.0 / (200000 - (-200000));


	if (SC_Statu != 0)
	{
		//A相频率
		FsysAcalPmu = (FsysAcal - PfmuFMin) * PfmuFRate;
		LIMIT_AO_VALUE(FsysAcalPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Fre_MO, FsysAcalPmu);//Pmu_Fre_MO-A相频率

		//B相频率
		FsysBcalPmu = (FsysBcal - PfmuFMin) * PfmuFRate;
		LIMIT_AO_VALUE(FsysBcalPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Pref_load_MO, FsysBcalPmu);//Pmu_Pref_load_MO-B相频率

		//C相频率
		FsysCcalPmu = (FsysCcal - PfmuFMin) * PfmuFRate;
		LIMIT_AO_VALUE(FsysCcalPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Vlot_MO, FsysCcalPmu);//Pmu_Vlot_MO-C相频率

		//中心点频率 y = ax + b
		FsyscalPmu = (Fsyscal - PfmuFMin) * PfmuFRate;
		LIMIT_AO_VALUE(FsysCcalPmu);

		//系统功率
		PBessAll_SysPmu = (PBessAll_Sys - (-200000)) * PfmuPPRate;
		LIMIT_AO_VALUE(PBessAll_SysPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Qref_MO, PBessAll_SysPmu);//PBessAll_SysPmu-考核点功率

		//AGC返回值
		P_Agc_RefPmu = (P_Agc_Ref - (-200000)) * PfmuPPRate;
		LIMIT_AO_VALUE(P_Agc_RefPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Ppcs_MO, P_Agc_RefPmu);//Pmu_Ppcs_MO-agc返回

		//一次调频返回值
		Pref_SemCalPmu = (Pref_SemCal - PfmuPMin) * PfmuPRate;
		LIMIT_AO_VALUE(Pref_SemCalPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Qpcs_MO, Pref_SemCalPmu);//Pmu_Qpcs_MO-一次调频返回

		//总指令返回值
		Pref_pcsincPmu = (Pref_pcsinc - (-200000)) * PfmuPPRate;
		LIMIT_AO_VALUE(Pref_pcsincPmu);
		SYS_setRtccMOValue(rtcc, PMS13_SOCMO, Pref_pcsincPmu);//PMS13_SOCMO-总指令返回
	}
	else
	{
		//A相频率
		FsysAcalPmu = (0 - PfmuFMin) * PfmuFRate;
		LIMIT_AO_VALUE(FsysAcalPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Fre_MO, FsysAcalPmu);//Pmu_Fre_MO-A相频率

		//B相频率
		FsysBcalPmu = (0 - PfmuFMin) * PfmuFRate;
		LIMIT_AO_VALUE(FsysBcalPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Pref_load_MO, FsysBcalPmu);//Pmu_Pref_load_MO-B相频率

		//C相频率
		FsysCcalPmu = (0 - PfmuFMin) * PfmuFRate;
		LIMIT_AO_VALUE(FsysCcalPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Vlot_MO, FsysCcalPmu);//Pmu_Vlot_MO-C相频率

		//中心点频率 y = ax + b
		FsyscalPmu = (0 - PfmuFMin) * PfmuFRate;
		LIMIT_AO_VALUE(FsysCcalPmu);

		//系统功率
		PBessAll_SysPmu = (0 - (-200000)) * PfmuPPRate;
		LIMIT_AO_VALUE(PBessAll_SysPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Qref_MO, PBessAll_SysPmu);//PBessAll_SysPmu-考核点功率

		//AGC返回值
		P_Agc_RefPmu = (0 - (-200000)) * PfmuPPRate;
		LIMIT_AO_VALUE(P_Agc_RefPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Ppcs_MO, P_Agc_RefPmu);//Pmu_Ppcs_MO-agc返回

		//一次调频返回值
		Pref_SemCalPmu = (0 - PfmuPMin) * PfmuPRate;
		LIMIT_AO_VALUE(Pref_SemCalPmu);
		SYS_setRtccMOValue(rtcc, Pmu_Qpcs_MO, Pref_SemCalPmu);//Pmu_Qpcs_MO-一次调频返回

		//总指令返回值
		Pref_pcsincPmu = (0 - (-200000)) * PfmuPPRate;
		LIMIT_AO_VALUE(Pref_pcsincPmu);
		SYS_setRtccMOValue(rtcc, PMS13_SOCMO, Pref_pcsincPmu);//PMS13_SOCMO-总指令返回
	}
#if 0
	//AGC返回值
	P_Agc_RefPmu =(P_Agc_Ref- (-200000)) * PfmuPPRate;
	LIMIT_AO_VALUE(P_Agc_RefPmu);
	SYS_setRtccMOValue(rtcc, Pmu_Ppcs_MO, P_Agc_RefPmu);//Pmu_Ppcs_MO-agc返回

	//一次调频返回值
	Pref_SemCalPmu = (Pref_SemCal- PfmuPMin) * PfmuPRate;
	LIMIT_AO_VALUE(Pref_SemCalPmu);
	SYS_setRtccMOValue(rtcc, Pmu_Qpcs_MO, Pref_SemCalPmu);//Pmu_Qpcs_MO-一次调频返回

	//总指令返回值
	Pref_pcsincPmu = (Pref_pcsinc- (-200000)) * PfmuPPRate;
	LIMIT_AO_VALUE(Pref_pcsincPmu);
	SYS_setRtccMOValue(rtcc, PMS13_SOCMO, Pref_pcsincPmu);//PMS13_SOCMO-总指令返回
#endif
	if (gRtccCnt % 50 == 0)
	{
		uint32_t sec;
		uint32_t msec;
		SYS_DATE date;
		SYS_getTime(&sec, &msec, NULL);
		msec /= 1000000;
		SYS_time2Date(sec, &date);
		PfmDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
		PfmDBG_PRINTF("FN：FA=%f，FAm=%f,FB=%f，FBm=%f，FC=%f，FCm=%f\n", FsysAcal, FsysAcalPmu, FsysBcal, FsysBcalPmu, FsysCcal, FsysCcalPmu);
		PfmDBG_PRINTF("F：F=%f，Fm=%f\n", Fsyscal, FsyscalPmu);
		PfmDBG_PRINTF("Psys：P=%f，Pm=%f\n", PBessAll_Sys, PBessAll_SysPmu);
		PfmDBG_PRINTF("Ref：Pagc=%f，Pagcm=%f\n", P_Agc_Ref, P_Agc_RefPmu);
		PfmDBG_PRINTF("Ref：Pf=%f，Pfm=%f\n", Pref_SemCal, Pref_SemCalPmu);
		PfmDBG_PRINTF("Ref：Ps=%f，Psm=%f\n", Pref_pcsinc, Pref_pcsincPmu);  

		PfmdzDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
		PfmdzDBG_PRINTF("PfmuFMax=%f，PfmuFMin=%f,PfmuPMax=%f,PfmuPMin=%f\n", PfmuFMax, PfmuFMin, PfmuPMax, PfmuPMin);
		PfmdzDBG_PRINTF("PfmuFRate=%f，PfmuPRate=%f,PfmuPPRatee=%f,CdpFlag=%d\n", PfmuFRate, PfmuPRate, PfmuPPRate, CdpFlag);

		PfmrunDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
		PfmrunDBG_PRINTF("F=%f，Hz/s=%f，Fflag=%d,Ppfm=%f\n", Fsyscal, F_ErrorDiff, Operation_section, Pref_pcsPfm);
		PfmrunDBG_PRINTF("F=%f,计算标记=%d,进入前的指令=%f,P0True=%f,xflag=%d\n", Fsyscal, P_Agc_RefRpfmflag, P_Agc_RefRmOld, P0True, xflag);
		PfmrunDBG_PRINTF("Pref_AgcCal=%f,Pref_SemCal=%f,DeltAgcCal_Ref=%f,DeltSemCal_Ref=%f,xflag=%d\n", Pref_AgcCal, Pref_SemCal, DeltAgcCal_Ref, DeltSemCal_Ref, xflag);
	    
		GlBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
		GlBG_PRINTF("F=%f，%gHz/s，Dp=%f,DecFlag=%d,DecFlagFX=%d,BS=%d\n", Fsyscal, F_ErrorDiff, DeltPF, DecFlag, DecFlagFX, YCBDZ);
		//GlBG_PRINTF("PAgc=%f,Dp=%f,Pref_pcs=%f,P0True=%f,Psys=%f,xflag=%d\n",  Pref_AgcCal, DeltPF, Pref_pcsinc, P0TrueRef, PBessAll_Sys, xflag);//独立储能并网点
		GlBG_PRINTF("PAgc=%f,Dp=%f,Pref_pcs=%f,P0True=%f,Psysdvc=%f,xflag=%d\n", Pref_AgcCal, DeltPF, Pref_pcsinc, P0TrueRef, PBessAll_Dvc, xflag);//配储在集电线有功和
		
		Pfm1DBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
		Pfm1DBG_PRINTF("PAgc=%f,F=%f,P_SemCal=%f,P_pcs=%f,Psysdvc=%f,xflag=%d,BS=%d\n", Pref_AgcCal,Fsyscal, Pref_SemCal, Pref_pcsinc, PBessAll_Dvc, xflag, YCBDZ);
		Pfm1DBG_PRINTF("PfincTest=%f,DeltF=%f,Frate=%f,Ip=%f\n", PfincTest, DeltF, Fsys_Adjustrate, IspePstation);
		Pfm1DBG_PRINTF("F=%f，Fflag=%d,Ppfm=%f,Psys=%f\n", Fsyscal, Operation_section, Pref_pcsPfm, PBessAll_Sys);


		pfmdwDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
		pfmdwDBG_PRINTF("H=%d，M=%d,IPM=%f,IP=%f\n", PFM_96SetH, PFM_96SetM, IspePstationMet, IspePstation);
		if (PFM_96SetM <= 15)
		{
			pfmdwDBG_PRINTF("id=%d\n", (SYSSET1 + (PFM_96SetH) * 4)+1);
		}
		else
		{
			if ((PFM_96SetM > 15) && (PFM_96SetM <= 30))
			{
				pfmdwDBG_PRINTF("id=%d\n", ((SYSSET1 + (PFM_96SetH) * 4) + 1)+1);
			}
			else if ((PFM_96SetM > 30) && (PFM_96SetM <= 45))
			{
				pfmdwDBG_PRINTF("id=%d\n", ((SYSSET1 + (PFM_96SetH) * 4) + 2)+1);
			}
			else
			{
				pfmdwDBG_PRINTF("id=%d\n", ((SYSSET1 + (PFM_96SetH) * 4) + 3)+1);
			}

		}
		
	}

	{
		uint32_t sec;
		uint32_t msec;
		SYS_DATE date;
		SYS_getTime(&sec, &msec, NULL);
		msec /= 1000000;
		SYS_time2Date(sec, &date);

		FTBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
		FTBG_PRINTF("Rate1: %gHz/s,F=%f\n", F_ErrorDiff, Fsyscal);
		//FTBG_PRINTF("Dt=%f，Dp=%f，DecFlag=%d,DecFlagFX=%d,Pref=%f,Pref_SemCal=%f，Pref_AgcCal=%f,P0TrueRef=%f\n", F_ErrorDiff, DeltPF, DecFlag, DecFlagFX, Pref_pcsCal, Pref_SemCal, Pref_AgcCal, P0TrueRef);
		//FTBG_PRINTF("PAgc=%f,Dp=%f,Pref_pcs=%f,P0True=%f,Psys=%f,xflag=%d\n", Pref_AgcCal, DeltPF, Pref_pcsinc, P0TrueRef, PBessAll_Sys, xflag);
		FTBG_PRINTF("PAgc=%f,Dp=%f,Pref_pcs=%f,P0True=%f,Psysdvc=%f,xflag=%d\n", Pref_AgcCal, DeltPF, Pref_pcsinc, P0TrueRef, PBessAll_Dvc, xflag);

		Pfm1tjDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
		Pfm1tjDBG_PRINTF("FPSet=%d,FPFirst=%d,UpObj=%d,DownObj=%d\n", PSet_PfmPt, Pref_BDZFirstflag, Pref_pcsUpObj, Pref_pcsDownObj);
	//	Pfm1tjDBG_PRINTF("FZRecQ=%f，FZRec=%f\n", Pref_pcsPfmObjFZRecQ, Pref_pcsPfmObjFZRec);
		Pfm1tjDBG_PRINTF("FZRecQ=%f，FZRec=%f,percet30=%d\n", Pref_pcsPfmObjFZRecQ, Pref_pcsPfmObjFZRec, percet30);
		Pfm1tjDBG_PRINTF("Pref_pcsPfm=%f,PfmObjRec=%f，PfmObj=%f\n", Pref_pcsPfm, Pref_pcsPfmObjRec, Pref_pcsPfmObj);
		Pfm1tjDBG_PRINTF("PfmTjModeCount=%d,PfmTjModeCount1=%d,MaxFlag=%d,MaxValue=%f,MaxF=%f,FZRec=%f\n", PfmTjModeCount, PfmTjModeCount1, Pref_pcsPfmObjMaxFlag, Pref_pcsPfmObjMax, Pref_FRec);
		Pfm1tjDBG_PRINTF("Pref_pcsUpDz=%d,Pref_pcsDownDz=%d,Tget=%f,DeltP=%f,RecZero=%f,Trun=%d\n", Pref_pcsUpDz, Pref_pcsDownDz,PfmRefTarget, DeltPfmref, Pref_pcsPfmRecZero, TestRunCount[1]);
		Pfm1tjDBG_PRINTF("F=%f，Fflag=%d,Ppfm=%f,Psys=%f\n", Fsyscal, Operation_section, Pref_pcsPfm, PBessAll_Sys);


		PfztjDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
		PfztjDBG_PRINTF("Pagc=%f，Pref_pcsinc=%f，Pref_pcsinctjold=%f,Pref_pcsincRef=%f,Fen=%d\n", P_Agc_Ref, Pref_pcsinc, Pref_pcsinctjold, Pref_pcsincRef, FregEn);
		PfztjDBG_PRINTF("F=%f，Pref_pcsPfm=%f,PfmObjRec=%f，PfmObj=%f,xflag=%d,Trun=%d\n", Fsyscal, Pref_pcsPfm, Pref_pcsPfmObjRec, Pref_pcsPfmObj, xflag, TestRunCount[1]);
		PfztjDBG_PRINTF("MaxFlag=%d,MaxValue=%f,MaxF=%f,FZRec=%f,PsysDam=%f,DeltP=%f,RecZero=%f\n", Pref_pcsPfmObjMaxFlag, Pref_pcsPfmObjMax, Pref_FRec, PsysDam, DeltPfmref, Pref_pcsPfmRecZero);
		PfztjDBG_PRINTF("P=%f，Q=%f,Psys=%f\n", PBessAll_Dvc, QBessAll_Dvc, PBessAll_Sys);
	}

#endif

}


//系统打印

static void SystemPrintFunction(void)
{
#if 1
	uint32_t sec;
	uint32_t msec;
	SYS_DATE date;
	SYS_getTime(&sec, &msec, NULL);
	msec /= 1000000;
	SYS_time2Date(sec, &date);
#ifdef _WIN32
	SYS_enableLogFileShell(RunLogFile, TRUE);//装置上已经屏蔽
#endif



	//  SYS_printfLogFile(RunLogFile, "运行标记=%d,硬件故障=%d,通讯故障=%d,检修=%d,主备标记=%d\n", SC_StatuFlag,CntlrInfoOs[1],CntlrInfoOs[2],CntlrInfoOs[3],SC_Switch);
	//userset
	//SYS_printf("网侧调度指令：AGC指令=%f，RunSSTRef=%d\n", P_Agc_Ref, RunSSTRef);
#if 0
	if (SC_SwitchPrint != SC_Switch)
	{
		SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
		SYS_printfLogFile(RunLogFile, "主备切换定值变位：时间=%d\n", msec);
		SC_SwitchPrint = SC_Switch;
	}
	if (SC_StatuPrint != SC_Statu)
	{
		SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
		SYS_printfLogFile(RunLogFile, "主备状态变位：时间=%d\n", msec);
		SC_StatuPrint = SC_Statu;

	}
	if ((Fsys_real <= (Fsys_datm - Fsys_death)) || (Fsys_real >= (Fsys_datm + Fsys_death)))
	{
		SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
		SYS_printfLogFile(RunLogFile, "进入频率死区：时间=%d,频率=%f\n", msec, Fsys_real);
	}
	else
	{
		SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
		SYS_printfLogFile(RunLogFile, "进入频率动作区：时间=%d,频率=%f\n", msec, Fsys_real);
	}
#endif

#if 1
#if 0
	if(RunSSTRefPrint!= RunSSTRef)
	{
		SYS_printfLogFile(RunLogFile, "功能策略启停状态\n", RunSSTRef);
		RunSSTRefPrint = RunSSTRef;
	}
#endif
	//可控下发状态下的打印
	if ((ControlP_En == 1) || (ControlQ_En == 1))
	{
		if ((MstEnPrint != MstEn) && (MstEn == 1))
		{
			SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
			SYS_printfLogFile(RunLogFile, "主控模式\n");
			MstEnPrint = MstEn;
	    }
		else
		{
			if ((SubEnPrint != SubEn) && (SubEn == 1))
			{
				SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
				SYS_printfLogFile(RunLogFile, "子控模式\n");
				SubEnPrint = SubEn;
			}
		}
		//主策略打印
		if (MstEn == 1)//主控
		{
			if (gRtccCnt % 50 == 0)
			{
				uint32_t sec;
				uint32_t msec;
				SYS_DATE date;
				SYS_getTime(&sec, &msec, NULL);
				msec /= 1000000;
				SYS_time2Date(sec, &date);

				PCSDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
				PCSDBG_PRINTF("整站值：可充=%f，可放=%f，可增=%f，可减=%f\n", P_battery_charge_max_all, P_battery_discharge_max_all, Q_battery_charge_max_all, Q_battery_discharge_max_all);
				PCSDBG_PRINTF("运行值：P总=%f，Q总=%f\n", PBessAll_Dvc, QBessAll_Dvc);
				PCSDBG_PRINTF("本侧开=%d,本侧关=%d,增=%d,减=%d\n", GooseCtrlFlag_O, GooseCtrlFlag_S,ZJ_Print[16], ZJ_Print[17]);
				PCSDBG_PRINTF("原始指令:AGVC_P=%f,AGVC_Q=%f\n", P_Agc_Ref_Orig, Q_Avc_Ref_Orig);
				PCSDBG_PRINTF("主控：总Pref_pcs=%f,F_Pmax=%f,F_Pmin=%f,Lfds=%d,一次Pref_pcsPfm=%f,调度Pref_pcsAgc=%f,一次调频使能=%d,本侧状态=%d,本侧标记=%d\n", Pref_pcs, F_Pmax, F_Pmin, Lfds, Pref_pcsPfm, P_Agc_Ref, Operation_section, SC_Statu, SC_StatuFlag);
				PCSDBG_PRINTF("考核点：有功=%f，无功=%f，电压=%f，频率=%f，站用电=%f\n", PBessAll_Sys, SysQ_Grid, SysBus_Grid, Fsyscal, P_Load);
				PCSDBG_PRINTF("变压器：控制=%d，保护=%d，需量=%d，变压器容限=%f,变压器总限=%f,变压器实际=%f\n", TCFEn, TCPFEn, TCNFEn, TransformerMax, TransformerMaxT, TransformerMaxCal);
				PCSNDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
				for (int i = 0; i < numb; i++)
				{
					PCSNDBG_PRINTF("#%d,Pch=%f，Pdisch=%f，Qch=%f，Qdisch=%f\n", i + 1, P_battery_charge_max_list[i], P_battery_discharge_max_list[i], Q_battery_charge_max_list[i], Q_battery_discharge_max_list[i]);
				}
			}
#if 1
			//定值类打印
			if ((ZJ_Printf[10] != Pref_pcs) || (ZJ_Printf[11] != F_Pmax) || (ZJ_Printf[12] != F_Pmin) || (ZJ_Print[10] != Lfds) || (ZJ_Printf[13] != Pref_pcsPfm))
			{
				//SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
				//SYS_printfLogFile(RunLogFile, "主控：总Pref_pcs=%f,F_Pmax=%f,F_Pmin=%f,Lfds=%d,一次Pref_pcsPfm=%f,调度Pref_pcsAgc=%f\n", Pref_pcs, F_Pmax, F_Pmin, Lfds, Pref_pcsPfm, P_Agc_Ref);
				ZJ_Printf[10] = Pref_pcs;
				ZJ_Printf[11] = F_Pmax;
				ZJ_Printf[12] = F_Pmin;
				ZJ_Print[10] = Lfds;
				ZJ_Printf[13] = Pref_pcsPfm;
				ZJ_Printf[14] = Pref_pcsAgc;

			}

			//主功能模式
			if ((AGCENPrint != AGCRunflag) || (AVCENPrint != AVCRunflag) || (PFMENPrint != PFMRunflag) || (PFCENPrint != PFCRunflag) || (IspePrint != Ispe) || (RemoteModePrint != RemoteModeFlag) || (LocalModePrint != LocalModeFlag))
			{
				SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
				SYS_printfLogFile(RunLogFile, "主控：功能运行模式：AGC=%d，AVC=%d，一次调频=%d，恒定功率因数=%d，惯量支撑=%d,远方=%d，就地=%d,RunSSTRef=%d\n", AGCRunflag, AVCRunflag, PFMRunflag, PFCRunflag, Ispe, RemoteModeFlag, LocalModeFlag, RunSSTRef);
				AGCENPrint = AGCRunflag;
				AVCENPrint = AVCRunflag;
				PFMENPrint = PFMRunflag;
				PFCENPrint = PFCRunflag;
				IspePrint = Ispe;
				RemoteModePrint = RemoteModeFlag;
				LocalModePrint = LocalModeFlag;
			}
			//Dispatch-Gird
			if ((P_Agc_RefPrint != P_Agc_Ref) || (V_Avc_RefPrint != V_Avc_Ref) || (Q_Avc_RefPrint != Q_Avc_Ref) || (P_Pfm_RefPrint != P_Pfm_Ref))
			{
				SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
				//SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
				SYS_printfLogFile(RunLogFile, "网侧调度指令：AGC指令=%f，AVC电压指令=%f，AVC无功指令=%f，快频指令=%f\n", P_Agc_Ref, V_Avc_Ref, Q_Avc_Ref, P_Pfm_Ref);
				P_Agc_RefPrint = P_Agc_Ref;
				V_Avc_RefPrint = V_Avc_Ref;
				Q_Avc_RefPrint = Q_Avc_Ref;
				P_Pfm_RefPrint = P_Pfm_Ref;
			}
			//Cab
			//if ((P_battery_charge_max_allPrint != P_battery_charge_max_all) || (P_battery_discharge_max_allPrint != P_battery_discharge_max_all) || (Q_battery_charge_max_allPrint != Q_battery_charge_max_all) || (Q_battery_discharge_max_allPrint != Q_battery_discharge_max_all))
			if ((MYABS(P_battery_charge_max_allPrint - P_battery_charge_max_all) >= 1200) || (MYABS(P_battery_discharge_max_allPrint - P_battery_discharge_max_all) >= 1200) || (MYABS(Q_battery_charge_max_allPrint - Q_battery_charge_max_all) >= 1200) || (MYABS(Q_battery_discharge_max_allPrint - Q_battery_discharge_max_all) >= 1200))
			{
				SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
				SYS_printfLogFile(RunLogFile, "整站值：充电能力=%f，放电能力=%f，可增无功=%f，可减无功=%f\n", P_battery_charge_max_all, P_battery_discharge_max_all, Q_battery_charge_max_all, Q_battery_discharge_max_all);
				P_battery_charge_max_allPrint = P_battery_charge_max_all;
				P_battery_discharge_max_allPrint = P_battery_discharge_max_all;
				Q_battery_charge_max_allPrint = Q_battery_charge_max_all;
				Q_battery_discharge_max_allPrint = Q_battery_discharge_max_all;
			}
			for (int i = 0; i < numb; i++)
			{
#if 0
				if ((PcsInforPrint[i][0] != P_battery_charge_max_list[i]) || (PcsInforPrint[i][1] != P_battery_discharge_max_list[i]) || (PcsInforPrint[i][2] != Q_battery_charge_max_list[i]) || (PcsInforPrint[i][3] != Q_battery_discharge_max_list[i]))
				{
					SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
					SYS_printfLogFile(RunLogFile, "协控能力值：第=%d号PMS，充电能力=%f，放电能力=%f，可增无功=%f，可减无功=%f\n", i + 1, P_battery_charge_max_list[i], P_battery_discharge_max_list[i], Q_battery_charge_max_list[i], Q_battery_discharge_max_list[i]);
					//SYS_printf("储能能力值：第=%d号PMS，充电能力=%f，放电能力=%f，可增无功=%f，可减无功=%f\n", i + 1, P_battery_charge_max_list[i], P_battery_discharge_max_list[i], Q_battery_charge_max_list[i], Q_battery_charge_max_list[i]);
					PcsInforPrint[i][0] = P_battery_charge_max_list[i];
					PcsInforPrint[i][1] = P_battery_discharge_max_list[i];
					PcsInforPrint[i][2] = Q_battery_charge_max_list[i];
					PcsInforPrint[i][3] = Q_battery_discharge_max_list[i];
				}
#endif
				//纯AGC有功调制
				if ((AGCRunflag == 1) && (PFMRunflag == 0) && (Ispe == 0) && (P_Agc_Ref == -9999))
				{
					if (PcsInforPrint[i][4] != result_pcs_list[i][3])
					{
						SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
						if (SC_Statu == 1)
						{
							if (SC_StatuFlagPrint != SC_Statu)
							{
								SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
								SYS_printfLogFile(RunLogFile, "运行标记=%d\n", SC_StatuFlag);
								SYS_printfLogFile(RunLogFile, "主备模式：当前主控进入主机模式\n");
								SC_StatuFlagPrint = SC_Statu;
							}
						}
						SYS_printfLogFile(RunLogFile, "主控P下发值：第=%d号PMS，P指令=%f，实际下发P指令=%f\n", i + 1, result_pcs_list[i][3], -9999);
						PcsInforPrint[i][4] = result_pcs_list[i][3];
					}
				}
				else
				{
					if ((result_pcs_list[i][3] != -9999) && (result_pcs_list[i][3] != -9998) && (result_pcs_list[i][3] != -3333))
					{
						if (PcsInforPrint[i][4] != result_pcs_list[i][3])
						{
							SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
							if (SC_Statu == 1)
							{
								if (SC_StatuFlagPrint != SC_Statu)
								{
									SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
									SYS_printfLogFile(RunLogFile, "运行标记=%d\n", SC_StatuFlag);
									SYS_printfLogFile(RunLogFile, "主备模式：当前主控进入主机模式\n");
									SC_StatuFlagPrint = SC_Statu;
								}
							}
							SYS_printfLogFile(RunLogFile, "主控P下发值：第=%d号PMS，P指令=%f，频率值=%f，频率变化率=%f，惯量支撑有功=%f\n", i + 1, result_pcs_list[i][3], Fsyscal, F_ErrorDiff, DeltPF);
							PcsInforPrint[i][4] = result_pcs_list[i][3];
						}
					}
				}
				//纯无功控制
				if ((AVCRunflag == 1) && (V_Avc_Ref == -9999) && (Q_Avc_Ref == -9999))
				{
					if (PcsInforPrint[i][5] != result_pcs_list[i][4])
					{
						SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
						if (SC_Statu == 1)
						{
							if (SC_StatuFlagPrint != SC_Statu)
							{
								SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
								SYS_printfLogFile(RunLogFile, "运行标记=%d\n", SC_StatuFlag);
								SYS_printfLogFile(RunLogFile, "主备模式：当前主控进入主机模式\n");
								SC_StatuFlagPrint = SC_Statu;
							}
						}
						SYS_printfLogFile(RunLogFile, "主控Q下发值：第=%d号PMS，Q指令=%f，实际下发Q指令=%f\n", i + 1, result_pcs_list[i][4], -9999);
						PcsInforPrint[i][5] = result_pcs_list[i][4];
					}
				}
				else
				{
					if ((result_pcs_list[i][4] != -9999) && (result_pcs_list[i][4] != -9998) && (result_pcs_list[i][4] != -3333))
					{
						if (PcsInforPrint[i][5] != result_pcs_list[i][4])
						{
							SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
							if (SC_Switch == 1)
							{
								if (SC_StatuFlagPrint != SC_Statu)
								{
									SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
									SYS_printfLogFile(RunLogFile, "运行标记=%d\n", SC_StatuFlag);
									SYS_printfLogFile(RunLogFile, "主备模式：当前主控进入主机模式\n");
									SC_StatuFlagPrint = SC_Statu;
								}
							}
							SYS_printfLogFile(RunLogFile, "主控Q下发值：第=%d号PMS，Q指令=%f\n", i + 1, result_pcs_list[i][4]);
							PcsInforPrint[i][5] = result_pcs_list[i][4];
						}
					}
				}
			}
#endif
		}
		else
		{
			if (SubEn == 1)//子控
			{
				if (gRtccCnt % 50 == 0)
				{
					uint32_t sec;
					uint32_t msec;
					SYS_DATE date;
					SYS_getTime(&sec, &msec, NULL);
					msec /= 1000000;
					SYS_time2Date(sec, &date);

					PCSDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
					PCSDBG_PRINTF("子控值：可充=%f，可放=%f，可增=%f，可减=%f\n", P_battery_charge_max_all, P_battery_discharge_max_all, Q_battery_charge_max_all, Q_battery_discharge_max_all);
					PCSDBG_PRINTF("运行值：P总=%f，Q总=%f\n", PBessAll_Dvc, QBessAll_Dvc);
					PCSDBG_PRINTF("本侧开=%d,本侧关=%d\n", GooseCtrlFlag_O, GooseCtrlFlag_S);
					PCSDBG_PRINTF("子控：接收指令：P_Agc_Ref=%f,Q_Avc_Ref=%f,手动=%d,主站=%d\n", P_Agc_Ref, Q_Avc_Ref, RecEMSEn, RecAGCEn);
					PCSDBG_PRINTF("考核点：有功=%f，无功=%f，电压=%f，频率=%f，站用电=%f\n", PBessAll_Sys, SysQ_Grid, SysBus_Grid, Fsyscal, P_Load);
					PCSDBG_PRINTF("变压器：控制=%d，保护=%d，需量=%d，变压器容限=%f,变压器总限=%f,变压器实际=%f\n", TCFEn, TCPFEn, TCNFEn, TransformerMax, TransformerMaxT, TransformerMaxCal);
					PCSNDBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
					for (int i = 0; i < numb; i++)
					{
						PCSNDBG_PRINTF("#%d,Pch=%f，Pdisch=%f，Qch=%f，Qdisch=%f,RMT=%d,RMR=%d,RMFault=%d\n", i + 1, P_battery_charge_max_list[i], P_battery_discharge_max_list[i], Q_battery_charge_max_list[i], Q_battery_discharge_max_list[i], PcsRunMode[i][3], PcsRunMode[i][4], PcsTotalfaults[i][0]);
					}
				}
				//主功能模式
				if ((AGCENPrint != AGCRunflag) || (AVCENPrint != AVCRunflag) || (RemoteModePrint != RemoteModeFlag) || (LocalModePrint != LocalModeFlag))
				{
					SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
					SYS_printfLogFile(RunLogFile, "当前：第=%d号子控：功能运行模式：AGC=%d，AVC=%d，远方=%d，就地=%d\n", SubNunber, AGCRunflag, AVCRunflag, RemoteModeFlag, LocalModeFlag);
					AGCENPrint = AGCRunflag;
					AVCENPrint = AVCRunflag;
					RemoteModePrint = RemoteModeFlag;
					LocalModePrint = LocalModeFlag;
				}
				//Dispatch-PMS
				if ((P_Agc_RefPrint != P_Agc_Ref) || (Q_Avc_RefPrint != Q_Avc_Ref))
				{
					SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
					SYS_printfLogFile(RunLogFile, "当前：第=%d号子控接收调度指令：有功指令=%f，无功指令=%f\n", SubNunber, P_Agc_Ref, Q_Avc_Ref);
					P_Agc_RefPrint = P_Agc_Ref;
					Q_Avc_RefPrint = Q_Avc_Ref;
				}
				//Cab-PCS
				if ((P_battery_charge_max_allPrint != P_battery_charge_max_all) || (P_battery_discharge_max_allPrint != P_battery_discharge_max_all) || (Q_battery_charge_max_allPrint != Q_battery_charge_max_all) || (Q_battery_discharge_max_allPrint != Q_battery_discharge_max_all))
				{
					SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
					SYS_printfLogFile(RunLogFile, "当前：第=%d号子控总计：充电能力=%f，放电能力=%f，可增无功=%f，可减无功=%f\n", SubNunber, P_battery_charge_max_all, P_battery_discharge_max_all, Q_battery_charge_max_all, Q_battery_discharge_max_all);
					P_battery_charge_max_allPrint = P_battery_charge_max_all;
					P_battery_discharge_max_allPrint = P_battery_discharge_max_all;
					Q_battery_charge_max_allPrint = Q_battery_charge_max_all;
					Q_battery_discharge_max_allPrint = Q_battery_discharge_max_all;
				}
				for (int i = 0; i < numb; i++)
				{
					if (PcsTotalfaultsPrint[i] != PcsTotalfaults[i][0])
					{
						SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
						SYS_printfLogFile(RunLogFile, "系统故障变位：第=%d号PCS，故障变位=%d\n", i + 1, PcsTotalfaults[i][0]);
						PcsTotalfaultsPrint[i] = PcsTotalfaults[i][0];
					}
					if ((PcsInforPrint[i][0] != P_battery_charge_max_list[i]) || (PcsInforPrint[i][1] != P_battery_discharge_max_list[i]) || (PcsInforPrint[i][2] != Q_battery_charge_max_list[i]) || (PcsInforPrint[i][3] != Q_battery_discharge_max_list[i]))
					{
						SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
						SYS_printfLogFile(RunLogFile, "储能能力值：第=%d号PCS，充电能力=%f，放电能力=%f，可增无功=%f，可减无功=%f\n", i + 1, P_battery_charge_max_list[i], P_battery_discharge_max_list[i], Q_battery_charge_max_list[i], Q_battery_discharge_max_list[i]);
						PcsInforPrint[i][0] = P_battery_charge_max_list[i];
						PcsInforPrint[i][1] = P_battery_discharge_max_list[i];
						PcsInforPrint[i][2] = Q_battery_charge_max_list[i];
						PcsInforPrint[i][3] = Q_battery_discharge_max_list[i];
					}
					if ((result_pcs_list[i][3] != -9999) && (result_pcs_list[i][3] != -9998) && (result_pcs_list[i][3] != -3333))
					{
						if (PcsInforPrint[i][4] != result_pcs_list[i][3])
						{
							SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
							if (SC_Switch == 1)
							{
								if (SC_SwitchPrint != SC_Switch)
								{
									SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
									SYS_printfLogFile(RunLogFile, "子控下发控制模式：进入子控下发控制模式\n");
									SC_SwitchPrint = SC_Switch;
								}
							}
							SYS_printfLogFile(RunLogFile, "子控P下发值：第=%d号PCS，P指令=%f\n", i + 1, result_pcs_list[i][3]);
							PcsInforPrint[i][4] = result_pcs_list[i][3];
						}
					}
					else
					{
						if (result_pcs_list[i][3] == -3333)
						{
							if (SC_Switch == 0)
							{
								if (SC_SwitchPrint != SC_Switch)
								{
									SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
									SYS_printfLogFile(RunLogFile, "子控下发控制模式：进入子控闭锁P控制模式\n");
									SC_SwitchPrint = SC_Switch;
								}
							}
						}
					}
					if ((result_pcs_list[i][4] != -9999) && (result_pcs_list[i][4] != -9998) && (result_pcs_list[i][4] != -3333))
					{
						if (PcsInforPrint[i][5] != result_pcs_list[i][4])
						{
							SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
							if (SC_Switch == 1)
							{
								if (SC_SwitchPrint != SC_Switch)
								{
									SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
									SYS_printfLogFile(RunLogFile, "子控下发控制模式：进入子控下发控制模式\n");
									SC_SwitchPrint = SC_Switch;
								}
							}
							SYS_printfLogFile(RunLogFile, "子控Q下发值：第=%d号PCS，Q指令=%f\n", i + 1, result_pcs_list[i][4]);
							PcsInforPrint[i][5] = result_pcs_list[i][4];
						}
					}
					else
					{
						if (result_pcs_list[i][4] == -3333)
						{
							if (SC_Switch == 0)
							{
								if (SC_SwitchPrint != SC_Switch)
								{
									SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
									SYS_printfLogFile(RunLogFile, "子控下发控制模式：进入子控闭锁Q控制模式\n");
									SC_SwitchPrint = SC_Switch;
								}
							}
						}
					}
				}

			}
		}

	}
	else
	{
		if (gRtccCnt % 50 == 0)
		{
			uint32_t sec;
			uint32_t msec;
			SYS_DATE date;
			SYS_getTime(&sec, &msec, NULL);
			msec /= 1000000;
			SYS_time2Date(sec, &date);

		   DBG_PRINTF("Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
		   DBG_PRINTF("原始指令:AGVC_P=%f,AGVC_Q=%f\n", P_Agc_Ref_Orig, Q_Avc_Ref_Orig);
		   DBG_PRINTF("主控：总Pref_pcs=%f,F_Pmax=%f,F_Pmin=%f,Lfds=%d,一次Pref_pcsPfm=%f,调度Pref_pcsAgc=%f,一次调频使能=%d,本侧状态=%d,本侧标记=%d\n", Pref_pcs, F_Pmax, F_Pmin, Lfds, Pref_pcsPfm, P_Agc_Ref, Operation_section, SC_Statu, SC_StatuFlag);
		   DBG_PRINTF("对侧：硬件故障=%d,通讯故障=%d,检修=%d,本侧开=%d,本侧关=%d\n", CntlrInfoOs[1], CntlrInfoOs[2], CntlrInfoOs[3], GooseCtrlFlag_O, GooseCtrlFlag_S);
		   DBG_PRINTF("本侧开=%d,本侧关=%d\n", GooseCtrlFlag_O, GooseCtrlFlag_S);
		   DBG_PRINTF("考核点：有功=%f，无功=%f，电压=%f，频率=%f，站用电=%f\n", PBessAll_Sys, SysQ_Grid, SysBus_Grid, Fsyscal, P_Load);
		   DBG_PRINTF("变压器：控制=%d，保护=%d，需量=%d，变压器容限=%f,变压器总限=%f,变压器实际=%f\n", TCFEn, TCPFEn, TCNFEn, TransformerMax, TransformerMaxT, TransformerMaxCal);

		}
		//主功能模式
		if ((AGCENPrint != AGCRunflag) || (AVCENPrint != AVCRunflag) || (PFMENPrint != PFMRunflag) || (PFCENPrint != PFCRunflag) || (IspePrint != Ispe) || (RemoteModePrint != RemoteModeFlag) || (LocalModePrint != LocalModeFlag))
		{
			SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second);
			SYS_printfLogFile(RunLogFile, "主控：功能运行模式：AGC=%d，AVC=%d，一次调频=%d，恒定功率因数=%d，惯量支撑=%d,远方=%d，就地=%d\n", AGCRunflag, AVCRunflag, PFMRunflag, PFCRunflag, Ispe, RemoteModeFlag, LocalModeFlag);
			SYS_printfLogFile(RunLogFile, "主控：中间环节：SC_StatuFlag=%d,ControlP_En=%d,TestModeRun=%d,硬件故障=%d,检修=%d\n", SC_StatuFlag, ControlP_En, TestModeRun, CntlrInfo[0], CntlrInfo[1]);
			AGCENPrint = AGCRunflag;
			AVCENPrint = AVCRunflag;
			PFMENPrint = PFMRunflag;
			PFCENPrint = PFCRunflag;
			IspePrint = Ispe;
			RemoteModePrint = RemoteModeFlag;
			LocalModePrint = LocalModeFlag;
		}
		if (SC_Switch == 0)
		{
			if (SC_SwitchPrint != SC_Switch)
			{
				//SYS_time2Date(secs, &date);
				SYS_printfLogFile(RunLogFile, "Time = @%d-%02d-%02d %02d:%02d:%02d.%03d\n", date.year, date.month, date.mday, date.hour, date.minute, date.second, msec);
				SYS_printfLogFile(RunLogFile, "运行标记=%d\n", SC_StatuFlag);
				SYS_getTime(NULL, &msec, NULL);
				msec /= 1000000;
				SYS_printfLogFile(RunLogFile, "主备模式：进入备机模式，时间=%d\n", msec);
				SC_SwitchPrint = SC_Switch;
			}
		}
	}
#endif
#endif
}


//应用可开启低优先级的任务进行一些HMI与通讯
static void taskUser(void* arg)
{
	while (1)
	{

		HMI_setDefaultLamp(LAMP_RUN, TRUE);
		//告警灯，此处检查平台自检告警，如果有其它应用层告警也可添加到条件中
		if ((0 == SYS_getCheckWarned()))
		{
			HMI_setDefaultLamp(LAMP_ALARM, FALSE); //HMI_setDefaultLamp(LAMP_ALARM, TRUE);
			CntlrInfo[3] = 0;//告警
		}
		else
		{
			HMI_setDefaultLamp(LAMP_ALARM, FALSE);//屏蔽告警灯
			CntlrInfo[3] = 0;//告警
		}

		//local||remote=就地远方点灯
		//远程
		if ((APP_getSettingInt32(APP_SETTING_USER, Remote) == 1) && (APP_getSettingInt32(APP_SETTING_USER, Local) == 0))//		if (RemoteModeFlag == 1)
		{
			HMI_setDefaultLamp(LAMP_REMOTE, TRUE);
			HMI_setDefaultLamp(LAMP_LOCAL, FALSE);
			CntlrInfo[4] = 1;//远程
		}
		else
		{
			if ((APP_getSettingInt32(APP_SETTING_USER, Remote) == 0) || (APP_getSettingInt32(APP_SETTING_USER, Local) == 1))
			{
				HMI_setDefaultLamp(LAMP_REMOTE, FALSE);
				CntlrInfo[4] = 0;//远程
			}
		}
		//就地
		if ((APP_getSettingInt32(APP_SETTING_USER, Local) == 1) && (APP_getSettingInt32(APP_SETTING_USER, Remote) == 0))//if (LocalModeFlag == 1)
		{
			HMI_setDefaultLamp(LAMP_LOCAL, TRUE);
			HMI_setDefaultLamp(LAMP_REMOTE, FALSE);
			CntlrInfo[5] = 1;//就地
		}
		else
		{
			if ((APP_getSettingInt32(APP_SETTING_USER, Local) == 0) || (APP_getSettingInt32(APP_SETTING_USER, Remote) == 1))
			{
				HMI_setDefaultLamp(LAMP_LOCAL, FALSE);
				CntlrInfo[5] = 0;//就地
			}
		}


		//		for (int i = 0; i < numb; i++)
		//		{
		//			if (((result_pcs_list[i][3] != -9999) && (result_pcs_list[i][3] != -9998) && (result_pcs_list[i][3] != -3333))
		//				|| ((result_pcs_list[i][4] != -9999) && (result_pcs_list[i][4] != -9998) && (result_pcs_list[i][4] != -3333)))
		//			{
		//				HMI_setDefaultLamp(LAMP_ACTION, TRUE);
		//			}
		//			/*else
		//			{
		//				HMI_setDefaultLamp(LAMP_LOCAL, FALSE);
		//			}*/
		//		}

				//TODO 异常灯，检修，远方，就地，动作等几个灯的含义均由应用层定义，需要应用层给出相关状态，仿照上面逻辑驱动即可。


		//这部分就是用于信号映射-23.8.9-免去了勾选操作
		//显示-采样
		APP_setSignalFloat32(APP_SIGNAL_YC, Station_F, Fsyscal);//系统频率
		//APP_setSignalFloat32(APP_SIGNAL_YC, Station_V, SysBus_Grid * PTRatio);//系统电压（线电压）
		APP_setSignalFloat32(APP_SIGNAL_YC, Station_V, SysBus_Grid);//系统电压（线电压）
		APP_setSignalFloat32(APP_SIGNAL_YC, Station_P, Psyscal * CTRatio * PTRatio);//系统有功
		APP_setSignalFloat32(APP_SIGNAL_YC, Station_Q, Qsyscal * CTRatio * PTRatio);//系统无功
		

		//下发至子控的需要界面显示

		//if (MstEn == 1)//主控上送数据
		//{
		//
#if 0
			//上送给调度遥测
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_Chargecab, P_battery_charge_max_all);//AGC实时调节下限==整站最大总充电能力
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_Dischargecab, P_battery_discharge_max_all);//AGC实时调节上限=整站最大总放电能力
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_MaxIncreasableQ, Q_battery_charge_max_all);//整站可增无功
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_MaxDecreasableQ, Q_battery_discharge_max_all);//整站可减无功
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_EqSocMearAll, EqSocMearAll);//整站SOC量测
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_ChargeTimemax, ChargeTimemax);//整站最大充电时间
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_DisChargeTimemax, DisChargeTimemax);//整站最大放电时间
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_PBessAll_Dvc, PBessAll_Dvc);//整站总有功出力
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_QBessAll_Dvc, QBessAll_Dvc);//整站总无功出力
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_PAgc_Ref, P_Agc_Ref);//AGC指令返回值
			APP_setSignalFloat32(APP_SIGNAL_YC, StationD_Pfm_Ref, Pref_SemCal);//一次调频指令返回值
			if (PowerStepEn == 1)
			{
				APP_setSignalFloat32(APP_SIGNAL_YC, StationD_Pref_pcsinc, Pref_pcsincRef);//总指令返回值
			}
			else
			{
				APP_setSignalFloat32(APP_SIGNAL_YC, StationD_Pref_pcsinc, Pref_pcsinc);//总指令返回值
			}

#endif
			//上送给调度遥信
			APP_setSignalInt32(APP_SIGNAL_YX, ScstatuYX, SC_Statu);//主备机状态
			APP_setSignalInt32(APP_SIGNAL_YX, HwfatYX, CntlrInfo[0]);//硬件故障
			APP_setSignalInt32(APP_SIGNAL_YX, ComfatYX, CntlrInfo[1]);//通讯故障
			APP_setSignalInt32(APP_SIGNAL_YX, OverhaulYX, CntlrInfo[2]);//检修状态
			APP_setSignalInt32(APP_SIGNAL_YX, LocalYX, CntlrInfo[5]);//就地模式
			APP_setSignalInt32(APP_SIGNAL_YX, RemoteYX, CntlrInfo[4]);//远程模式
			APP_setSignalInt32(APP_SIGNAL_YX, AlnotYX, CntlrInfo[3]);//协控告警
			APP_setSignalInt32(APP_SIGNAL_YX, RunTestYX, TestModeRunFlag);//运行测试模式
			APP_setSignalInt32(APP_SIGNAL_YX, AGCModeYX, RecAGCEn);//主站AGC模式
			APP_setSignalInt32(APP_SIGNAL_YX, EMSModeYX, RecEMSEn);//EMS下发模式
			APP_setSignalInt32(APP_SIGNAL_YX, PowerStepModeYX, PowerStepEn);//功率阶跃控制模式
			APP_setSignalInt32(APP_SIGNAL_YX, IncrStepFlagYX, IncrStepFlag);//增步长
			APP_setSignalInt32(APP_SIGNAL_YX, RedcStepFlagYX, RedcStepFlag);//减步长
	

			//AGC投退状态-永远上报主机状态-根据实际需求
			//if (SC_Statu == 1)
			//{
				//投退状态
				if (((AGCRunflag == 1) || (AVCRunflag == 1) || (PFMRunflag == 1) || (PFCRunflag == 1) || (Ispe == 1)) && (RunSSTRef == 1))//功能+策略启停
				{
					APP_setSignalInt32(APP_SIGNAL_YX, RunEnYX, 1);//AGC子站投运置1
				}
				else
				{
					APP_setSignalInt32(APP_SIGNAL_YX, RunEnYX, 0);//AGC子站投运置0
				}

				//运行状态
				if (((AGCRunflag == 1) || (AVCRunflag == 1) || (PFMRunflag == 1) || (PFCRunflag == 1) || (Ispe == 1)) && (RunSSTRef == 1))//功能+策略启停
				{
					if (SC_Statu == 0)
					{
						APP_setSignalInt32(APP_SIGNAL_YX, RunFlagYX, 0);//主控层本机运行状态为0
					}
					else
					{
						APP_setSignalInt32(APP_SIGNAL_YX, RunFlagYX, 1);//主控层本机运行状态为1
					}
					
				}
				else
				{
					APP_setSignalInt32(APP_SIGNAL_YX, RunFlagYX, 0);//主控层本机运行状态为0
				}

				//AGC增减闭锁
				if (Pref_pcsCal >= 0)
				{
					if (Pref_pcsCal > P_battery_discharge_max_all)
					{
						APP_setSignalInt32(APP_SIGNAL_YX, IncrBlockYX, 1);//AGC增闭锁置1
					}
					else
					{
						APP_setSignalInt32(APP_SIGNAL_YX, IncrBlockYX, 0);//AGC增闭锁置0
					}
				}
				else
				{
					if (Pref_pcsCal < P_battery_charge_max_all)
					{
						APP_setSignalInt32(APP_SIGNAL_YX, DecrBlockYX, 1);//AGC减闭锁置1
					}
					else
					{
						APP_setSignalInt32(APP_SIGNAL_YX, DecrBlockYX, 0);//AGC增闭锁置0
					}
				}

				//一次调频闭锁AGC
				if (xflag == 2)
				{
					APP_setSignalInt32(APP_SIGNAL_YX, PFMBlockAGCYX, 1);//一次调频闭锁AGC
				}
				else
				{
					APP_setSignalInt32(APP_SIGNAL_YX, PFMBlockAGCYX, 0);
				}

			//}

	//	}
#if 0	
		if (SubEn == 1)//子控上送数据
		{
			for (int i = 0; i < numb; i++)
			{

				APP_setSignalFloat32(APP_SIGNAL_YT, PMS1_PrefMO + (2 * i), PMS1_Pref + (2 * i));
				APP_setSignalFloat32(APP_SIGNAL_YT, PMS1_QrefMO + (2 * i), PMS1_Qref + (2 * i));
			}
		}
#endif

		//任务通过睡眠模式每50ms轮询一次，如果需要精确定时可使用定时器或者RTCC
		SYS_sleep(50);//test时间可调
	}
}


static bool_t testShell(int32_t argc, const char** argv)
{
	bool_t ret = TRUE;
	if (0 == SYS_strcmp(argv[0], "ver"))
	{
		SYS_printf("APP: 1.0.1" __DATE__ " "__TIME__ "\n");
	}
	else if (0 == SYS_strcmp(argv[0], "mycmd"))
	{
		//TODO 这里演示使用自定义命令查看内部状态与数据
	}
	//注册命令查看线路计算值
	else if (0 == SYS_strcmp(argv[0], "meas"))
	{
		int index = argc > 1 ? SYS_str2int(argv[1], -1) : 0;
		if (index >= 0 && index < MAX_LINE_NUM)
		{
			const LINE_MEAS* meas = gLineMeasList + index;
			SYS_printf("Line%d meas info\nF:%.4f, Fua: %.4f, Fub: %.4f, Fub: %.4f\n", index, meas->F, meas->Fua, meas->Fub, meas->Fuc);
			SYS_printf("Ua: %.4f(%.3f), Ub: %.4f(%.3f), Uc: %.4f(%.3f)\n", meas->Ua, meas->Aua, meas->Ub, meas->Aub, meas->Uc, meas->Auc);
			SYS_printf("Ia: %.4f(%.3f), Ib: %.4f(%.3f), Ic: %.4f(%.3f)\n", meas->Ia, meas->Aia, meas->Ib, meas->Aib, meas->Ic, meas->Aic);
			SYS_printf("Uab: %.4f, Ubc: %.4f, Uca: %.4f\n", meas->Uab, meas->Ubc, meas->Uca);
			SYS_printf("U1: %.4f, U2: %.4f, U0: %.4f\n", meas->U1, meas->U2, meas->U0);
			SYS_printf("S: %.4f, Sa: %.4f, Sb: %.4f, Sc: %.4f\n", meas->S, meas->Sa, meas->Sb, meas->Sc);
			SYS_printf("P: %.4f, Pa: %.4f, Pb: %.4f, Pc: %.4f\n", meas->P, meas->Pa, meas->Pb, meas->Pc);
			SYS_printf("Q: %.4f, Qa: %.4f, Qb: %.4f, Qc: %.4f\n", meas->Q, meas->Qa, meas->Qb, meas->Qc);
			SYS_printf("COS: %.4f, COSa: %.4f, COSb: %.4f, COSc: %.4f\n", meas->Cos, meas->Cosa, meas->Cosb, meas->Cosc);
		}
		else
		{
			SYS_printf("Invalid line index: %d\n", index);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "freqmod"))
	{
		if (argc > 1)
		{
			int val = SYS_str2int(argv[1], 0);
			bool_t ok = setMeasFreqMode(val);
			SYS_printf("Set freq mode = %d %s\n", val, ok ? "OK" : "failed");
		}
		else
		{
			int val = getMeasFreqMode();
			SYS_printf("Freq mode = %d (%s)\n", val, MEAS_FREQMODE_FAST == val ? "fast" : "high");
		}
	}
	else if (0 == SYS_strcmp(argv[0], "freqrnd"))
	{
		if (argc > 1)
		{
			int val = SYS_str2int(argv[1], 0);
			bool_t ok = setMeasFreqRound(val);
			SYS_printf("Set freq round = %d %s\n", val, ok ? "OK" : "failed");
		}
		else
		{
			int val = getMeasFreqRound();
			SYS_printf("Freq round = %d\n", val);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "freqdeb"))
	{
		if (argc > 1)
		{
			int val = SYS_str2int(argv[1], 0);
			bool_t ok = setMeasFreqDeboun(val);
			SYS_printf("Set freq deboun = %d %s\n", val, ok ? "OK" : "failed");
		}
		else
		{
			int val = getMeasFreqDeboun();
			SYS_printf("Freq deboun = %d\n", val);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "freqavg"))
	{
		if (argc > 1)
		{
			uint32_t val = SYS_str2uint(argv[1], 10, 0);
			bool_t ok = setMeasFreqAvgAdjustPts(val);
			SYS_printf("Set freq avg pts = %u %s\n", val, ok ? "OK" : "failed");
		}
		else
		{
			uint32_t val = getMeasFreqAvgAdjustPts();
			SYS_printf("Freq avg pts = %u\n", val);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "freqcal"))
	{
		if (argc > 1)
		{
			uint32_t val = SYS_str2uint(argv[1], 10, 0);
			bool_t ok = setMeasFreqCalcTimes(val);
			SYS_printf("Set freq calc times = %u %s\n", val, ok ? "OK" : "failed");
		}
		else
		{
			uint32_t val = getMeasFreqCalcTimes();
			SYS_printf("Freq calc times = %u\n", val);
		}
	}

	else if (0 == SYS_strcmp(argv[0], "watch"))
	{
		if (argc > 1)
		{
			if (0 != SYS_str2int(argv[1], 0))
			{
				bool_t ok = startWatch(64, 0) && pauseWatch(FALSE);
				SYS_printf("Start watch %s\n", ok ? "OK" : "failed");
			}
			else
			{
				bool_t ok = pauseWatch(TRUE);
				SYS_printf("Stop watch %s\n", ok ? "OK" : "failed");
			}
		}
		else
		{
			SYS_printf("Watch run = %d\n", isWatchRunning());
		}
	}
	else if (0 == SYS_strcmp(argv[0], "wrset"))
	{
		if (argc > 3)
		{
			bool_t ok;
			APP_DATA_VALUE val;
			uint32_t styp = SYS_str2uint(argv[1], 10, -1);
			uint32_t sidx = SYS_str2uint(argv[2], 10, -1);
			uint32_t typ = APP_getSettingDataType(styp, sidx);
			if (APP_DATATYPE_FLOAT == typ)
			{
				val.fval = SYS_str2float(argv[3], 0);
			}
			else
			{
				val.ival = SYS_str2int(argv[3], 0);
			}
			ok = APP_setSettingValue(styp, sidx, typ, val);
			if (ok)
			{
				APP_commitSetting(styp);
			}
			SYS_printf("Write setting[%d.%d]%s %s\n", styp, sidx, APP_getSettingDisplayName(styp, sidx), ok ? "OK" : "failed");
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pri"))
	{
		if (argc > 1)
		{
			gDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", gDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", gDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "qri"))
	{
		if (argc > 1)
		{
			QgDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", QgDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", QgDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "sri"))
	{
		if (argc > 1)
		{
			SDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", SDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", SDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "mmsri"))
	{
		if (argc > 1)
		{
			MMSDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", MMSDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", MMSDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pcsri"))
	{
		if (argc > 1)
		{
			PCSDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", PCSDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", PCSDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pcsnri"))
	{
		if (argc > 1)
		{
			PCSNDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", PCSNDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", PCSNDbgLevel);
		}
	}
#if 1
	else if (0 == SYS_strcmp(argv[0], "pcsprefri"))
	{
		if (argc > 1)
		{
			PCSPRefDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", PCSPRefDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", PCSPRefDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pcsqrefri"))
	{
		if (argc > 1)
		{
			PCSQRefDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", PCSQRefDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", PCSQRefDbgLevel);
		}
	}
#endif
	else if (0 == SYS_strcmp(argv[0], "pcsstri"))
	{
		if (argc > 1)
		{
			PCSSTRefDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", PCSSTRefDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", PCSSTRefDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "testri"))
	{
		if (argc > 1)
		{
			TestDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", TestDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", TestDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "tjri"))
	{
		if (argc > 1)
		{
			TjDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", TjDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", TjDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfmri"))
	{
		if (argc > 1)
		{
			PfmDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", PfmDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", PfmDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfmdzri"))
	{
		if (argc > 1)
		{
			PfmdzDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", PfmdzDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", PfmdzDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfmrunri"))
	{
		if (argc > 1)
		{
			PfmrunDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", PfmrunDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", PfmrunDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfmtest"))
	{
		if (argc > 1)
		{
			Test_pfm_flag = SYS_str2int(argv[1], 0);
			SYS_printf("Set pmf test flag = %d\n", Test_pfm_flag);
		}
		else
		{
			SYS_printf("Pmf test flag = %d\n", Test_pfm_flag);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfmdttj"))
	{
		if (argc > 1)
		{
			Test_pfm_dttj = SYS_str2int(argv[1], 0);
			SYS_printf("Set pmf test flag = %d\n", Test_pfm_dttj);
		}
		else
		{
			SYS_printf("Pmf test flag = %d\n", Test_pfm_dttj);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfmxdri"))
	{
		if (argc > 1)
		{
			PfmxdDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set pmf test flag = %d\n", PfmxdDbgLevel);
		}
		else
		{
			SYS_printf("Pmf test flag = %d\n", PfmxdDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfmrefbh"))
	{
		if (argc > 1)
		{
			Test_pfmrefbh_flag = SYS_str2int(argv[1], 0);
			SYS_printf("Set pmf test flag = %d\n", Test_pfmrefbh_flag);
		}
		else
		{
			SYS_printf("Pmf test flag = %d\n", Test_pfmrefbh_flag);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfmtjri"))
	{
		if (argc > 1)
		{
			PfmtjDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", PfmtjDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", PfmtjDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfm1tjri"))
	{
		if (argc > 1)
		{
			Pfm1tjDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", Pfm1tjDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", Pfm1tjDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfztjri"))
	{
		if (argc > 1)
		{
			PfztjDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", PfztjDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", PfztjDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfmdwri"))
	{
		if (argc > 1)
		{
			pfmdwDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", pfmdwDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", pfmdwDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfmagc"))
	{
		if (argc > 1)
		{
			Test_pfmagc_flag = SYS_str2int(argv[1], 0);
			SYS_printf("Set pmf test flag = %d\n", Test_pfmagc_flag);
		}
		else
		{
			SYS_printf("Pmf test flag = %d\n", Test_pfmagc_flag);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "glri"))
	{
		if (argc > 1)
		{
			GlDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", GlDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", GlDbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "pfm1ri"))
	{
		if (argc > 1)
		{
			Pfm1DbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", Pfm1DbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", Pfm1DbgLevel);
		}
	}
	else if (0 == SYS_strcmp(argv[0], "ftri"))
	{
		if (argc > 1)
		{
			FtDbgLevel = SYS_str2int(argv[1], 0);
			SYS_printf("Set debug print level = %d\n", FtDbgLevel);
		}
		else
		{
			SYS_printf("Debug print level = %d\n", FtDbgLevel);
		}
	}
	else
	{
		ret = FALSE;
	}
	return ret;
}

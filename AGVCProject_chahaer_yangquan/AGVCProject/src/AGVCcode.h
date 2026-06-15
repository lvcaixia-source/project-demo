
#ifndef _AGVCcode_H_
#define _AGVCcode_H_

#ifdef __cplusplus
	extern "C" {
#endif /* __cplusplus */

	/*AGVC*/
  //  #define numb		2//128
    #define ntest   20
	extern int init_aaaa;
   /* int ict=0, jct=0;
	int i = 0, j = 0;*/
	int init_pd_start = 0;
	int init_vq_start = 0;
	double Pref_pcsincAgc;
	double P_Agc_RefRec ;
	double P_Pfm_RefRec ;
	double P_Pfm_Ref;
	double Pref_pcsAgc;
	double Pref_pcsPfm;
	double Pref_pcsPfmObjOld;
	int Pref_pcsPfmObjMaxFlag;
	double Pref_pcsPfmObj;
	double Pref_pcsPfmObjFZRecQ;
	double Pref_pcsPfmObjFZRec;
	int percet30;
	double Pref_pcsPfmObjMax;
	double PsysDam;
	double Pref_FRec;
	double PfmRefTarget;
	double PfmRefTargetN;
	double Pref_pcsPfmObjRec;
	double DeltPfmref;
	int Pref_BDZFirstflag;
	int Pref_BDZflag;
	int Pref_pcsUpObj;
	int Pref_pcsDownObj;
	int PFM1sMax;
	int PfmAsdc;
	int Bwsc;
	double 	DelayTime;
	int PfmTj1sModeCount;//调节计数
	int PfmTj1sModeDownCount;//调节计数
	int PfmTj1sModeUpCount;//调节计数
	int Pref_pcsUpDz;
	int Pref_pcsDownDz;
	double Pref_pcsincPfm;
	double Pref_pcsIspe;
	double Pref_pcsincIspe;
	double Pref_AgcCal;
	double Pref_SemCal;
	double Pref_pcsCal;
	double Pref_pcs_OldRef;
	double Pref_pcs_OldRefRec;
	double Prefold_AgcCal;
	double DeltAgcCal_Ref;
	double Pref_SemCal;
	double DeltSemCal_Ref;
	double Prefold_SemCal;
	double Pref_pcsinc_OldRef;
	double Pref_pcsinc_OldRefRec;

	int Fsys_realRecFirstST;
	int Fsys_realRecFirstS;
	int Fsys_realRecCountCal;
	int Fsys_realRecCount;
	double Fsys_realST;
	double Fsys_realS;

	double Pref_pcsPfmRecZero;
	int Pfm5TjModeCount;
	//soc控制
	int SocTj;
	double SocMax;
	double SocMin;

	//Pfmtj
	double PfmTjModeTime;
	int PfmTjModeCount;
	double PfmTjModeTime1;
	int PfmTjModeCount1;
	double Pfm1TjModeTime;
	int Pfm1TjModeCount;
	int Pfm1TjModeFlag;
	double Pfm2TjModeTime;
	int Pfm2TjModeCount;
	int Pfm2TjModeFlag;
	double Pfm3TjModeTime;
	int Pfm3TjModeCount;
	int Pfm3TjModeFlag;
	double Pfm4TjModeTime;
	int Pfm4TjModeCount;
	int Pfm4TjModeFlag;


	//int TjModeFlagx;//调节标称
	//int TjModeFlagRun;
	//int TjModeCountx;//调节标称
	//int TjModeFristFlag;//首次调节
	//double Pref_pcsinctjold;
	//double Pref_pcsinctjoldFrist;
	//int PrefTjFrist;

	int PFM_96SetEn;
	int PFM_96SetH;
	int PFM_96SetM;

	double P_battery_charge_max_list[128];//PCS最大充电能力
	double P_battery_discharge_max_list[128];//PCS最大放电能力
	double Q_battery_charge_max_list[128];//PCS最大容性无功
	double Q_battery_discharge_max_list[128];//PCS最大感性无功
	double TransformerMax; 
	//double EqLossFactor;
	double Q_equipt;
	double SysBus_Grid;
	double PBessAll_Sys;
	double SysQ_Grid;
	double SysPF;
	double SysBus_GridDeth;//电压死区值
	double SysBus_GridDatm;//电压基准值
	double PFMRunOldRef;
	double FsysAcal;
	double FsysBcal;
	double FsysCcal;
	double Fsyscal;
	double FsyscalTrue;
	double FsyscalTrueOld1;
	double FsyscalTrueOld2;
	double FsyscalRun1;
	double FsyscalRun2;
	double Psyscal;
	double Qsyscal;

	double Dtime;


	int Lfdsfirstlow;
	int Lfdsfirsthigh;
	double Fsys_datm;
	double Fsys_real;
	double Fsys_realOldR;
	double Fsys_death;
	double F_Pmax;
	double F_Pmin;
	double IspeF_Pmax;
	double IspeF_Pmin;
	double Fsys_Adjustrate;
	double Pfinc;
	double PfincTest;
	double FdCount;
	double FdoutCount;
	double DeltF;
	double DeltFComp;
	int Operation_section;
	int FregEn;
	double P_AgcF_OldRef;
	double FACPort;
	double FACPortExpect;

	double Fsys_deathH ;//一次调频死区上限
	double Fsys_deathL;//一次调频死区下限
	double Lfds_deathH ;
	double Lfds_deathL;
	double Lfds_fset;

	

	double 	Fsys_deathHT;
	double  Fsys_deathLT;
	int MMSReadRun;
	int MMSCountSet;
	int MMSCountSetCom;
	int P0Hmi;//基准功率HMI导入
	double P0setdam ;//测试功率基准值
	uint32_t Fsys_realold_tick;
	uint32_t t;
	int GooseCtrlFlag_O;//启动
	int GooseCtrlFlag_S;//停止
	//接收压板
	int RecEMSEn;
	int RecAGCEn;
	int DispTest;

	//下发控制阈值
	double SetCThreshold;
	double MstCThreshold;
	double SubCThreshold;

	int PowerStepEn;//功率阶跃控制
	double IncrStep;//爬坡步长
	double RedcStep;//退坡步长


	int QPowerStepEn;//功率阶跃控制
	double QIncrStep;//爬坡步长
	double QRedcStep;//退坡步长


	double PowerStepRef;//步长功率
	double Pref_pcsincRef;//阶跃控制指令
	int IncrStepFlag;
	int RedcStepFlag;

	//计算
	double DeltpErrTJ;

	//惯量支撑
	double DeltFF;
	double FTempEk ;//Deltf
	double FTempEkPre;
	double Fsys_realold;
	double F_ErrorDiff;
	double DeltPF;
	double IspeFsys_death;//惯量支撑频率死区
	double IspeFPErr ;//惯量支撑有功误差率
	double IspeFsysDiff;
	int IspeTJ ;//惯量时间常数
	double IspePstation;//惯量-整站额定有功
	double IspePstationCk;//整站额定有功参考值
	double SFthreld;//滑差闭锁值
	double AbfH ;//频率异常上限值
	double AbfL ;//频率异常下限值
	double IspePstationMet;//
	int YCBDZ;
	int DecFlag;
	int DecFlagFX;

	//在线性能监测模式
	double Fsys_realMM;
	int FdCountM;
	int Operation_sectionM;
	double DeltFM;
	double DeltFCompM;
	double PfincM;
	double Pref_pcsPfmM;


	double ErrorRate;
	double P_Load; 
	int MstEn;
	int SubEn;
	int SubNunber;
	int AVCRunflag;//AVC控制勾选服务
	int AGCRunflag;//AGC控制勾选服务
	int PFMRunflag;//PFM控制勾选服务
	int PFCRunflag;//PFC控制勾选服务
	int RemoteModeFlag;//AVC远程
	int LocalModeFlag;//AVC就地
	int AVCRemoteSource;

	//动态调压
	int DVSRunflag;
	double VrefVal;//电压基准值
	double Vsys_deathH;//电压死区上限
	double Vsys_deathL;//电压死区下限
	double KVac;//电压调差系数

	int numb;
	int ByCapFlag ;
	int ByAvgFlag;
	int SF_En;
	int AbnmlFflag;
	int Lfds;
	int Ispe;
	double P0True;
	double P0TrueRef;
	int xflag;

	int RunSSTRef;

	int TestModeIncr;
	int TsetModeRedc;
	double TestModeIncrStep ;
	double TsetModeRedcStep ;
	int TsetAFMM ;
	int SF_Count;
	int SF_Cal;
	int SF_Lock;
	double SF_StatRec;
	double SF_EndRec;
	int SF_FirstFlag;
	//测试模式及测试时间
	int TestMode ;//测试模式
	int TestModeTime;//测试模式时间
	int TestModeCount;//测试时间
	int TestModeRun;//测试时间
	int TestModeRunFlag;//测试模式上送标记
	double Testchargemax ;//测试最大充电
	double Testdischargemax;//测试最大放电
	int CdpFlag;
	//tj
	int TjModeTime;//调节时间
	int TjModeCount;//调节计数
	int TjModeFlag;//调节运行
	int TjModeFlagx;//调节标称
	int TjModeFlagRun;
	int TjModeCountx;//调节标称
	int TjModeFristFlag;//首次调节
	double Pref_pcsinctjold;
	double Pref_pcsinctjoldFrist;
	int PrefTjFrist;

	//变压器保护
	int TCFEn;
	int TCPFEn;
	int TCNFEn;
	double TransformerMaxT;//变压器容限总限值
	double TranspowerS2;
	double Pccpower_SysCalMax;
	double power_need_allcal;
	double TransformerMaxCal;
	double TransRatio;
	double CTRatio;//CT变比
	double PTRatio;//PT变比
	double TsetSysF;
	//控制计算
	int  ControlP_En;
	int  ControlQ_En;
	double Pref_pcs;
	double Pref_pcsOldRef;
	double Pref_pcsinc;
	double PAgcErr;
	double FP_PIEN;
	//double PI_LimitValue;
	//double PI_LimitValue = 0;
	double PI_VLimitValue;
	double PI_QLimitValue;
	double PI_PLimitValue;
	double Q_Avc_Ref;
	double V_Avc_Ref;
	double PF_Avc_Ref;
	double P_Agc_Ref;
	double P_Agc_Ref_Orig;
	double Q_Avc_Ref_Orig;
	double P_Agc_RefRpfm;
	int P_FirstRecRefFlag;
	int P_Agc_Pfm_OldFlag;
	int  P_Agc_RefRpfmflag;
	int  P_Agc_RefRpfmflagsysf;
	double P_Agc_RefRm;
	double P_Agc_RefRmOld;
	double P_Pfm_Ref;
	double P_Pfc_Ref;
	double DeltAgc_Ref;
	double DeltPfm_Ref;
	//double P_Agc_Ref = 0;
	double Pref_pcsincf;
	//double P_Agc_localRef;
	//double P_Agc_localOldRef = 0;
	double P_Agc_OldRef;
	double Q_Avc_OldRef;
	double V_Avc_OldRef;
	double PF_Avc_OldRef;
	double P_Pfm_OldRef;
	double Prefold_pcsincf;
	//double Q_Avc_localOldRef;
	
	//double V_Avc_localOldRef;
	double  EqLossFactor;
	double  pRatio;
	int SC_Switch;
	int SC_Statu;
	int SC_StatuFlag;
	int SC_StatuFlagPrint;

	int pd_heavy_err;//重度
	int pd_err;
	double power_need_allTJ;
	double power_need_all;
	double qpower_need_all;
	double Q_battery_charge_max_all;
	double Q_battery_charge_ref;
	double Q_battery_discharge_max_all;
	double Q_battery_discharge_ref;
	double Qref_Old;
	double Q_linefixed = 0;
	//double Kq_v = 0;
	double P_battery_Online_ref;
	double P_battery_charge_max_all;
	double P_battery_charge_ref;
	double P_battery_discharge_max_all;
	double P_battery_discharge_ref;
	double PBessAll_Dvc;
	double PBessAll_DvcOld;
	double QBessAll_Dvc;
	int QPI_EN = 0; 
	int QACPI_En = 0;
	double QACPortOut = 0;
	double QACPortExpect = 0;
	double V_Qmax;
	double V_Qmin;
	double QACPort = 0;
	int VPI_EN = 0; 
	int VACPI_En = 0;
	double VACPortOut = 0;
	double VACPortExpect = 0;
	double VACPort = 0;
	int  PPI_EN = 0; 
	int  PACPI_En = 0;
	double PACPortOut = 0;
	double PACPortExpect = 0;
	double PACPort = 0;
	int VAvcMode_flag = 0;
	int QAvcMode_flag = 0;
	int QPFAvcMode_flag = 0;
	double PBessAll_Sys2 =0;
	double SysQ_Grid2 =0;
	double Q_Fixed_GridRef2 = 0;
	double Q_Fixed_GridRef = 0;
	double Qref = 0;
	double Qref_pcs = 0;
	double Qref_pcsincPF = 0;
	double Qref_pcsinc = 0;
	double Qref_pcsincAvc;
	double Qref_pcsincPfc;
	double Qref_pcsincDvs;
	double Vref_pcsinc = 0;
	double VErrorRate;
	double QErrorRate;
	double overvThreshold;
	double overpshootThreshold;
	double overqshootThreshold;
	double SysV_Diff;
	double SysVQ;
	double SysVQ_Diff;
	double K_imp;
	double Kq_v;
	double SysVQ_old;
	double SysBus_Grid_old;
	double SysQ_Grid_old;
	double SysFcal;
	double P_battery[128];
	double Q_battery[128];
	double P_BessCap[128] = { 1000 };
	double SOC[128];
	double EqTotalCapacity[128];
	double EqResidualCapacity[128];
	double EqResidualCapacityall;
	double EqTotalCapacityall;
	double EqSocMearAll;
	double EqChargeCapacity[128];
	double EqDischargeCapacity[128];
	double Totaldischarge;
	double Totalcharge;
	double ChargeTimemax ;
	double DisChargeTimemax;
	double PfmuFMin;
	double PfmuFMax;
	double PfmuFRate;
	double PfmuAcc;
	double PfmuPMin;
	double PfmuPMax;
	double PfmuPRate;
	double PfmuPPRate;
	double P_Agc_RefPmu;
	double Pref_SemCalPmu;
	double Pref_pcsincPmu;
	double FsysAcalPmu;
	double FsysBcalPmu;
	double FsysCcalPmu;
	double FsyscalPmu;
	double PBessAll_SysPmu;
	int  PSet_PfmPt;
	double PFM1s;
	double PFM2s;
	double PFM3s;
	double PFM0s;

	int PCSfaultsflag[128];
	int BMSfaultsflag[128];
	int PcsRunStateByte[128][5];
	int PcsRunMode[128][5];
	int BmsRunMode[128][5];
	int PcsTotalfaults[128][5];
	int BatTotalfaults[128][5];
	int Pcsfaults[128][20];
	int Batfaults[128][20];
	int CcntlrTotalfault[1][1];
	int Comfailure[5][1];
	int StartstopControlEn[128];
	double result_list[8];
	double result_Pcspower_list[128][4];
	double result_pcsfaultsflag_list[128][6];
	double result_bmsfaultsflag_list[128][6];
	double result_pcs_list[128][6];
	double result_pcsold_list[128][6];
	int flag_close_list[128];
	int pd_heavy_warning_list[128];
	double Q_battery_charge_maxcal_list[128];
	double Q_battery_discharge_maxcal_list[128];
	double Q_battery_list[128];             
	double P_battery_list[128];
	double Q_list[128];
	double P_list[128];
	int qd_list[128];
	int pd_list[128];



	int i_open_PCS_list[128]; 
	int j_open_PCS_list[128]; 
	int i_off_PCS_list[128];  
	int j_off_PCS_list[128];  
	int flag_wait_list[128];  
	// double result_Device_list[5][6];//设备控制令



	double VPI_tempKi;
	double VPI_tempKcor;
	double VPI_tempKp;
	double VPI_pOutMin;
	double VPI_pOutMax;
	double VPI_TempEk;
	double VPI_TempEkPre;
	double VPI_ErrorDiff;
	double VPI_ErrorInte;
	int VdCountEn;
	int VdCount;

	double VPI_pOutMinSet;
	double VPI_pOutMaxSet;

	double QPI_pOutMax;
	double QPI_pOutMin;
	double QPI_tempKi;
	double QPI_tempKcor;
	double QPI_tempKp;
	double QPI_TempEk;
	double QPI_TempEkPre;
	double QPI_ErrorDiff;
	double QPI_ErrorInte;
	int QvoutputFlag;

	
	double PPI_pOutMax;
	double PPI_pOutMin;
	double PPI_tempKi;
	double PPI_tempKcor;
	double PPI_tempKp;
	double PPI_TempEk;
	double PPI_TempEkPre;
	double PPI_ErrorDiff;
	double PPI_ErrorInte;
	int PvoutputFlag;

	int Load_shed;
	//int Instruction_source = 0;
	int AGCRemoteSource;
	double POverThold;
	double AgcErr;
	double VlotErr;
	double AvcErr;



	//print
	//int AGCENPrint = 0;
	//int AVCENPrint = 0;
	//int PFMENPrint = 0;
	//int RemoteModePrint = 0;
	//int LocalModePrint = 0;
	//double P_Agc_RefPrint = 0;
	//double V_Avc_RefPrint = 0;
	//double Q_Avc_RefPrint = 0;
	//double P_Pfm_RefPrint = 0;

	//double Fsys_realPrint = 0;
	//double SysQ_GridPrint = 0;
	//double SysBus_GridPrint = 0;
	//double PBessAll_SysPrint = 0;


	/*double Kq_vPrint = 0;
	double Q_linefixedPrint = 0;
	double QrefPrint = 0;
	double P_battery_charge_max_allPrint = 0;
	double P_battery_discharge_max_allPrint = 0;
	double Q_battery_charge_max_allPrint = 0;
	double Q_battery_discharge_max_allPrint = 0;*/

	int AGCENPrint ;
	int AVCENPrint;
	int PFMENPrint ;
	int PFCENPrint;
	int RemoteModePrint ;
	int LocalModePrint;
	int IspePrint;
	int RunSSTRefPrint;

	double P_Agc_RefPrint ;
	double V_Avc_RefPrint;
	double Q_Avc_RefPrint;
	double P_Pfm_RefPrint ;
	//double P_Agc_RefPrint ;

	double Fsys_realPrint ;
	double SysQ_GridPrint ;
	double SysBus_GridPrint ;
	double PBessAll_SysPrint ;
	double FsyscalPrint;
	double PFMRunOldRefPrint;
	int SC_SwitchPrint;
	int SC_StatuPrint;
	int MstEnPrint;
	int SubEnPrint;

	//开普打印数据用
	int FPrint;
	int F_Statu;

	int FPrintDz;
	int F_StatuDz;

	int VPrint;
	int V_Statu;

	int VPrintDz;
	int V_StatuDz;

	int ZJ_Print[50] = { 0 };
	double ZJ_Printf[50] = { 0 };
	int ZJ_Printl[128][50] = { 0 };

	double Kq_vPrint;
	double Q_linefixedPrint;
	double QrefPrint;
	double P_battery_charge_max_allPrint ;
	double P_battery_discharge_max_allPrint ;
	double Q_battery_charge_max_allPrint ;
	double Q_battery_discharge_max_allPrint ;

	int CntlrInfo[6] = { 0 }; //0:硬件故障 1:检修     //0:硬件故障 1:通讯故障  2:检修  3:主备机状态 
	int CntlrInfoOs[6] = { 0 }; 

	
	int PcsTotalfaultsPrint[128];
	double PcsInforPrint[128][6];


	int CalPrintCount = 0;
	int SampPrintCount[128] = { 0 };
	int PFMSetPrint[10] = { 0 };
	int PFMSet[10] = { 0 };
	int TestRunCount[50] = { 0 };
	int TestRunCountCal[128][ntest] = { 0 };
	int TestDelTime = 800;//50000;
	int alarmsys;
	//double px = 1000;
	//double px1 = 1003;
	//double px2 = 1005;
	//double px3 = 0;
	uint32_t secs;
	uint32_t secsget;

#ifdef __cplusplus
	}
#endif /* __cplusplus */

#endif /* _XXXX_H_ */

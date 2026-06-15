/**
 * 此处存放系统平台API所有接口，绝大部分配置接口返回bool_t，以标识配置是否成功
 * 接口函数按照调用时机可分为以下几种：
 * A）配置函数（简称A类），此类函数用于配置系统信息，必须在SYS_createDevice之后，SYS_initDevice之前调用，一般用于初始化装置配置
 * B）构建函数（简称B类），此类函数用于构建业务层逻辑，必须在SYS_initDevice之后，SYS_runDevice之前调用，包括构建RTCC、任务、定时器等
 * C）运行函数（简称C类），大部分未标记的均属于此类函数，这类函数一般都在初始化完成后才调用，一般用于读取写入数据等操作
 */
#ifndef _XH_SYSTEM_H_
#define _XH_SYSTEM_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "platform.h"

/*********************************类型声明************************************/
#if defined(_MSC_VER)
#ifdef SYSTEM_EXPORTS
#define SYS_API __declspec(dllexport)
#else
#define SYS_API __declspec(dllimport)
#endif

#elif defined(__GNUC__)
//GCC -fvisibility=hidden
#ifdef SYSTEM_EXPORTS
#define SYS_API __attribute__((visibility("default")))
#else
#define SYS_API
#endif

#else
#define SYS_API
#endif

/* AI/BI通道类型声明，AI数值类型可能在int16_t与int32_t之间取舍，具体取决于实际装置RAM空间，此处统一为AI_VALUE类型 */
typedef ai_t AI_VALUE;
typedef bi_t BI_VALUE;
typedef bo_t BO_VALUE;

/**
* 获取当前System平台库版本
* 返回版本数值，比如1.2.3，将返回0x00010203
*/
SYS_API uint32_t SYS_getVersion(void);

/* 模块ID：System平台库，FPGA固件，底层平台，运行固件 */
enum EModuleId {
	MODULE_ID_SYSTEM = 0,
	MODULE_ID_FPGA,
	MODULE_ID_PLATFORM,
	MODULE_ID_FIREWARE,
	MODULE_ID_FIREWARE2,
	MODULE_ID_BOARDBASE = 0x10000  /* 板卡地址起始，可按照EBoardAddr累加访问，部分板卡可能无型号 */
};
/**
 * 获取子模块型号
 * id：对应的子模块编码，见EModuleId
 * 返回模块的型号，最高8位标识类型，最低24位标识序号，无效返回0
 */
SYS_API uint32_t SYS_getModuleType(uint32_t id);
/**
 * 获取子模块版本，注意不一定所有模块都支持
 * id：对应的子模块编码，见EModuleId
 * 返回版本号信息，规则与平台版本号一致，比如1.2.3，将返回0x00010203，无效返回0
 */
SYS_API uint32_t SYS_getModuleVersion(uint32_t id);
/**
 * 获取子模块CRC16校验信息
 * id：对应的子模块编码，见EModuleId
 * 返回16位的（CRC码 | 0x10000)，注意不一定所有模块都支持，无效将返回0
 */
SYS_API uint32_t SYS_getModuleCrc16(uint32_t id);

/*********************************启动接口************************************/
/* 初始化主要分5步进行：
 * 1）调用SYS_createDevice构建设备
 * 2）调用[A类函数]进行配置工作：配置AI/BI等端子与通道信息
 * 3）调用SYS_initDevice根据配置初始化设备
 * 4）调用[B类函数]进行应用层业务构建：创建各种任务，注册公共计算等
 * 5）调用SYS_runDevice开始运行逻辑
 */

/* 启动函数，构建设备 */
SYS_API bool_t SYS_createDevice(void);
/* 启动函数，初始化设备 */
SYS_API bool_t SYS_initDevice(void);
/* 启动函数，设备开始运行，如果无错误发生某些平台下此函数将一直阻塞 */
SYS_API bool_t SYS_runDevice(void);
/* 主函数最后调用此接口，用于错误收集与处理 */
SYS_API void SYS_runError(void);

/* 装置运行状态：初始状态，已经构建，已经初始化，正在运行，运行错误 */
enum ERunState { RUN_STATE_NONE, RUN_STATE_CREATED, RUN_STATE_INITED, RUN_STATE_WORKING, RUN_STATE_ERROR };
/* 查询运行状态 */
SYS_API uint32_t SYS_getRunState(void);

/*********************************配置接口************************************/

/* 装置类型 */
enum EDeviceType {
	/* 定制综合保护，定制合并单元，定制调理单元 */
	DEVICE_TYPE_PROT, DEVICE_TYPE_MU, DEVICE_TYPE_CU,
	/* 同步采样装置 */
	DEVICE_TYPE_SAV = 100,
	/* 无采样控制装置 */
	DEVICE_TYPE_CTRL = 999
};
/**
 * [A类函数]指定装置类型，不同平台会有不同的默认类型，且不一定支持所有类型，一般使用默认即可，如果需要配置，请第一个调用
 * type：设备类型，参见EDeviceType
 */
SYS_API bool_t SYS_setDeviceType(uint32_t type);
/* [A类函数]设置装置为从模式，从模式一般作为辅助板卡配合主板工作，将不参与管理其它子板，并停止输出控制 */
SYS_API bool_t SYS_setFollowMode(bool_t enabled);

/**
 * [A类函数]配置数据采样率，该采样率是应用层数据的采样率，返回是否配置成功
 * freq：指定采样率，不同平台默认采样率不同
 */
SYS_API bool_t SYS_setSampleRate(uint32_t freq);
/**
* [A类函数]配置实时计算间隔，返回是否配置成功
* pts：实时计算采样间隔数目，默认1，表示每点都参与计算
*/
SYS_API bool_t SYS_setRtdbPeriod(uint32_t pts);
/**
* [A类函数]配置实时采样数据缓存点数，返回是否配置成功，特殊优化情况下可根据需要配置，不配置将采用平台默认值
* pts：实时采样数据缓存点数
*/
SYS_API bool_t SYS_setRtdbDataCapacity(uint32_t pts);
/**
 * [A类函数]配置实时采样外部数据缓存，返回是否配置成功，用于特殊优化场景，不配置将使用平台默认缓存
 * buff：实时采样外部缓存地址，配置后内部采样数据缓存将尝试使用此地址
 * size：实时采样外部缓存大小，确保提供缓存尺寸必须大于采样缓存实际需求，否则会导致初始化失败
 */
SYS_API bool_t SYS_setRtdbDataBuffer(void* buff, uint32_t size);
/**
 * [A类函数]设置前置采样采样率，仅用于部分支持前置采样或重采样的平台
 * freq：指定采样率
 */
SYS_API bool_t SYS_setPresampleRate(uint32_t freq);
/* [A类函数]设置前置采样延迟点数，仅用于部分支持前置采样或重采样的平台 */
SYS_API bool_t SYS_setPresampleDelayPts(uint32_t pts);

/* 对时源枚举 */
enum EClockSource {
	/* 无对时，光B码对时，电B码对时 */
	CLOCK_SRC_NONE, CLOCK_SRC_FIRIGB, CLOCK_SRC_EIRIGB,
	/* 特殊对时配置，包括指定端口对时，仅部分平台支持 */
	CLOCK_SRCE_FIRIGB1 = 1000, CLOCK_SRCE_FIRIGB2,
	CLOCK_SRCE_EIRIGB1 = 2000, CLOCK_SRCE_EIRIGB2
};
/* [A类函数]配置对时源，默认无对时源 */
SYS_API bool_t SYS_setClockSource(uint32_t type);
/**
 * [A类函数]对时源时区设置
 * zone：时区-12~12
 */
SYS_API bool_t SYS_setClockSourceTimeZone(int32_t zone);

/* 板卡地址区间，具体装置支持类型受限于平台功能 */
enum EBoardAddr {
	BOARD_ADDR_MCU = 0,		/* MCU板卡地址，0代表MCU自身能力 */
	BOARD_ADDR_LOCAL = 1,	/* 本地控制板卡地址，一般指CPU控制的背部总线板卡 */
	BOARD_ADDR_FBUS = 32,	/* 本地FPGA总线地址，一般指FPGA控制的背部总线板卡 */
	BOARD_ADDR_FUART = 64,	/* 光串口连接的就地采集箱或装置 */
	BOARD_ADDR_PACK = 0x8000,	/* 虚拟报文起始地址，一般指具有组网能力的网络报文，如SMV与GOOSE */
	BOARD_MAX_ADDR = 0xFFFFU	/* 目前最大地址区间 */
};
/**
* [A类函数]配置模拟量输入板卡
* addr：板卡地址，暂时要求按照addr从小到大顺序配置
* aiNum：板卡上实际AI端子数目
* 注意：目前AI板卡只能配置AI输入端子
*/
SYS_API bool_t SYS_newAIBoard(uint32_t addr, uint32_t aiNum);
/**
* [A类函数]配置模拟量输出板卡
* addr：板卡地址，暂时要求按照addr从小到大顺序配置
* aoNum：板卡上实际AO端子数目
* 注意：目前AO板卡只能配置AO输出端子
*/
SYS_API bool_t SYS_newAOBoard(uint32_t addr, uint32_t aoNum);
/**
* [A类函数]配置开关量板卡
* addr：板卡地址，暂时要求按照addr从小到大顺序配置
* biNum：板卡上实际开入端子数目
* boNum：板卡上实际开出端子数目
* 注意：目前IO板卡只能配置BI与BO端子
*/
SYS_API bool_t SYS_newIOBoard(uint32_t addr, uint32_t biNum, uint32_t boNum);
/**
* [A类函数]配置测量量板卡(测量控制板卡)
* addr：板卡地址，暂时要求按照addr从小到大顺序配置
* miNum：板卡上实际测量量输入端子数目
* moNum：板卡上实际测量量输出端子数目
* 注意：目前MC板卡只能配置MI与MO端子
*/
SYS_API bool_t SYS_newMCBoard(uint32_t addr, uint32_t miNum, uint32_t moNum);
/**
* [A类函数]可选，配置测量量板卡刷新速率，测量量适用于慢速刷新，使用此函数配置板卡刷新率
*/
SYS_API bool_t SYS_setMCBoardRate(uint32_t addr, uint32_t rate);
/**
 * [A类函数]配置接收虚拟板卡，主要指各种订阅的报文
 * addr：板卡地址，暂时要求按照addr从小到大顺序配置，虚拟地址需放最后，虚拟地址之间无需排序
 * aiNum：订阅报文中的模拟量数目（GOOSE与SMV报文此参数可选，可用作成员数目，也可填0）
 * biNum：订阅报文中的开关量数目（GOOSE与SMV报文此参数无效，填0即可）
 */
SYS_API bool_t SYS_newRxBoard(uint32_t addr, uint32_t aiNum, uint32_t biNum);
/**
 * [A类函数]配置发送虚拟板卡，主要指各种发送的报文
 * addr：板卡地址，暂时要求按照addr从小到大顺序配置，虚拟地址需放最后，虚拟地址之间无需排序
 * aoNum：发布报文中的模拟量数目（GOOSE与SMV报文此参数可选，可用作成员数目，也可填0）
 * boNum：发布报文中的开关量数目（GOOSE与SMV报文此参数无效，填0即可）
 */
SYS_API bool_t SYS_newTxBoard(uint32_t addr, uint32_t aoNum, uint32_t boNum);

enum EFt3Format {
	FT3_FORMAT_STDEX = 0,	/* 国网标准扩展帧，22路模拟量（16位） */
	FT3_FORMAT_SH01,		/* 自定义01类型帧，18路模拟量（16位），32路开关量 */
	FT3_FORMAT_SH02,		/* 自定义02类型帧，22路模拟量（16位），32路开关量，8字节控制字 */
	FT3_FORMAT_SH03,		/* 自定义03类型帧，无模拟量，32路开关量，16字节控制字 */
	FT3_FORMAT_FT01,		/* 电子互感器单路报文帧，1路模拟量（32位） */
	FT3_FORMAT_FT03			/* 电子互感器三路报文帧，3路模拟量（32位） */
};
enum EFt3Code {
	FT3_CODE_MANCH = 0,		/* 曼切斯特编码，FT3默认编码 */
	FT3_CODE_UART			/* 异步串行码 */
};
/* FT3配置 */
typedef struct ft3_config {
	uint16_t format;	/* 报文格式，见EFt3Format */
	uint16_t code;		/* 编码，见EFt3Code */
	uint32_t bandwidth;	/* 带宽，单位bps */
	uint16_t ld;		/* LD标识 */
	uint16_t ln;		/* LN标识 */
	uint16_t dataSet;	/* DataSet标识 */
	uint16_t phsAArtg;	/* 额定电流，标准扩展帧参数 */
	uint16_t neutArtg;	/* 额定中性电流，标准扩展帧参数 */
	uint16_t phsAVrtg;	/* 额定电压，标准扩展帧参数 */
	union ft3_comm_config {
		uint32_t all;
		struct ft3_uart {
			uint8_t dataBit;	/* 数据位 */
			uint8_t stopBit;	/* 停止位 */
			uint8_t parityBit;	/* 校验位 */
			uint8_t resv;
		} uart;
	} comm;				/* 通讯参数 */
} FT3_CONFIG;
/* [A类函数]设置发送报文FT3格式 */
SYS_API bool_t SYS_setTxBoardFt3(uint32_t addr, const FT3_CONFIG* cfg);
/* [A类函数]设置接收报文FT3格式 */
SYS_API bool_t SYS_setRxBoardFt3(uint32_t addr, const FT3_CONFIG* cfg);
/* [A类函数]发送FT3报文板卡的快速配置接口，等同SYS_newTxBoard与SYS_setTxBoardFt3的合并调用 */
SYS_API bool_t SYS_newTxBoardFt3(uint32_t addr, const FT3_CONFIG* cfg, uint32_t aoNum, uint32_t boNum);
/* [A类函数]接收FT3报文板卡的快速配置接口，等同SYS_newRxBoard与SYS_setRxBoardFt3的合并调用 */
SYS_API bool_t SYS_newRxBoardFt3(uint32_t addr, const FT3_CONFIG* cfg, uint32_t aiNum, uint32_t biNum);

typedef struct goose_config {
	uint8_t dstMac[6];
	uint8_t srcMac[6];
	uint32_t appId;
	const char* goId;
	const char* gocbRef;
	const char* datSet;
	bool_t ndsCom;
	uint32_t confRev;
	uint32_t minTime;
	uint32_t maxTime;
} GOOSE_CONFIG;
enum EGooseEntryType {
	GOOSE_ENTRY_TYPE_BOOL, GOOSE_ENTRY_TYPE_DBPOS, GOOSE_ENTRY_TYPE_INT, GOOSE_ENTRY_TYPE_UINT, GOOSE_ENTRY_TYPE_FLOAT
};
enum EGooseEntryOpts {
	/* 带时间T、带品质Q、先时间T后品质Q，先品质Q后时间T */
	GOOSE_ENTRY_OPT_T = 1, GOOSE_ENTRY_OPT_Q = 2, GOOSE_ENTRY_OPT_TQ = 5, GOOSE_ENTRY_OPT_QT = 6
};
SYS_API bool_t SYS_setTxBoardGoose(uint32_t addr, const GOOSE_CONFIG* cfg);
SYS_API bool_t SYS_setRxBoardGoose(uint32_t addr, const GOOSE_CONFIG* cfg);
/* [A类函数]发送GOOSE报文板卡的快速配置接口，等同SYS_newTxBoard与SYS_setTxBoardGoose的合并调用 */
SYS_API bool_t SYS_newTxBoardGoose(uint32_t addr, const GOOSE_CONFIG* cfg, uint32_t entryNum);
/* [A类函数]订阅GOOSE报文板卡的快速配置接口，等同SYS_newRxBoard与SYS_setRxBoardGoose的合并调用 */
SYS_API bool_t SYS_newRxBoardGoose(uint32_t addr, const GOOSE_CONFIG* cfg, uint32_t entryNum);
/* [A类函数]设置发送的GOOSE报文成员信息，对于发送报文，所有端子必须指定类型 */
SYS_API bool_t SYS_setTxBoardGooseEntry(uint32_t addr, uint32_t index, uint32_t type, uint32_t opts);
/* [A类函数]设置订阅的GOOSE报文成员信息，对订阅的端子必须指定类型，未订阅的端子可根据需要选择是否指定 */
SYS_API bool_t SYS_setRxBoardGooseEntry(uint32_t addr, uint32_t index, uint32_t type, uint32_t opts);
/* [A类函数]设置发送报文VLAN支持，仅针对过程层网络报文，默认不开启 */
SYS_API bool_t SYS_setTxBoardVlan(uint32_t addr, uint16_t vlanId, uint16_t vlanPri);
/* [A类函数]设置发送报文网口掩码，仅针对过程层网络报文，默认只开启A网，多网口特性仅部分平台支持 */
SYS_API bool_t SYS_setTxBoardPortMask(uint32_t addr, uint32_t mask, uint32_t maskBak);
/* [A类函数]设置接收报文网口掩码，仅针对过程层网络报文，默认只开启A网，多网口特性仅部分平台支持 */
SYS_API bool_t SYS_setRxBoardPortMask(uint32_t addr, uint32_t mask, uint32_t maskBak);

/* 发送采样脉冲选项：是否极性取反 */
enum ETxSamplePulseOpts {
	TXSAMPLEPULSE_OPT_INVERT = 1
};
/*
 * [A类函数]配置发送口为采样脉冲
 * addr：板卡地址，此发送端口如果指定为采样脉冲，将与发送报文互相冲突
 * rate：脉冲频率，备用，默认填0使用硬件统一采样频率
 * opts：特殊选项，备用，目前默认为0
 */
SYS_API bool_t SYS_newTxBoardSamplePulse(uint32_t addr, uint32_t rate, uint32_t opts);

enum ERemoteBlockType {
	REMOTEBLOCK_TYPE_READ, REMOTEBLOCK_TYPE_WRITE
};
typedef void* REMOTEBLOCK_HANDLE;
/**
* [A类函数]创建跨装置远程共享控制字，通过光口报文收发实现，返回操作句柄，必须类似物理端子一样顺序注册
* addr：板卡地址，必须在相同板卡地址的板卡接口SYS_newXXBoard之后配置
* type：控制字类型，可读块只能与RxBoard关联，可写块只能与TxBoard关联
* pos：控制字在报文中所有控制块字节中的偏移（允许仅使用报文中一部分控制字，各控制块不允许重叠）
* size：控制字大小，单位字节
*/
SYS_API REMOTEBLOCK_HANDLE SYS_newRemoteBlock(uint32_t addr, uint32_t type, uint32_t pos, uint32_t size);
/**
* 读远程共享控制字，返回实际数据读取大小，出错返回-1
* handle：控制字句柄
* pos：读取偏移位置
* buff：读缓存地址
* size：缓存大小
*/
SYS_API int32_t SYS_readRemoteBlock(REMOTEBLOCK_HANDLE handle, uint32_t pos, void* buff, uint32_t size);
/**
* 写远程共享控制字，返回实际数据读取大小，出错返回-1
* handle：控制字句柄
* pos：写偏移位置
* data：写数据首地址
* size：数据大小
*/
SYS_API int32_t SYS_writeRemoteBlock(REMOTEBLOCK_HANDLE handle, uint32_t pos, const void* data, uint32_t size);

/**
 * [A类函数]将可写控制字的数据来源映射为某可读控制字，可用于转发透传，两个控制字大小必须一致
 * out：要发送的可写控制字句柄（必须为可写类型）
 * src：映射的数据来源控制字句柄（必须为可读类型）
 */
SYS_API bool_t SYS_setRemoteBlockMap(REMOTEBLOCK_HANDLE out, REMOTEBLOCK_HANDLE src);

/* AI端子选项 */
enum EAITerminalOpts {
	/* 交流电压、交流电流、直流电压、直流电流 */
	AI_TERMINAL_ACV, AI_TERMINAL_ACA, AI_TERMINAL_DCV, AI_TERMINAL_DCA
};
/**
 * [A类函数]配置AI或虚拟板卡上的端子信息，返回AI全局物理端子号，失败返回-1
 * addr：板卡地址，端子配置必须接着相同板卡地址的新建板卡系列接口SYS_newXXBoard之后配置
 * index：要引用的物理端子，从0开始编号，不需要的物理端子可以跳过，但必须从小到大顺序配置
 * opts：选项配置，用于指定特殊类型与用途，参考EAITerminalOpts
 */
SYS_API int32_t SYS_newAITerminal(uint32_t addr, uint32_t index, uint32_t opts);
/* AO端子选项 */
enum EAOTerminalOpts {
	/* 硬件默认不关心，直流电流、直流电压 */
	AO_TERMINAL_NONE, AO_TERMINAL_DCA, AO_TERMINAL_DCV
};
/**
 * [A类函数]配置AO或虚拟板卡上模拟量输出，返回AO全局物理端子号，失败返回-1
 * addr：板卡地址，端子配置必须接着相同板卡地址的新建板卡系列接口SYS_newXXBoard之后配置
 * index：要配置的物理端子，从0开始编号
 * opts：选项配置，用于指定特殊类型与用途，具体取值参考：EAOTerminalOpts
 */
SYS_API int32_t SYS_newAOTerminal(uint32_t addr, uint32_t index, uint32_t opts);
/**
 * [A类函数]配置IO或虚拟板卡上的开入端子信息，返回BI全局物理端子号，失败返回-1
 * addr：板卡地址，端子配置必须接着相同板卡地址的新建板卡系列接口SYS_newXXBoard之后配置
 * index：要引用的物理端子，从0开始编号，不需要的物理端子可以跳过，但必须从小到大顺序配置
 */
SYS_API int32_t SYS_newBITerminal(uint32_t addr, uint32_t index);
/**
 * [A类函数]配置IO或虚拟板卡上的开出端子信息，返回BO全局物理端子号，失败返回-1
 * addr：板卡地址，端子配置必须接着相同板卡地址的新建板卡系列接口SYS_newXXBoard之后配置
 * index：要引用的物理端子，从0开始编号，不需要的物理端子可以跳过，但必须从小到大顺序配置
 */
SYS_API int32_t SYS_newBOTerminal(uint32_t addr, uint32_t index);

/* MI端子选项 */
enum EMITerminalOpts {
	/* 指定数据类型，不指定则默认自动转换为浮点 */
	MI_TERMINAL_INT = 0x100, MI_TERMINAL_UINT, MI_TERMINAL_FLOAT
};
/**
* [A类函数]配置MC或虚拟板卡上的测量量输入端子信息，返回MI全局物理端子号，失败返回-1
* addr：板卡地址，端子配置必须接着相同板卡地址的新建板卡系列接口SYS_newXXBoard之后配置
* index：要引用的物理端子，从0开始编号，不需要的物理端子可以跳过，但必须从小到大顺序配置
* opts：选项配置，用于指定特殊类型与用途，参考EMITerminalOpts，默认0
*/
SYS_API int32_t SYS_newMITerminal(uint32_t addr, uint32_t index, uint32_t opts);

/* MO端子选项 */
enum EMOTerminalOpts {
	/* 硬件默认不关心，直流电流、直流电压 */
	MO_TERMINAL_NONE, MO_TERMINAL_DCA, MO_TERMINAL_DCV,
	/* 指定数据类型，不指定则默认自动转换为浮点 */
	MO_TERMINAL_INT = 0x100, MO_TERMINAL_UINT, MO_TERMINAL_FLOAT
};
/**
* [A类函数]配置MC或虚拟板卡上的测量量输出端子信息，返回MO全局物理端子号，失败返回-1
* addr：板卡地址，端子配置必须接着相同板卡地址的新建板卡系列接口SYS_newXXBoard之后配置
* index：要引用的物理端子，从0开始编号，不需要的物理端子可以跳过，但必须从小到大顺序配置
* opts：选项配置，用于指定特殊类型与用途，具体取值参考：EMOTerminalOpts
*/
SYS_API int32_t SYS_newMOTerminal(uint32_t addr, uint32_t index, uint32_t opts);

/* [A类函数]指定AO端子的映射信息，从AI端子中映射，注意此功能需要硬件支持请根据实际硬件选择 */
SYS_API bool_t SYS_setAOTerminalMap(uint32_t aoTml, uint32_t aiTml);
/* [A类函数]指定BO端子的直接映射信息，直接映射的BO端子无法再映射到逻辑通道 */
SYS_API bool_t SYS_setBOTerminalMap(uint32_t aoTml, uint32_t biTml);
/* [A类函数]设置AI转换系数，此系数根据硬件不同生效机制不同（供硬件使用，如32位数据转16位） */
SYS_API bool_t SYS_setAITerminalFactor(uint32_t tml, float factor);
/* [A类函数]设置AO转换系数，此系数根据硬件不同生效机制不同 */
SYS_API bool_t SYS_setAOTerminalFactor(uint32_t tml, float factor);
/* [A类函数]设置AO转换范围，此数值根据硬件不同生效机制不同 */
SYS_API bool_t SYS_setAOTerminalInputRange(uint32_t tml, float minVal, float maxVal);

/**
 * [A类函数]可选配置，设置AI物理端子是否反相，默认不反相，多用于适配外部接线错误
 * tml：AI物理端子号
 * invert：是否反相
 */
SYS_API bool_t SYS_setAIInvert(uint32_t tml, bool_t invert);
/**
 * [A类函数]可选配置，设置BI物理端子消抖时间，默认不消抖
 * tml：BI物理端子号
 * us：消抖时间，单位微秒（实际消抖精度受平台限制）
 */
SYS_API bool_t SYS_setBIDebounce(uint32_t tml, uint32_t us);

/**
 * [A类函数]可选配置，构建并设置AI逻辑通道数目，是其它AI逻辑通道配置的前置函数；可不配置，默认与物理端子一致
 * num：AI逻辑通道总数
 */
SYS_API bool_t SYS_setAIChannelCount(uint32_t num);
/**
 * [A类函数]可选配置，构建并设置BI逻辑通道数目，是其它BI逻辑通道配置的前置函数；可不配置，默认与物理端子一致
 * num：BI逻辑通道总数
 */
SYS_API bool_t SYS_setBIChannelCount(uint32_t num);
/**
 * [A类函数]可选配置，构建并设置BO逻辑通道数目，是其它BO逻辑通道配置的前置函数；可不配置，默认与物理端子一致
 * num：BO逻辑通道总数
 */
SYS_API bool_t SYS_setBOChannelCount(uint32_t num);
/**
* [A类函数]可选配置，构建并设置MI逻辑通道数目，是其它MI逻辑通道配置的前置函数；可不配置，默认与物理端子一致
* num：MI逻辑通道总数
*/
SYS_API bool_t SYS_setMIChannelCount(uint32_t num);
/**
* [A类函数]可选配置，构建并设置MO逻辑通道数目，是其它MO逻辑通道配置的前置函数；可不配置，默认与物理端子一致
* num：MO逻辑通道总数
*/
SYS_API bool_t SYS_setMOChannelCount(uint32_t num);

enum EAIChannelType {
	/* 普通交流电压，普通交流电流，普通直流电压，普通直流电流 */
	AI_CHANNEL_ACV, AI_CHANNEL_ACA, AI_CHANNEL_DCV, AI_CHANNEL_DCA,
	/* A相电压，B相电压，C相电压，N相电压 */
	AI_CHANNEL_UA, AI_CHANNEL_UB, AI_CHANNEL_UC, AI_CHANNEL_UN,
	/* A相电流，B相电流，C相电流，N相电流 */
	AI_CHANNEL_IA, AI_CHANNEL_IB, AI_CHANNEL_IC, AI_CHANNEL_IN
};
/**
 * [A类函数]可选配置，设置AI通道名称与配置，如果需要配置，请先手动构建AI逻辑通道
 * chn：AI逻辑通道号，从0开始编号
 * name：AI通道名称
 * type：AI通道类型，参考EAIChannelType
 * secRate：标幺值到二次值的默认比例系数，默认为1
 * secUnit：二次值单位，可为空
 * priRate：标幺值到一次值的默认比例系数
 * priUnit：一次值单位，可为空
 */
SYS_API bool_t SYS_setAIChannelConfig(uint32_t chn, uint32_t type, const char* name, float secRate, const char* secUnit, float priRate, const char* priUnit);
/**
 * [A类函数]可选配置，设置BI通道名称与配置，如果需要配置，请先手动构建BI逻辑通道
 * chn：BI逻辑通道号，从0开始编号
 * name：BI通道名称
 */
SYS_API bool_t SYS_setBIChannelConfig(uint32_t chn, const char* name);
/**
* [A类函数]可选配置，设置BO通道名称与配置，如果需要配置，请先手动构建BO逻辑通道
* chn：BO逻辑通道号，从0开始编号
* name：BO通道名称
*/
SYS_API bool_t SYS_setBOChannelConfig(uint32_t chn, const char* name);

/**
 * [A类函数]可选配置，设置AI通道到AI物理端子的映射配置，未配置时，默认与物理端子一对一顺序映射
 * chn：AI逻辑通道号，从0开始编号
 * tml：AI物理端子索引，从0开始编号
 */
SYS_API bool_t SYS_setAIChannelMap(uint32_t chn, uint32_t tml);
/**
* [A类函数]可选配置，设置BI通道到BI物理端子的映射配置，未配置时，默认与物理端子一对一顺序映射
* chn：BI逻辑通道号，从0开始编号
* tml：BI物理端子索引，从0开始编号
*/
SYS_API bool_t SYS_setBIChannelMap(uint32_t chn, uint32_t tml);
/**
* [A类函数]可选配置，设置BO通道到BO物理端子的映射配置，未配置时，默认与物理端子一对一顺序映射
* chn：BO逻辑通道号，从0开始编号
* tml：BO物理端子索引，从0开始编号
*/
SYS_API bool_t SYS_setBOChannelMap(uint32_t tml, uint32_t chn);
/**
* [A类函数]可选配置，设置MI通道到MI物理端子的映射配置，未配置时，默认与物理端子一对一顺序映射
* chn：MI逻辑通道号，从0开始编号
* tml：MI物理端子索引，从0开始编号
*/
SYS_API bool_t SYS_setMIChannelMap(uint32_t chn, uint32_t tml);
/**
* [A类函数]可选配置，设置MO通道到MO物理端子的映射配置，未配置时，默认与物理端子一对一顺序映射
* chn：MO逻辑通道号，从0开始编号
* tml：MO物理端子索引，从0开始编号
*/
SYS_API bool_t SYS_setMOChannelMap(uint32_t tml, uint32_t chn);
/**
 * [A类函数]可选配置，新建虚拟模拟通道，成功返回通道索引，失败返回-1
 * name：通道名称，如果不关心可传空指针
 * factor：录波通道转换系数，将标幺数值转换为录波存储类型的系数值（用于录波转换）
 */
SYS_API int32_t SYS_newVAChannel(const char* name, float factor);
/**
* [A类函数]可选配置，设置虚拟模拟通道通道名称与配置
* chn：VA逻辑通道号，从0开始编号
* type：VA通道类型，备用
* secRate：标幺值到二次值的默认比例系数，默认为1
* secUnit：二次值单位，可为空
* priRate：标幺值到一次值的默认比例系数
* priUnit：一次值单位，可为空
*/
SYS_API bool_t SYS_setVAChannelConfig(uint32_t chn, uint32_t type, float secRate, const char* secUnit, float priRate, const char* priUnit);
/**
* [A类函数]可选配置，新建虚拟开关通道，成功返回通道索引，失败返回-1
* name：通道名称，如果不关心可传空指针
*/
SYS_API int32_t SYS_newVBChannel(const char* name);
/**
* [A类函数]可选配置，使能此BI通道的开入事件报告记录
* chn：BI逻辑通道号，从0开始编号
* enabled：是否使能，默认关闭
*/
SYS_API bool_t SYS_enableBIChannelReport(uint32_t chn, bool_t enabled);
/**
* [A类函数]可选配置，使能此BO通道的开出事件报告记录
* chn：BO逻辑通道号，从0开始编号
* enabled：是否使能，默认关闭
*/
SYS_API bool_t SYS_enableBOChannelReport(uint32_t chn, bool_t enabled);
/**
* [A类函数]可选配置，使能系统内部告警报告
* enabled：是否使能，默认关闭
*/
SYS_API bool_t SYS_enableAlarmReport(bool_t enabled);
/**
* [A类函数]可选配置，初始化录波采样率，默认使用采样频率
* freq：采样率，应小于或等于系统采样率
*/
SYS_API bool_t SYS_setRecordRate(uint32_t freq);
/**
* [A类函数]可选配置，初始化静态录波采样率(即长录波）
* freq：采样率，应小于或等于系统采样率，一般取值500~1500，默认1000Hz
*/
SYS_API bool_t SYS_setStaticRecordRate(uint32_t freq);
/**
* [A类函数]可选配置，使能静态录波功能(即长录波），一般来说录波模块静态录波功能开启时，暂态录波将失效
* enabled：是否使能，默认关闭
*/
SYS_API bool_t SYS_enableStaticRecord(bool_t enabled);
/**
* [A类函数]可选配置，使能AI通道录波，默认所有AI通道都启用录波
* index：AI通道索引
* enabled：是否使能，默认开启
*/
SYS_API bool_t SYS_enableAIChannelRecord(uint32_t index, bool_t enabled);
/**
* [A类函数]可选配置，使能BI通道录波，默认所有BI通道都启用录波
* index：BI通道索引
* enabled：是否使能，默认开启
*/
SYS_API bool_t SYS_enableBIChannelRecord(uint32_t index, bool_t enabled);
/**
* [A类函数]可选配置，使能虚拟模拟通道录波，默认所有VA通道都启用录波
* index：VAI通道索引
* enabled：是否使能，默认开启
*/
SYS_API bool_t SYS_enableVAChannelRecord(uint32_t index, bool_t enabled);
/**
* [A类函数]可选配置，使能虚拟开关通道录波，默认所有VB通道都启用录波
* index：VBI通道索引
* enabled：是否使能，默认开启
*/
SYS_API bool_t SYS_enableVBChannelRecord(uint32_t index, bool_t enabled);
/**
* [A类函数]可选配置，配置录波文件容量配置，一般不建议对容量进行修改，平台会根据规格选取默认的容量参数
* size：录波单个文件最大大小，一般建议8kB到32MB之间
* num：录波文件最大数目，这是个建议值，平台会根据此值进行调整，一般建议16~256之间
* 配置录波容量时需要注意不要超过平台存储区2/3容量，否则可能导致初始化自检失败
*/
SYS_API bool_t SYS_setRecordFileCapacity(uint32_t size, uint32_t num);
/**
 * 配置录波采样A段时间（故障前）
 * ms：A段时间值，随平台而定，一般取值20~200ms，默认60ms
 */
SYS_API bool_t SYS_setRecordATime(uint32_t ms);
/**
* 配置录波采样B段时间（故障后）
* ms：B段时间值，随平台而定，一般取值20~3000ms，默认120ms
*/
SYS_API bool_t SYS_setRecordBTime(uint32_t ms);
/**
* 配置静态录波时间（长录波），一般不要超过底层录波最大文件大小
* ms：时间值，0表示不设置大小，一般取值10秒到1小时之间，默认0
*/
SYS_API bool_t SYS_setStaticRecordTime(uint32_t ms);
/*
 * 设置AI的录波转换系数（从采集量到录波存储的转换系数，特殊情况需要配置）
 * chn：通道索引
 * rate：比例系数
 */
SYS_API bool_t SYS_setAIRecordFactor(uint32_t chn, float rate);
/*
 * 设置AI的二次变比系数（从标幺值到二次值的系数）
 * chn：通道索引
 * rate：比例系数
 */
SYS_API bool_t SYS_setAISecondaryRate(uint32_t chn, float rate);
/*
* 设置AI的一次变比系数（从标幺值到一次值的系数）
* chn：通道索引
* rate：比例系数
*/
SYS_API bool_t SYS_setAIPrimaryRate(uint32_t chn, float rate);
/**
 * 设置MO通道死区变化阈值，小于阈值区内的变化，将不部分触发部分输出（如GOOSE）
 * chn：通道索引
 * val：变化阈值
 */
SYS_API bool_t SYS_setMOChannelDeadZone(uint32_t chn, float val);
/*
* 设置虚拟模拟通道的二次变比系数（从标幺值到二次值的系数）
* chn：通道索引
* rate：比例系数
*/
SYS_API bool_t SYS_setVASecondaryRate(uint32_t chn, float rate);
/*
* 设置虚拟模拟通道的一次变比系数（从标幺值到一次值的系数）
* chn：通道索引
* rate：比例系数
*/
SYS_API bool_t SYS_setVAPrimaryRate(uint32_t chn, float rate);
/* 禁用GOOSE发送 */
SYS_API bool_t SYS_disableTxGooseByIndex(uint32_t index, bool_t disable);

/* 网络配置 */
typedef struct network {
	uint8_t addr[4];	/* IP地址，例如addr[4] = { 192, 168, 100, 100 } */
	uint8_t mask[4];	/* 子网掩码 */
	uint8_t gate[4];	/* 网关（可不填） */
} NETWORK_CONFIG;
/**
 * [A类函数]网络配置初始化
 * port：网口索引，从0开始编号，目前版本中内部网络数目固定为2个
 * cfg：要配置的网络配置信息
 * force：强制以当前配置为准，否则优先使用参数中指定预存的IP地址
 */
SYS_API bool_t SYS_setNetworkConfig(uint32_t port, const NETWORK_CONFIG* cfg, bool_t force);
/**
 * 设置网口的IP地址，实时生效
 * port：网口索引，从0开始编号，目前版本中内部网络数目固定为2个
 * cfg：要配置的网络配置信息
 * save：配置是否固化到系统参数区，这样掉电重启后仍可以生效
 */
SYS_API bool_t SYS_setNetworkAddress(uint32_t port, const NETWORK_CONFIG* cfg, bool_t save);
/**
* 获取网口当前的IP地址
* port：网口索引，从0开始编号，目前版本中内部网络数目固定为2个
* cfg：存储获取的网络配置信息
*/
SYS_API bool_t SYS_getNetworkAddress(uint32_t port, NETWORK_CONFIG* cfg);
/**
* 获取网口的数目
*/
SYS_API uint32_t SYS_getNetworkCount(void);
/**
 * 设置默认网关，默认网关应该与某网口的网关配置一致
 * gate：四字节网关IP地址
 */
SYS_API bool_t SYS_setNetworkDefaultGate(const uint8_t* gate);
/**
 * 设置默认网口，与SYS_setNetworkDefaultGate作用相同
 * port：网口索引，从0开始编号
 */
SYS_API bool_t SYS_setNetworkDefaultPort(uint32_t port);
/**
 * 获取默认网口索引
 */
SYS_API uint32_t SYS_getNetworkDefaultPort(void);
/**
 * 设置用户密码，建议使用0~9数字，最多支持8位密码，此密码多用于HMI操作
 * dat：密码字符串
 * len：密码字符串长度
 */
SYS_API bool_t SYS_setUserPassword(const char* dat, uint32_t len);
/**
 * 设置系统密码，建议使用0~9数字，最多支持8位密码，此密码多用于HMI操作
 * dat：密码字符串
 * len：密码字符串长度
 */
SYS_API bool_t SYS_setSystemPassword(const char* dat, uint32_t len);
/**
 * 校验用户密码
 * dat：密码字符串
 * len：密码字符串长度
 */
SYS_API bool_t SYS_checkUserPassword(const char* dat, uint32_t len);
/**
* 校验系统密码
* dat：密码字符串
* len：密码字符串长度
*/
SYS_API bool_t SYS_checkSystemPassword(const char* dat, uint32_t len);

/*********************************调试校正************************************/
/* 此组接口提供调试校正功能，多用于出厂或现场使用 */

/**
 * 模拟通道零漂校正，以物理端子为单位进行校正，校正后零漂将固化在装置内
 * tml：AI物理端子号，从0开始编号
 */
SYS_API bool_t SYS_adjustAIOffset(uint32_t tml);
/**
 * 模拟通道系数校正，以物理端子为单位进行校正，校正后系数将固化在装置内
 * tml：AI物理端子号，从0开始编号
 * val：当前校正时外部加量的模拟值，一般为二次额定值
 * mode：整定模式，0按通道类型整定，1按交流整定，2按直流整定
 */
SYS_API bool_t SYS_adjustAIFactor(uint32_t tml, float val, uint32_t mode);
/**
 * 设置模拟通道的零漂校正
 * tml：AI物理端子号，从0开始编号
 * offset：零漂校正数值
 */
SYS_API bool_t SYS_setAIAdjustOffset(uint32_t tml, int32_t offset);
/**
 * 设置模拟通道的校正系数
 * tml：AI物理端子号，从0开始编号
 * factor：校正系数
 */
SYS_API bool_t SYS_setAIAdjustFactor(uint32_t tml, float factor);
/**
 * 设置模拟通道相位补偿时间（仅在部分支持插值再采样的装置上有效）
 * tml：AI物理端子号，从0开始编号
 * ns：补偿时间，单位纳秒
 */
SYS_API bool_t SYS_setAIAdjustPhase(uint32_t tml, int32_t ns);
/**
 * 提交通道零漂与系数校正结果，提交后零漂与系数校正将立刻固化
 */
SYS_API void SYS_commitAIAdjust(void);
/**
* 获取模拟通道校正零漂，按物理端子访问
*/
SYS_API int32_t SYS_getAIAdjustOffset(uint32_t tml);
/**
* 获取模拟通道校正系数，按物理端子访问
*/
SYS_API float SYS_getAIAdjustFactor(uint32_t tml);
/**
* 获取模拟通道校正相位，按物理端子访问，返回补偿时间，单位纳秒
*/
SYS_API int32_t SYS_getAIAdjustPhase(uint32_t tml);

/**
 * 时间校正，默认为0，仅用于一些特定场合校正时使用，校正后数值将固化在装置内
 * secs：要校正的秒数，可正可负
 */
SYS_API bool_t SYS_setTimeAdjust(int32_t secs);

/* 调试选项：启用Telnet（Shell） */
enum EDebugOpts { DEBUG_OPT_TELNET = 1 };
/**
 * 设置调试维护功能选项，将根据选项打开或关闭（关闭）特殊的调试功能，返回操作成功的选项
 * opts：要启用或关闭的选项，EDebugOpts，可用“与”同时操作多项
 * vals：实际开启或关闭的选项值，如果关闭，对应EDebugOpts位填0即可
 * fixes：是否固化选项配置，否则仅仅是临时开启（除非特殊需要，处于安全考虑建议不要固化）
 */
SYS_API uint32_t SYS_setDebugOptions(uint32_t opts, uint32_t vals, bool_t fixed);
/**
 * 获取当前的维护选项
 */
SYS_API uint32_t SYS_getDebugOptions(void);
/**
 * 运行一个简单的BOOT调试服务，将阻塞直到运行完成，完成返回0，失败返回小于0
 * waitSec：等待Boot工具连接时间
 * idleSec：Boot无命令空闲超时时间
 * hostIps：指定主机地址，可为空（默认172.16.5.20）
 * version：传递应用版本号
 */
SYS_API int32_t SYS_runBootShell(uint32_t waitSec, uint32_t idleSec, uint8_t* hostIps, uint32_t version);

/*********************************时间日期************************************/
/* 此组接口提供时间的查询、设置与转换等操作 */

/* 日期 */
typedef struct sys_date {
	uint16_t year;
	uint16_t month;
	uint16_t mday;
	uint16_t hour;
	uint16_t minute;
	uint16_t second;
} SYS_DATE;
/* 闰秒状态：无闰秒，正闰秒，负闰秒（注，正负闰秒可能会提前预警，大部分提前1秒，但闰秒一定发生在12月31日或6月30日的23:59:59后） */
enum ELeapSecond { LEAP_SEC_NONE = 0, LEAP_SEC_ADD1, LEAP_SEC_SUB1 };

/**
* 时区设置，设置后时区将固化在装置参数区
* zone：时区-12~12
*/
SYS_API bool_t SYS_setTimeZone(int32_t zone);

/* 获取当前时区 */
SYS_API int32_t SYS_getTimeZone(void);

/**
* 时间设置
* sec：1970年1月1日零点到现在的秒，装置的本地时间
*/
SYS_API bool_t SYS_setTime(uint32_t sec);

/**
 * 获取完整的当前时刻数据
 * sec：1970年到现在的秒，纳秒部分，闰秒信息 */
SYS_API void SYS_getTime(uint32_t* sec, uint32_t* nsec, uint32_t* leap);

/* 获取当前时刻秒部分数据，返回1970年到现在的秒，本地时钟 */
SYS_API uint32_t SYS_getSeconds(void);

/* 日期转换为时间，不处理闰秒 */
SYS_API bool_t SYS_date2Time(const SYS_DATE* date, uint32_t* time);
/* 时间（1970年到现在的秒）转换为日期 */
SYS_API bool_t SYS_time2Date(uint32_t time, SYS_DATE* date);

/* 获取32位的内部TICK计数，可用于非高精度的时间计数 */
SYS_API uint32_t SYS_getTicks(void);
/* 获取内部Tick计数的频率 */
SYS_API uint32_t SYS_getTickFreq(void);
/* 获取32位的内部高精度TICK计数，高精度tick间隔一般至少低于1us */
SYS_API uint32_t SYS_getHighTicks(void);
/* 获取内部高精度Tick计数的频率 */
SYS_API uint32_t SYS_getHighTickFreq(void);

/*********************************数据获取************************************/
/* 平台复合数据类型 */
enum ESysDataType { SYS_DATATYPE_BOOL = 1, SYS_DATATYPE_INT, SYS_DATATYPE_UINT, SYS_DATATYPE_FLOAT };
/* 平台复合数据结构 */
typedef union sys_data_Value {
	bool_t bval;
	int32_t ival;
	uint32_t uval;
	float fval;
	uint32_t all;
} SYS_DATA_VALUE;
/* 平台数据品质，注意与61850中部分不太一致 */
enum ESysDataQuality {
	SYS_DATAQ_INVALD		= 1,	/* 当前数据无效 */
	SYS_DATAQ_SUSPECT		= 2,	/* 当前数据可疑 */
	SYS_DATAQ_SUBSTITUTED	= 4,	/* 当前是替代数据 */
	SYS_DATAQ_TEST			= 8		/* 检修状态 */
};

/* 获取系统采样率 */
SYS_API uint32_t SYS_getSampleRate(void);
/* 获取电流电压基础工频，一般为50Hz */
SYS_API uint32_t SYS_getPowerFreq(void);
/* 获取系统实时计算周期，返回采样点数 */
SYS_API uint32_t SYS_getRtdbPeriod(void);
/* 检查是否从模式 */
SYS_API bool_t SYS_isFollowMode(void);
/* 获取时钟源 */
SYS_API uint32_t SYS_getClockSource(void);
/* 获取AI通道数目 */
SYS_API uint32_t SYS_getAIChannelCount(void);
/* 获取BI通道数目 */
SYS_API uint32_t SYS_getBIChannelCount(void);
/* 获取BO通道数目 */
SYS_API uint32_t SYS_getBOChannelCount(void);
/* 获取MI通道数目 */
SYS_API uint32_t SYS_getMIChannelCount(void);
/* 获取MO通道数目 */
SYS_API uint32_t SYS_getMOChannelCount(void);
/* 获取订阅GOOSE的数目 */
SYS_API uint32_t SYS_getRxGooseCount(void);
/* 获取发布GOOSE的数目 */
SYS_API uint32_t SYS_getTxGooseCount(void);
/* 获取通道变比系数，采样值到当前计算计算值（标幺值）的转换系数 */
SYS_API float SYS_getAIFactor(uint32_t chn);
/* 获取二次变比系数，注意这里返回的是标幺值到二次值的比例系数，如果未配置默认为1 */
SYS_API float SYS_getAISecondaryRate(uint32_t chn);
/* 获取一次变比系数，注意这里返回的是标幺值到二次值的比例系数，如果未配置默认为1 */
SYS_API float SYS_getAIPrimaryRate(uint32_t chn);
/* 获取AI通道名称，一定不会返回空指针 */
SYS_API const char* SYS_getAIChannelName(uint32_t chn);
/* 获取BI通道名称，一定不会返回空指针 */
SYS_API const char* SYS_getBIChannelName(uint32_t chn);
/* 获取BO通道名称，一定不会返回空指针 */
SYS_API const char* SYS_getBOChannelName(uint32_t chn);

/* 计算掩码 */
enum ECalcType {
	CALC_AI_TRMS	= 0x0001,	//全波真有效值
	CALC_AI_HTRMS	= 0x0002,	//半波真有效值
	CALC_AI_FREQ	= 0x0004,	//频率
	CALC_AI_FUND	= 0x0100,	//基波向量
	CALC_AI_HAR2	= 0x0200,	//2次谐波
	CALC_AI_HAR3	= 0x0400,	//3次谐波
	CALC_AI_HAR5	= 0x0800,	//5次谐波
	CALC_AI_HAR7	= 0x1000	//7次谐波
};
/* 字典表索引，其中基波保证为当前采样点时刻实时值，其它量则可能是固定数据窗的计算值（具体取决于硬件平台） */
enum EDictType {
	/* 真有效值（全波），真有效值（半波） */
	DICT_TRMS = 0, DICT_HALF_TRMS, DICT_FREQ,
	/* 基波向量（全波实时），2、3次谐波向量（全波） */
	DICT_FUND_REAL, DICT_FUND_IMAG, DICT_HAR2_REAL, DICT_HAR2_IMAG, DICT_HAR3_REAL, DICT_HAR3_IMAG,
	/* 5、7次谐波向量（全波） */
	DICT_HAR5_REAL, DICT_HAR5_IMAG, DICT_HAR7_REAL, DICT_HAR7_IMAG
};
/**
 * [B类函数]注册全局公共运算
 * chn：AI逻辑通道号，从0开始编号
 * calc：计算类型，见ECalcType
 */
SYS_API bool_t SYS_regAICalc(uint32_t chn, uint32_t calc);
/**
 * 读取当前时刻指定通道字典表值
 * chn：AI逻辑通道号，从0开始编号
 * dict：字典表索引，见EDictType
 */
SYS_API float SYS_getAIDict(uint32_t chn, uint32_t dict);

/* 获取当前采样计数，返回程序内部维持的一个32位采样计数 */
SYS_API uint32_t SYS_getSampleCnt(void);

/* 获取AI采样总品质：0表示正常，非0表示异常，任意AI品质异常均会触发异常 */
SYS_API uint32_t SYS_getAIsQuality(void);

/* 获取通道品质：0表示正常，非0表示异常（参加ESysDataQuality），如果AI信道异常，此品质可用于闭锁 */
SYS_API uint32_t SYS_getAIQuality(uint32_t chn);
/* 获取BI通道品质：0表示正常，其它参见ESysDataQuality */
SYS_API uint32_t SYS_getBIQuality(uint32_t chn);
/* 获取MI通道品质：0表示正常，其它参见ESysDataQuality */
SYS_API uint32_t SYS_getMIQuality(uint32_t chn);

/**
 * 获取指定采样计数时刻模拟通道原始值，返回的将是原始AD采样值
 * chn：AI逻辑通道号，从0开始编号
 * cht：采样计数，可通过SYS_getSampleCnt等接口获取
 * pts：获取数据采样点数目，例如32，返回的数据将是最近的32点采样值
 */
SYS_API const AI_VALUE* SYS_getAIData(uint32_t chn, uint32_t cnt, uint32_t pts);
/**
 * 获取指定采样计数时刻开入通道值
 * chn：BI逻辑通道号，从0开始编号
 * cht：采样计数，可通过SYS_getSampleCnt等接口获取
 * pts：获取数据采样点数目，例如32，返回的数据将是最近的32点开入数值
 */
SYS_API const BI_VALUE* SYS_getBIData(uint32_t chn, uint32_t cnt, uint32_t pts);
/**
 * 获取最新的采样通道值
 * chn：AI逻辑通道号，从0开始编号
 * pts：获取数据采样点数目，例如32，返回的数据将是最近的32点采样值
 */
SYS_API const AI_VALUE* SYS_getLatestAIData(uint32_t chn, uint32_t pts);
/**
 * 获取最新的开入通道序列值
 * chn：BI逻辑通道号，从0开始编号
 * pts：获取数据采样点数目，例如32，返回的数据将是最近的32点开入数值
 */
SYS_API const BI_VALUE* SYS_getLatestBIData(uint32_t chn, uint32_t pts);
/**
 * 获取最新的开入值
 * chn：BI逻辑通道号，从0开始编号
 */
SYS_API BI_VALUE SYS_getLatestBIValue(uint32_t chn);
/**
 * 输出开出值
 * chn：开出逻辑通道值
 * val：开出值，0或者1
 */
SYS_API bool_t SYS_setBOValue(uint32_t chn, BO_VALUE val);
/**
 * 获取最新的开出值
 * chn：BO逻辑通道号，从0开始编号
 */
SYS_API BO_VALUE SYS_getLatestBOValue(uint32_t chn);
/*
 * 获取最新的MI数值
 */
SYS_API float SYS_getLatestMIValue(uint32_t chn);
SYS_API int32_t SYS_getLatestMIIntValue(uint32_t chn);
SYS_API uint32_t SYS_getLatestMIUintValue(uint32_t chn);
SYS_API uint32_t SYS_getLatestMIRawValue(uint32_t chn, SYS_DATA_VALUE* val);
/*
* 获取最新的MO数值
*/
SYS_API float SYS_getLatestMOValue(uint32_t chn);
/**
* 更新测量量输出通道MO的值
*/
SYS_API bool_t SYS_setMOValue(uint32_t chn, float value);
SYS_API bool_t SYS_setMOIntValue(uint32_t chn, int32_t value);
SYS_API bool_t SYS_setMOUintValue(uint32_t chn, uint32_t value);

/**
 * 设置虚拟模拟通道数值
 */
SYS_API bool_t SYS_setVAValue(uint32_t chn, float value);
/**
* 设置虚拟开关通道数值
*/
SYS_API bool_t SYS_setVBValue(uint32_t chn, uint8_t value);

/* CPU板载LED预置用途 */
enum ELedUsage {
	LED_USAGE_NONE = 0,	/* 无，灯由应用层接管 */
	LED_USAGE_RUN ,  	/* 运行灯，运行时秒闪 */
	LED_USAGE_POWER,  	/* 电源灯，运行时常亮 */
	LED_USAGE_NORMAL,	/* 工作灯，正常时亮，系统告警时灭 */
	LED_USAGE_ALARM,	/* 告警灯，正常时灭，系统告警时亮（不包括失步） */
	LED_USAGE_SYNC,		/* 同步灯，同步时亮，失步时灭 */
	LED_USAGE_UNSYNC,	/* 失步灯，同步时灭，失步时亮 */
	LED_USAGE_RECORD	/* 录波灯，录波时亮，录波结束后灭 */
};
/**
 * 设置LED灯预定义用途，默认仅LED[0]用于运行闪烁
 * index：板载LED索引
 * usage：预置LED用途，参考ELedUsage
 */
SYS_API bool_t SYS_setLEDUsage(uint32_t index, int32_t usage);
/**
 * 控制LED灯
 * index：板载LED索引
 * value：LED数值，对于单色灯，0表示关闭，1表示点亮
 */
SYS_API bool_t SYS_setLEDValue(uint32_t index, int32_t value);

/* 查询装置是否对时同步 */
SYS_API bool_t SYS_isTimeSynced(void);
/* 查询装置是否正在录波 */
SYS_API bool_t SYS_isRecording(void);
/* 自检标志 */
enum ECheckWarn {
	CHECK_WARN_MCU		= 0x0001,	/* 主CPU功能异常 */
	CHECK_WARN_PHY		= 0x0002,	/* 物理层硬件异常 */
	CHECK_WARN_RAM		= 0x0004,	/* 内存自检异常 */
	CHECK_WARN_ROM		= 0x0008,	/* 存储区自检异常 */
	CHECK_WARN_INIT		= 0x0010,	/* 初始化异常 */
	CHECK_WARN_CONFIG	= 0x0020,	/* 配置异常 */
	CHECK_WARN_FPGA		= 0x0040,	/* FPGA故障 */
	CHECK_WARN_RTDB		= 0x0080,	/* 实时任务异常 */
	CHECK_WARN_AD		= 0x0100,	/* AD插件总异常 */
	CHECK_WARN_IO		= 0x0200,	/* IO插件总异常 */
	CHECK_WARN_FUART	= 0x0400,	/* 光串口总异常 */
	CHECK_WARN_UNSYNC	= 0x0800,	/* 对时失步 */
	CHECK_WARN_HMI		= 0x1000,	/* HMI异常 */
	CHECK_WARN_DEBUG	= 0x2000,	/* 工作在调试模式 */
	CHECK_WARN_TEST		= 0x4000,	/* 工作在检修模式 */
	CHECK_WARN_GOOSE	= 0x8000	/* GOOSE总异常 */
};
/* 以下重定义用于老版本兼容，新工程建议不要使用 */
#define CHECK_WARN_AI CHECK_WARN_AD		/* AI插件总异常（等同CHECK_WARN_AD） */

/* 获取当前自检告警信息，返回ECheckWarn的掩码 */
SYS_API uint32_t SYS_getCheckWarned(void);
/* 获取AD板卡自检异常告警信息，返回位掩码，标识地址0~31板卡是否异常 */
SYS_API uint32_t SYS_getCheckADWarned(void);
/* 获取IO板卡自检异常告警信息，返回位掩码，标识地址0~31板卡是否异常 */
SYS_API uint32_t SYS_getCheckIOWarned(void);
/* 获取光串口自检异常告警信息，返回位掩码，标识对应光口是否异常 */
SYS_API uint32_t SYS_getCheckFuartWarned(void);

/* GOOSE检查告警：链路中断、数据异常 */
enum ECheckGoose { CHECK_GOOSE_LINKLOST = 1, CHECK_GOOSE_BADDATA };
/* 检查具体GOOSE报文告警信息，低16位A网，高16位B网 */
SYS_API uint32_t SYS_checkRxGooseByIndex(uint32_t index);
SYS_API uint32_t SYS_checkRxGooseByAddress(uint32_t addr);

/* 查询装置是否正在检修状态 */
SYS_API bool_t SYS_isTesting(void);
/* 设置检修状态，检修下部分数字报文会输出检修标志 */
SYS_API bool_t SYS_setTest(bool_t enable);


/*********************************实时运算元件************************************/
/* RTCC说明，RTCC被设计为保护逻辑的主要执行机制，全称是实时运算元件：
 * 1）RTCC函数具有高优先级，在注册的每个采样间隔周期内被调用。
 * 2）注册的RTCC函数，其逻辑执行时间不能大于注册的采样间隔，否则会导致系统实时性受到影响
 * 3）RTCC提供快照机制，保证在其执行周期内，数据维持在其触发时的那个采样时刻，用于保障RTCC内逻辑的稳定。
 * 4）名称中带RTCC字段的函数用于获取上述快照数据，这些函数可且仅可在RTCC函数被调用，其RTCC_HANDLE参数用于传递RTCC上下文，一定不能为空
 * 5）对于原始采样数据，如果RTCC的执行间隔大于系统采样数据缓存长度，将无法保证数据的可靠性
 * 6）rts=1的RTCC优先级最高，rts越大计算间隔越大，优先级也就越低
 * 7）由于RTCC耗费大量资源，请不要新建过多的RTCC，目前允许新建2个rts大于1的RTCC
 */

/* 逻辑计算元件句柄 */
typedef void* RTCC_HANDLE;
/* 逻辑计算元件回调函数 */
typedef void(*RTCC_FUNCTION)(RTCC_HANDLE rtcc);

/**
 * [B类函数]新建实时运算元件RTCC，RTCC是保护主要逻辑执行的场所，具有高实时性
 * rts：RTCC执行间隔，以实时计算间隔为最小单位（见SYS_setRtdbPeriod函数），1~N
 * func：实时运算逻辑回调函数
 */
SYS_API RTCC_HANDLE SYS_newRtcc(uint32_t rts, RTCC_FUNCTION func);

/* [B类函数]注册RTCC关联的字典表运行，参考SYS_regAICalc */
SYS_API bool_t SYS_regRtccAICalc(RTCC_HANDLE rtcc, uint32_t chn, uint32_t calc);
/* 读取当前RTCC字典表值，参考SYS_getAIDict */
SYS_API float SYS_getRtccAIDict(RTCC_HANDLE rtcc, uint32_t chn, uint32_t dict);
/* 获取当前RTCC对应的采样计数，参考SYS_getSampleCnt */
SYS_API uint32_t SYS_getRtccSampleCnt(RTCC_HANDLE rtcc);
/* 获取AI总品质：0表示正常，非0表示异常；任意AI通道异常，此值均会返回异常 */
SYS_API uint32_t SYS_getRtccAIsQuality(RTCC_HANDLE rtcc);
/* 获取通道品质：0表示正常，非0表示异常；如果AI信道异常，此品质可用于闭锁 */
SYS_API uint32_t SYS_getRtccAIQuality(RTCC_HANDLE rtcc, uint32_t chn);
/* 获取当前RTCC所在断面的AI采样通道值，参考SYS_getAIData */
SYS_API const AI_VALUE* SYS_getRtccAIData(RTCC_HANDLE rtcc, uint32_t chn, uint32_t pts);
/* 快速获取通道变比系数，采样值到当前计算计算值（标幺值）的转换系数，参考SYS_getAIFactor */
SYS_API float SYS_getRtccAIFactor(RTCC_HANDLE rtcc, uint32_t chn);
/* 获取当前RTCC所在断面的BI采样序列值，参考SYS_getBIData */
SYS_API const BI_VALUE* SYS_getRtccBIData(RTCC_HANDLE rtcc, uint32_t chn, uint32_t pts);
/* 获取当前RTCC所在时刻最新的BI通道值，参考SYS_getLatestBIValue */
SYS_API BI_VALUE SYS_getRtccBIValue(RTCC_HANDLE rtcc, uint32_t chn);
/* 在当前RTCC断面中开出，参考SYS_setBOValue */
SYS_API void SYS_setRtccBOValue(RTCC_HANDLE rtcc, uint32_t chn, uint8_t val);
/* 获取当前RTCC所在时刻最新的MI通道值，参考SYS_getLatestMIValue */
SYS_API float SYS_getRtccMIValue(RTCC_HANDLE rtcc, uint32_t chn);
/* 在当前RTCC断面中开出，参考SYS_setMOValue */
SYS_API void SYS_setRtccMOValue(RTCC_HANDLE rtcc, uint32_t chn, float val);
/* 获取当前RTCC断面的时刻时间戳，参考SYS_getSeconds */
SYS_API uint32_t SYS_getRtccSeconds(RTCC_HANDLE rtcc);
/* 获取当前RTCC断面的时刻，当前秒以内的采样点计数，可用于精确计时，值总是小于采样率 */
SYS_API uint32_t SYS_getRtccSecondPts(RTCC_HANDLE rtcc);
/* 获取当前RTCC断面的时刻时间戳秒以内的纳秒值，由于底层使用采样计时，建议使用SYS_getRtccSecondPts更为准确，参考SYS_getTime */
SYS_API uint32_t SYS_getRtccNanoSeconds(RTCC_HANDLE rtcc);
/* 获取当前RTCC断面的时刻闰秒信息，参考SYS_getTime */
SYS_API uint32_t SYS_getRtccLeapSecond(RTCC_HANDLE rtcc);

typedef struct Complex
{
	float real;
	float imag;
} COMPLEX;
/* 三相对称法计算正序分量 */
SYS_API float SYS_calcComplexSeq1(const COMPLEX* chnA, const COMPLEX* chnB, const COMPLEX* chnC);
/* 三相对称法计算负序分量 */
SYS_API float SYS_calcComplexSeq2(const COMPLEX* chnA, const COMPLEX* chnB, const COMPLEX* chnC);
/* 三相对称法计算零序分量 */
SYS_API float SYS_calcComplexSeq0(const COMPLEX* chnA, const COMPLEX* chnB, const COMPLEX* chnC);
/* 计算通道差值（可用于线电压或差流计算） */
SYS_API void SYS_calcComplexDif(const COMPLEX* chn1, const COMPLEX* chn2, COMPLEX* result);
/* 计算视在功率 */
SYS_API float SYS_calcComplexS(const COMPLEX* chnU, const COMPLEX* chnI);
/* 计算有功功率 */
SYS_API float SYS_calcComplexP(const COMPLEX* chnU, const COMPLEX* chnI);
/* 计算无功功率 */
SYS_API float SYS_calcComplexQ(const COMPLEX* chnU, const COMPLEX* chnI);
/*
 * 计算指定谐波的全周DFT，结果存储在result中
 * data：数据指针，全周DFT计算，需要一周波的数据窗，由wave指定
 * wave：一周波的点数，一般取值32或64点
 * har：要计算的谐波次数，0表示直流，1表示基波，2表示二次谐波，依次类推
 */
SYS_API void SYS_calcDFT(const float* data, uint32_t wave, uint32_t har, COMPLEX* result);
SYS_API void SYS_calcAIsDFT(const AI_VALUE* data, uint32_t wave, uint32_t har, COMPLEX* result);
/*
 * 计算指定谐波的半周DFT，结果存储在result中，半周算法精度较差，无法滤除直流与偶次谐波
 * data：数据指针，半周DFT计算，需要半个周波的数据窗，由wave指定
 * wave：一周波的点数，一般取值32或64点
 * har：要计算的谐波次数，0表示直流，1表示基波，2表示二次谐波，依次类推
 */
SYS_API void SYS_calcHDFT(const float* data, uint32_t wave, uint32_t har, COMPLEX* result);
SYS_API void SYS_calcAIsHDFT(const AI_VALUE* data, uint32_t wave, uint32_t har, COMPLEX* result);
/* 计算真有效值(均方根) */
SYS_API float SYS_calcRMS(const float* data, uint32_t pts);
SYS_API float SYS_calcAIsRMS(const AI_VALUE* data, uint32_t pts);
/*
 * 快速频率计算，需要至少两周波数据，速度很快，精度略差，可在当前采样点附近前后多点计算平均，以提高精度
 * data：数据指针，至少需要两周波数据
 * pts：数据点数
 * wave：一周波的点数
 * rated：额定值，不需要特别精确，算法内部需要根据额定值评估计算质量
 */
SYS_API float SYS_calcFreq(const float* data, uint32_t pts, uint32_t wave, float rated);
SYS_API float SYS_calcAIsFreq(const AI_VALUE* data, uint32_t pts, uint32_t wave, AI_VALUE rated);


/*********************************任务机制************************************/
/* 提供任务与定时器等机制：
 * 1）任务具有独立的生存周期，优先级较低，多用于通讯、HMI等独立的非实时功能
 * 2）定时器周期性调用，优先级比RTCC低，比Task高，由于所有定时器共用同一队列，多用于执行一些不耗时的操作
 * 3）资源锁，用于资源临界保护，在某任务内获得锁后，必须在该任务内解锁，不允许跨任务解锁
 * 4）信号量，用于任务间通讯
 * 5）看门狗，用于应用成代码执行监视，可根据需要选用
 */

/* 任务句柄 */
typedef void* TASK_HANDLE;
/* 定时器回调函数 */
typedef void(*TIMER_FUNCTION)(void);
/* 任务入口执行函数 */
typedef void(*TASK_FUNCTION)(void* arg);

/**
 * [B类函数]新建定时器
 * ms：定时器执行时间间隔，单位毫秒
 * func：定时器回调函数
 */
SYS_API bool_t SYS_newTimer(uint32_t ms, TIMER_FUNCTION func);
/**
 * 新建任务，任务数目不要过多（不超过15个为宜），虽然不限制任务创建时机，但建议在初始化阶段就分配好
 * level：期望优先级，0~14，值越小优先级越高
 * func：任务入口函数
 * arg：额外传入任务入口的自定义数据
 * 如果想要严格保证各任务的优先顺序，请保证优先级不要重复，否则平台会自动处理优先级（不再严格保证优先顺序）
 */
SYS_API TASK_HANDLE SYS_newTask(const char* name, uint32_t level, TASK_FUNCTION func, void* arg);

/* 当前任务休眠 */
SYS_API void SYS_sleep(uint32_t ms);

/* 资源锁句柄 */
typedef void* LOCK_HANDLE;
/* 新建资源锁，由于资源锁是有限资源，最好在初始化时刻就分配好 */
SYS_API LOCK_HANDLE SYS_newLock(void);
/* 获取指定资源锁，如果锁被其它任务占用，将阻塞等待直到锁被释放 */
SYS_API bool_t SYS_lock(LOCK_HANDLE handle);
/* 释放资源锁，必须与SYS_lock配对使用 */
SYS_API bool_t SYS_unlock(LOCK_HANDLE handle);

/* 信号量句柄 */
typedef void* SEM_HANDLE;
/* 信号量操作，由于信号量是有限资源，最好在初始化时刻就分配好 */
SYS_API SEM_HANDLE SYS_newSem(void);
/* 发送信号量 */
SYS_API bool_t SYS_giveSem(SEM_HANDLE handle);
/**
 * 等待信号量
 * handle：信号量句柄
 * ms：等待时间，单位毫秒，传入-1表示一直等待
 */
SYS_API bool_t SYS_takeSem(SEM_HANDLE handle, int32_t ms);

/* 看门狗 */
typedef void* WATCHDOG_HANDLE;
/* 
 * [B类函数]新建看门狗，新建的看门狗处于禁用状态，请在需要时使能
 * name：名称，可指定一个名称，增加可读性
 * ms：指定看门狗超时时间，单位毫秒
 */
SYS_API WATCHDOG_HANDLE SYS_newWatchDog(const char* name, uint32_t ms);
/* 使能看门狗 */
SYS_API bool_t SYS_enableWatchDog(WATCHDOG_HANDLE handle);
/* 禁用看门狗 */
SYS_API bool_t SYS_disableWatchDog(WATCHDOG_HANDLE handle);
/* 喂狗 */
SYS_API bool_t SYS_feedWatchDog(WATCHDOG_HANDLE handle);


/*********************************存储接口************************************/
/* 在内存方面，尺寸较小或需要快速访问的内存可以直接使用全局变量实现，较大数据建议使用内存分配接口分配
 * 在文件方面，考虑不同硬件差异，仅支持文件的随机读取，写操作只支持覆盖写和追加写
 * 在文件组织方面，系统提供如下三个虚拟设备（注意大小写敏感）用于重定向文件存储，可以使用类似@cfg/a.cfg的路径进行访问
 * 由于是虚拟设备，请保证实际的文件路径不要重复，例如在有些平台上@bin/a.cfg可能与@cfg/a.cfg是同一个文件
 *  @bin/：此虚拟目录可能映射到专门的存储器件上，用于存储运行固件（特别是FPGA等在线加载的固件）
 *  @cfg/：此虚拟目录可能映射到高可靠性器件或使用更加可靠的存储技术，用于存储配置信息，适用于较小尺寸高可靠性的文件存储需求
 *  @dat/：此虚拟目录可能映射到大容量快速存储器件，用于存储数据信息，适用于较大尺寸较快速度访问的文件存储需求
 */

/* 内存分配 */
SYS_API void* SYS_allocMem(uint32_t size);

/* 文件句柄 */
typedef void* FILE_HANDLE;
/* 文件读写模式 */
enum EFileMode {
	/* 只读模式，只写模式（内容将全部被覆写），追加写模式 */
	FILE_MODE_READ = 1, FILE_MODE_WRITE = 2, FILE_MODE_APPEND = 3
};
/**
* 打开文件，打开成功后读写指针指向位置0，返回文件句柄；打开失败返回NULL
* szFile：文件名或路径（在跨平台环境中，直接使用文件名或虚拟目录即可，如setting.cfg）
* allocSize：指明文件的最大尺寸，用于底层分配Flash空间，可填0
* mode：指明文件读写模式，EFileMode，目前只支持简单三种
*/
SYS_API FILE_HANDLE SYS_openFile(const char* szFile, uint32_t allocSize, uint32_t mode);
/**
* 移动读写指针，(嵌入式环境，仅支持在只读模式下移动，暂不支持随机写)
* file：文件句柄
* pos：相对开头移动的字节数目
*/
SYS_API bool_t SYS_seekFile(FILE_HANDLE file, uint32_t pos);
/**
* 获取文件读写指针位置
* file：文件句柄
*/
SYS_API int32_t SYS_getFilePosition(FILE_HANDLE file);
/**
* 获取文件大小
* file：文件句柄
*/
SYS_API int32_t SYS_getFileSize(FILE_HANDLE file);
/**
* 从当前指针位置开始读取数据，返回读到的数据尺寸，如果失败返回-1
* file：文件句柄
* buff：调用者准备的数据缓存，用于存放读取的数据
* size：数据缓存最大尺寸
*/
SYS_API int32_t SYS_readFile(FILE_HANDLE file, void* buff, uint32_t size);
/**
* 从当前指针位置开始读取数据，返回写入的数据尺寸，如果失败返回-1
* file：文件句柄
* data：准备写入的数据首地址
* size：准备写入的数据尺寸
*/
SYS_API int32_t SYS_writeFile(FILE_HANDLE file, const void* data, uint32_t size);
/**
* 将缓存的数据立刻写入Flash或硬盘，除非特殊需要，不建议频繁调用此接口
* file：文件句柄
*/
SYS_API void SYS_flushFile(FILE_HANDLE file);
/**
* 关闭文件句柄，关闭时如果还有缓存的数据，将写入Flash或硬盘后再关闭
* file：文件句柄
*/
SYS_API void SYS_closeFile(FILE_HANDLE file);
/**
 * 查询指定名称文件是否存在
* szFile：文件名或路径（在跨平台环境中，直接使用文件名即可，如setting.cfg）
 */
SYS_API bool_t SYS_checkFileExsited(const char* szFile);
/**
 * 删除指定名称的文件
* szFile：文件名或路径（在跨平台环境中，直接使用文件名即可，如setting.cfg）
 */
SYS_API bool_t SYS_removeFile(const char* szFile);
/**
 * 拼接文件路径，成功返回新路径长度，失败返回-1
 * buf：新路径存放缓存
 * buflen：新路径存放缓存长度
 * dir：文件目录路径
 * name：文件或文件夹名称
 */
SYS_API int32_t SYS_buildPath(char* buf, uint32_t buflen, const char* dir, const char* name);
/**
 * 构建目录（注意目录结构仅部分平台支持）
 * path：要构建的目录路径
 */
SYS_API bool_t SYS_makeDirectory(const char* path);
/**
 * 获取默认配置路径（如果要使用默认配置路径，可使用此接口获取路径）
 * index：路径索引，0标准路径，1备用路径
 */
SYS_API const char* SYS_getDefaultConfigPath(uint32_t index);

/*********************************通讯接口************************************/
/* 此处提供串口、CAN、网口等基本通讯接口：
 * 1）串口目前平台只有一个，故提供了简单的读写操作
 * 2）CAN数目较多，且部分逻辑相似，为了减少任务开销，除了提供基本的读写操作外，针对多个CAN还提供批量访问接口
 * 3）网络接口基于简单的Socket开发，目前提供阻塞模式与异步模式
 */

/* 串口句柄 */
typedef void* COM_HANDLE;
/* 特殊串口标识 */
enum EComPort { COM_PORT_NORMAL = 0, COM_PORT_FUART = 100 };
/* 串口校验位 */
enum EComParity { COM_PARITY_NONE = 0, COM_PARITY_ODD, COM_PARITY_EVEN };
/* 串口配置 */
typedef struct com_config {
	uint8_t dataBit;	/* 数据位 */
	uint8_t stopBit;	/* 停止位 */
	uint8_t parityBit;	/* 校验位 */
	uint8_t flags;		/* 特殊配置项 */
	uint32_t baudRate;	/* 波特率 */
} COM_CONFIG;

/**
 * 打开串口，打开成功返回句柄，打开失败返回NULL
 * port：串口号，物理串口从0开始编号，特殊串口请参考EComPort
 * cfg：串口配置，不能为空
 * opts：串口额外配置选项，默认请填0
 */
SYS_API COM_HANDLE SYS_openCom(uint32_t port, const COM_CONFIG* cfg, uint32_t opts);

/**
 * 写串口，出错返回-1，返回实际写成功数据数目
 * uart：串口句柄
 * data：要写入或发送的数据首地址
 * size：数据长度
 */
SYS_API int32_t SYS_writeCom(COM_HANDLE com, const void* data, uint32_t size);
/**
 * 读取串口，出错返回-1，无数据返回0，有数据返回实际读取数据数目，注意本接口不会阻塞
 * uart：串口句柄
 * buff：接收数据的缓冲区
 * size：数据缓冲区尺寸
 */
SYS_API int32_t SYS_readCom(COM_HANDLE com, void* buff, uint32_t size);
/* 关闭串口 */
SYS_API void SYS_closeCom(COM_HANDLE com);

/* CAN句柄 */
typedef void* CAN_HANDLE;
/* CAN列表句柄 */
typedef void* CANLIST_HANDLE;
/* CAN_ID选项 */
#define CAN_IDBIT_EFF 0x80000000U	/* 使用扩展帧，否则使用普通帧 */
#define CAN_IDBIT_RMT 0x40000000U	/* 发送远程帧，否则发送数据帧 */
/* CAN配置 */
typedef struct can_config {
	uint32_t rate;		/* CAN速率 */
	uint32_t mask;		/* CAN ID过滤掩码 */
	uint32_t filter;	/* CAN ID过滤位 */
} CAN_CONFIG;
/* CAN数据帧 */
typedef struct can_frame {
	uint32_t id;	/* CAN报文ID */
	uint32_t size;	/* CAN数据长度 */
	uint8_t data[8];/* CAN数据 */
} CAN_FRAME;
/* CAN额外配置选项: 无，启用SELECT功能 */
enum CAN_OPTIONS { CAN_OPTS_NONE = 0, CAN_OPTS_SELECTREAD = 1 };
/**
* 打开CAN接口，成功返回句柄，失败返回NULL
* port：CAN端口号，从0开始编号
* cfg：CAN配置，不能为空
* opts：CAN额外配置选项，参考CAN_OPTIONS定义
*/
SYS_API CAN_HANDLE SYS_openCan(uint32_t port, const CAN_CONFIG* cfg, uint32_t opts);
/* 写CAN */
SYS_API bool_t SYS_writeCan(CAN_HANDLE can, const CAN_FRAME* data);
/* 读取CAN，非阻塞 */
SYS_API bool_t SYS_readCan(CAN_HANDLE can, CAN_FRAME* data);
/* 关闭CAN */
SYS_API void SYS_closeCan(CAN_HANDLE can);
/**
 * 检查指定CAN列表是否有数据到达，返回有数据的CAN掩码（每位bit对应CAN是否有数据，bit0对应列表中第一个CAN，依次类推）
 * list：句柄列表首地址
 * num：列表中句柄数目
 * ms：超时时间，单位毫秒
 * 要使用Select功能，必须使用打开CAN时启用CAN_OPTS_SELECTREAD选项
 */
SYS_API uint32_t SYS_selectCanReadable(CAN_HANDLE* list, uint32_t num, uint32_t ms);

/* 背板CAN总线设备句柄 */
typedef void* MBUSCAN_HANDLE;
/* 背板CAN总线设备监听函数 */
typedef void(*SYS_MBUSCAN_RECEIVER)(MBUSCAN_HANDLE dev, uint32_t cmd, uint32_t cid, const void* data, uint32_t size);
/**
 * [A类函数]注册背板CAN总线节点设备
 * bus：总线编号，默认为0
 * addr：设备所在的节点地址
 * func：数据监听函数接口
 */
SYS_API MBUSCAN_HANDLE SYS_installMBusCanDevice(uint32_t bus, uint32_t addr, SYS_MBUSCAN_RECEIVER func);
/**
 * 向背板CAN总线设备发送数据，返回发送长度，失败返回-1
 * dev：注册的设备句柄
 * cmd：命令码
 * cid：命令会话ID
 * data：数据首地址
 * size：数据长度（不能超过256字节）
 */
SYS_API int32_t SYS_sendMBusCanDevice(MBUSCAN_HANDLE dev, uint32_t cmd, uint32_t cid, const void* data, uint32_t size);

/* 网路套接字句柄 */
typedef void* SOCKET_HANDLE;
/* 网络地址配置 */
typedef struct socket_host {
	union
	{
		uint8_t ip[4];
		uint32_t uval;
	} addr;
	uint16_t port;
	uint16_t resv; /* 备用 */
} SOCKET_HOST;
/**
 * 创建TCP服务，监听指定端口；成功返回句柄，失败返回NULL
 * port：要监听的端口
 * async：是否启用异步模式，异步模式下对该网络的读写将立刻返回
 */
SYS_API SOCKET_HANDLE SYS_openTcpServer(uint16_t port, bool_t async);
/**
 * 接受连接到TCP服务端口的客户端连接，成功返回句柄，出错返回NULL
 * 如果sock是同步模式，此函数将会阻塞直到有客户端连接，
 * sockt：TCP服务句柄
 * clinet：返回客户端地址信息，可传入NULL，表示不关心
 * async：返回的句柄是否启用异步模式，异步模式下对该网络的读写将立刻返回
 */
SYS_API SOCKET_HANDLE SYS_acceptTcpClient(SOCKET_HANDLE sock, SOCKET_HOST* client, bool_t async);
/**
 * 创建TCP连接
 * 如果是同步模式，此函数将会阻塞直到连接成功或失败，成功返回句柄，出错返回NULL
 * 如果是异步模式，此函数将立刻返回，请使用SYS_checkTcpClient进行检查
 * host：要连接的目的地址，不能为空
 * async：是否启用异步模式，异步模式下对该网络的读写将立刻返回
 */
SYS_API SOCKET_HANDLE SYS_openTcpClient(const SOCKET_HOST* host, bool_t async);
/**
 * 检查TCP连接是否成功，仅用于异步模式的TCP客户端连接，已连接返回1，正在连接返回0，连接失败返回-1
 * sock：要检查的TCP异步模式连接
 */
SYS_API int32_t SYS_checkTcpClient(SOCKET_HANDLE sock);
/**
 * 设置TCP连接的NO_DELAY特性
 * sock：要设置的TCP连接
 * nodly：是否启用NO_DELAY特性
 */
SYS_API bool_t SYS_setTcpNoDelay(SOCKET_HANDLE sock, bool_t nodly);
/**
 * 监听指定接口并创建UDP通讯，成功返回句柄，出错返回NULL
 * localPort：要监听的本地端口
 * async：是否启用异步模式，异步模式下对该网络的读写将立刻返回
 */
SYS_API SOCKET_HANDLE SYS_openUdpSocket(uint16_t localPort, bool_t async);
/**
 * 发送TCP报文，返回发送的字节数，出错返回负数
 * 同步模式下，此函数将会阻塞直到发送完成；异步模式下将立刻返回
 * sock：TCP客户端句柄，参考SYS_acceptTcpClient或SYS_openTcpClient
 * data：要发送的数据首地址
 * size：要发送的数据长度
 */
SYS_API int32_t SYS_writeTcp(SOCKET_HANDLE sock, const void* data, uint32_t size);
/**
 * 接收TCP报文，返回接收的字节数，出错返回负数，连接中断返回0
 * 同步模式下，此函数将会阻塞直到有报文抵达；异步模式下将立刻返回缓存中的数据
 * sock：TCP客户端句柄，参考SYS_acceptTcpClient或SYS_openTcpClient
 * buff：要接收数据的缓冲区地址
 * size：缓冲区最大长度
 */
SYS_API int32_t SYS_readTcp(SOCKET_HANDLE sock, void* buff, uint32_t size);
/**
 * 超时接收TCP报文，返回接收的字节数，超时或出错返回负数，连接中断返回0
 * 仅同步模式下可用，此函数将会阻塞直到有报文抵达或者超时；异步模式下不可用
 * sock：TCP客户端句柄，参考SYS_acceptTcpClient或SYS_openTcpClient
 * buff：要接收数据的缓冲区地址
 * size：缓冲区最大长度
 * ms：超时毫秒数
 */
SYS_API int32_t SYS_readTcpTimeout(SOCKET_HANDLE sock, void* buff, uint32_t size, uint32_t ms);
/**
* 发送UDP报文，返回发送的字节数，出错返回负数
* 同步模式下，此函数将会阻塞直到发送完成；异步模式下将立刻返回
* sock：UDP客户端句柄，参考SYS_openUdpSocket
* data：要发送的数据首地址
* size：要发送的数据长度
* host：要发送的目的地址
*/
SYS_API int32_t SYS_writeUdp(SOCKET_HANDLE sock, const void* data, uint32_t size, const SOCKET_HOST* host);
/**
* 接收UDP报文，返回接收的字节数，出错返回负数
* 同步模式下，此函数将会阻塞直到有报文抵达；异步模式下将立刻返回缓存中的数据
* sock：UDP客户端句柄，参考SYS_openUdpSocket
* buff：要接收数据的缓冲区地址
* size：缓冲区最大长度
* host：返回接收到报文的源地址
*/
SYS_API int32_t SYS_readUdp(SOCKET_HANDLE sock, void* buff, uint32_t size, SOCKET_HOST* host);
/**
* 超时接收UDP报文，返回接收的字节数，超时或出错返回负数
* 仅同步模式下可用，此函数将会阻塞直到有报文抵达或超时；异步模式下不可用
* sock：UDP客户端句柄，参考SYS_openUdpSocket
* buff：要接收数据的缓冲区地址
* size：缓冲区最大长度
* host：返回接收到报文的源地址
* ms：超时时间毫秒
*/
SYS_API int32_t SYS_readUdpTimeout(SOCKET_HANDLE sock, void* buff, uint32_t size, SOCKET_HOST* host, uint32_t ms);
/* 关闭网络句柄 */
SYS_API void SYS_closeSocket(SOCKET_HANDLE sock);

/* 日志类型 */
enum ELogType {
	LOG_TYPE_SYSTEM	= 0,	/* 系统日志 */
	LOG_TYPE_RUN	= 1, 	/* 运行日志 */
	LOG_TYPE_USER	= 2, 	/* 用户日志 */
	LOG_TYPE_DEBUG	= 3		/* 调试日志 */
};
/* 日志数据 */
typedef struct log_data {
	uint16_t type;	/* 日志类型，见ELogType */
	uint16_t msecs;	/* 日志时间戳，毫秒 */
	uint32_t secs;	/* 日志时间戳，秒 */
	char text[40];	/* 日志内容文本 */
} LOG_DATA;
/**
 * 添加日志，应用层可以添加运行日志、用户日志与调试日志
 * type：日志类型
 * szLog：日志内容
 */
SYS_API void SYS_addLog(uint32_t type, const char* szlog);
/**
 * 读取日志信息，返回实际查询到的数目
 * type：查询的日志类型
 * start：查询起始位置，0表示最新，依次递推
 * logBuf：存放返回日志数据的缓存区
 * logNum：要查询的数目
 */
SYS_API int32_t SYS_readLogs(uint32_t type, uint32_t start, LOG_DATA* logBuf, uint32_t logNum);

/**
 * 日志文件，日志文件提供一种文件层面的日志管理
 */
typedef void* LOGFILE_HANDLE;
/**
 * 创建日志文件，返回日志句柄，仅能在初始化阶段调用
 * name：日志名称
 * buflen：日志缓存大小，0将取默认缓存
 * size：日志文件大小，0将取默认尺寸
 * opts：额外选项，备用
 */
SYS_API LOGFILE_HANDLE SYS_makeLogFile(const char* name, uint32_t buflen, uint32_t size, uint32_t opts);
/* 根据名称查找日志文件句柄 */
SYS_API LOGFILE_HANDLE SYS_findLogFile(const char* name);
/* 使能日志文件打印内容同时输出到Shell，默认关闭 */
SYS_API bool_t SYS_enableLogFileShell(LOGFILE_HANDLE file, bool_t enable);
/* 输出日志到日志文件 */
SYS_API void SYS_printfLogFile(LOGFILE_HANDLE file, const char* fmt, ...);

/* 系统报告类型 */
enum EReportType {
	REPORT_TYPE_ALARM,	/* 系统告警 */
	REPORT_TYPE_BI,		/* 开入事件报告 */
	REPORT_TYPE_BO		/* 开出事件报告 */
};
/* 事件报告数据 */
typedef struct report_data {
	uint8_t type;		/* 报告类型 */
	uint8_t objType;	/* 对象类型，目前只有单一类型，可不关心 */
	uint16_t objIndex;	/* 对象索引，开入开出为0起始的通道号，系统告警为告警事件编号（可不关心） */
	uint32_t secs;		/* 时间戳，秒 */
	uint32_t usecs;		/* 时间戳，微秒 */
	uint32_t data;		/* 报告数值，一般为布尔类型，代表动作与返回 */
	char text[48];
} REPORT_DATA;
/**
 * 读取系统事件报告信息，返回实际查询到的数目
 * type：查询的事件报告类型
 * start：查询起始位置，0表示最新，依次递推
 * logBuf：存放返回数据的缓存区
 * logNum：要查询的数目
 */
SYS_API int32_t SYS_readReports(uint32_t type, uint32_t start, REPORT_DATA* datBuf, uint32_t datNum);
/**
 * 读取自上电以来所有系统事件报告信息，返回实际查询到的数目
 * type：查询的事件报告类型
 * start：查询起始位置，0表示最新，依次递推
 * logBuf：存放返回数据的缓存区
 * logNum：要查询的数目
 */
SYS_API int32_t SYS_readRecentReports(uint32_t type, uint32_t start, REPORT_DATA* datBuf, uint32_t datNum);
/**
 * 读取自上电以来各事件的最新报告信息(每种事件只查询最新状态)，返回实际查询到的数目
 * type：查询的事件报告类型
 * start：查询起始位置，0表示最新，依次递推
 * logBuf：存放返回数据的缓存区
 * logNum：要查询的数目
 */
SYS_API int32_t SYS_readLatestReports(uint32_t type, uint32_t start, REPORT_DATA* datBuf, uint32_t datNum);
/**
 * 获取事件报告变更ID，可用此ID是否变化来判断是否有新的报告产生
 * type：查询的事件报告类型
 */
SYS_API uint32_t SYS_getReportsModifiedId(uint32_t type);

/* 录波信息 */
typedef struct record_info {
	uint32_t index;		/* 录波文件编号 */
	uint32_t secs;		/* 录波触发时间秒部分 */
	uint32_t nsec;		/* 录波触发时间秒以下部分 */
	uint32_t number;	/* 故障序号 */
	uint32_t object;	/* 录波触发对象 */
	uint32_t reason;	/* 录波触发原因 */
} RECORD_INFO;
/**
 * 触发录波
 * pts：触发时间回推点数，默认0
 * object：录波对象，应用层根据保护行为自定义
 * reason：录波原因，应用层根据保护行为自定义
 */
SYS_API void SYS_triggerRecord(uint32_t pts, uint32_t object, uint32_t reason);
/**
* 在RTCC中触发录波
* rtcc：所属RTCC句柄
* pts：触发时间回推点数，默认0
* object：录波对象，应用层根据保护行为自定义
* reason：录波原因，应用层根据保护行为自定义
*/
SYS_API void SYS_triggerRtccRecord(RTCC_HANDLE rtcc, uint32_t pts, uint32_t object, uint32_t reason);
/**
 * 列举录波信息，返回实际查询到的数目
 * start：查询起始位置，0表示最新，依次递推
 * secs：查询起始时间
 * recBuf：录波信息缓存
 * recNum：查询的数目
 */
SYS_API int32_t SYS_listRecords(uint32_t start, uint32_t secs, RECORD_INFO* recBuf, uint32_t recNum);
/**
 * 通过录波编号打开指定文件，返回通用文件句柄
 * index：录波编号，可由SYS_listRecords查询
 */
SYS_API FILE_HANDLE SYS_openRecord(uint32_t index);
/**
 * 快速检查是否未读取的录波记录
 */
SYS_API bool_t SYS_hasUnreadRecord(void);
/**
 * 统计未读取的记录信息，返回未读记录数目
 * index：返回最旧的未读录波编号
 */
SYS_API uint32_t SYS_totalUnreadRecords(uint32_t* index);
/**
* 标记记录为已读
* index：录波编号
*/
SYS_API bool_t SYS_markRecordReaded(uint32_t index);

/* 录波附加文件句柄 */
typedef void* RECAFILE_HANDLE;
/**
* [B类函数]注册一种录波附加文件。用于在录波前或录波期间写入自定义附加数据
* ext：附加文件后缀，例如：hdr、inf等
* size：附加数据最大尺寸，可默认为0，将分配录波内部数据块最大值
*/
SYS_API RECAFILE_HANDLE SYS_regRecordAfile(const char* ext, uint32_t size);
/**
* 打开指定录波附加文件。用于录波前或录波期间写入附加信息
* file：录波附加文件句柄
*/
SYS_API bool_t SYS_openRecordAfile(RECAFILE_HANDLE file);
/**
* 写入录波附加文件。用于录波前或录波期间写入附加信息，必须先打开成功才能写入，可多次调用分次写入
* file：录波附加文件句柄
* data：要写入的数据缓冲区首指针
* size：要写入的数据长度
*/
SYS_API int32_t SYS_writeRecordAfile(RECAFILE_HANDLE file, const void* data, uint32_t size);
/**
* 使用映射的方式获取录波附加文件内存地址（可直接对该地址进行数据写入）。必须在打开之后调用，且使用内存映射方式与直接写入方式只能二选一
* file：录波附加文件句柄
* size：获取映射内存的大小（保证写入操作一定不要超出此大小范围）
*/
SYS_API void* SYS_mapRecordAfile(RECAFILE_HANDLE file, uint32_t* size);
/**
* 结束录波附加文件内存映射。必须在映射写入完成后调用，用于提交有效数据
* file：录波附加文件句柄
* size：有效的数据长度
*/
SYS_API bool_t SYS_unmapRecordAfile(RECAFILE_HANDLE file, uint32_t size);
/**
* 关闭指定录波附加文件。附加文件只有写入数据并关闭后，才能在当前录波中生效
* file：录波附加文件句柄
*/
SYS_API bool_t SYS_closeRecordAfile(RECAFILE_HANDLE file);

/* 配置机制，可用于定值、软压板等机制，自动处理存储，防掉电等。具体内容需要应用层自行组织 */
typedef void* SETTINGS_HANDLE;
/**
 * [A/B类函数]创建一份保护配置（保护参数、定值、软压板），如果存在已有配置将自动加载，否则全新创建。返回配置句柄
 * name：配置名称，用来保存配置的名称，不能为空
 * size：配置大小
 * existed：输出参数，如果返回成功，这里表明这份配置是新建的还是已经存在的
 * version：版本信息，用于指定配置版本，如果版本不匹配，就配置将被丢弃
 */
SYS_API SETTINGS_HANDLE SYS_makeSettings(const char* name, uint32_t size, uint32_t version, bool_t* existed);
/**
 * 写指定位置的配置，写完成后，需要调用SYS_commitSettings提交才会生效
 * set：配置句柄
 * pos：要修改的配置位置，单位字节
 * data：要写入的配置
 * size：要写入的部分配置大小，不能超过实际配置大小
 */
SYS_API bool_t SYS_writeSettings(SETTINGS_HANDLE set, uint32_t pos, const void* data, uint32_t size);
/* 提交对配置的修改，修改完成后，需要提交一次相关改动才会生效（才会保存与传递给RTCC） */
SYS_API void SYS_commitSettings(SETTINGS_HANDLE set);
/**
* 读指定位置的配置
* set：配置句柄
* pos：要读取的配置位置，单位字节
* buff：要读取的缓存地址
* size：要读取的部分配置大小，不能超过实际配置大小
*/
SYS_API bool_t SYS_readSettings(SETTINGS_HANDLE set, uint32_t pos, void* buff, uint32_t size);
/**
 * 检查RTCC中定值是否发生变更，注意此接口只检测一次，返回上次检查到当前期间的变化
 * rtcc：RTCC句柄
 * set：配置句柄
 * 当定值发生更改，第一次调用此接口将会返回TRUE，后面调用将会返回FALSE
 */
SYS_API bool_t SYS_checkRtccSettingsModified(RTCC_HANDLE rtcc, SETTINGS_HANDLE set);
/**
 * 在RTCC中获取定值变化ID，如果此ID变化，表示定值发送变更
 * rtcc：RTCC句柄
 * set：配置句柄
 */
SYS_API uint32_t SYS_getRtccSettingsModifiedId(RTCC_HANDLE rtcc, SETTINGS_HANDLE set);
/**
* 在RTCC中读配置，专门针对RTCC优化，只能在RTCC任务期间使用
* rtcc：RTCC句柄
* set：配置句柄
* pos：要读取的配置位置，单位字节
* buff：要读取的缓存地址
* size：要读取的部分配置大小，不能超过实际配置大小
*/
SYS_API bool_t SYS_readRtccSettings(RTCC_HANDLE rtcc, SETTINGS_HANDLE set, uint32_t pos, void* buff, uint32_t size);
/**
 * 在RTCC中获取配置，直接返回指针地址，提高效率；只读严禁修改，只能在RTCC任务期间使用
 * rtcc：RTCC句柄
 * set：配置句柄
 * pos：要读取的配置位置，单位字节
 * size：要读取的部分配置大小，不能超过实际配置大小
 * 注意，此接口用于需要提升性能的大配置数据场合，使用不当可能导致不安全，严禁滥用
 */
SYS_API const void* SYS_getRtccSettings(RTCC_HANDLE rtcc, SETTINGS_HANDLE set, uint32_t pos, uint32_t size);

/* 事件机制，可用于事件报告、用户日志等机制，自动处理存储，防掉电等 */
typedef void*  EVENTS_HANDLE;
/* 事件机制额外配置：管理自增ID（将每个对象前4字节作为自增ID，从1开始编号） */
enum EEventsOpts { EVENTS_OPTS_AUTOID = 1 };
/**
 * [B类函数]创建一份事件日志（事件报告等），如果存在已有配置将自动加载，否则全新创建。返回事件句柄
 * name：事件名称，用来保存事件的名称，不能为空
 * itemSize：每个事件成员的大小，单位字节，需要4字节对齐
 * maxNum：支持的最大事件数目
 * version：版本信息，用于指定当前事件版本，如果版本不匹配，旧的事件日志将会被丢弃
 * opts：额外的配置信息，见EEventsOpts
 */
SYS_API EVENTS_HANDLE SYS_makeEvents(const char* name, uint32_t itemSize, uint32_t maxNum, uint32_t version, uint32_t opts);

/**
 * 添加单个事件，事件内容由应用层自行定义，返回事件ID（如果使能自增ID）
 * evt：事件句柄
 * data：事件数据
 * size：事件数据大小（只允许单个事件）
 */
SYS_API uint32_t SYS_addEvent(EVENTS_HANDLE evt, const void* data, uint32_t size);
/**
 * 添加事件，事件内容由应用层自行定义，返回添加成功的数目
 * evt：事件句柄
 * data：事件数据
 * size：事件数据大小（允许同时添加多个事件）
 */
SYS_API int32_t SYS_addEvents(EVENTS_HANDLE evt, const void* data, uint32_t size);
/**
 * 获取当前事件数目
 * evt：事件句柄
 */
SYS_API uint32_t SYS_getEventsCount(EVENTS_HANDLE evt);
/**
* 读取事件，从最新的事件往前读取，错误返回-1，正确返回读取个数
* evt：事件句柄
* index：事件索引，最新的事件位置为0，往前推
* buff：数据缓存区，存储读取到的事件数据
* size：数据缓存区大小，要读取的数据尺寸，单位字节
*/
SYS_API int32_t SYS_readEvents(EVENTS_HANDLE evt, uint32_t index, void* buff, uint32_t size);

/**
* 通过ID读取事件，仅在使能自动递增ID后可用，从指定的ID往前读取，错误返回-1，正确返回读取个数
* evt：事件句柄
* id：指定事件ID，往前推
* buff：数据缓存区，存储读取到的事件数据
* size：数据缓存区大小，要读取的数据尺寸，单位字节
*/
SYS_API int32_t SYS_readEventsByID(EVENTS_HANDLE evt, uint32_t id, void* buff, uint32_t size);
/* 获取最新事件日志的ID，仅在使能自动递增ID后可用 */
SYS_API uint32_t SYS_getLatestEventID(EVENTS_HANDLE evt);

/* 数学计算函数 */
SYS_API float SYS_sqrtAB(float a, float b);
SYS_API float SYS_sqrt(float x);
SYS_API float SYS_sin(float r);
SYS_API float SYS_cos(float r);
SYS_API float SYS_tan(float r);
SYS_API float SYS_asin(float r);
SYS_API float SYS_acos(float r);
SYS_API float SYS_atan(float r);
SYS_API float SYS_atan2(float y, float x);
SYS_API float SYS_pow(float x, float p);
SYS_API float SYS_log(float x);
SYS_API float SYS_log10(float x);
SYS_API uint16_t SYS_crc16(uint16_t crc, const void* dat, uint32_t len);
SYS_API uint32_t SYS_crc32(uint32_t crc, const void* dat, uint32_t len);

/**
 * 内存与字符串操作库函数
 * 部分函数与标准库相同，但部分接口处于安全考虑进行了修改与扩展，其中：
 * strcpy必须指定目标缓冲区长度
 * memchr/strchr/strstr等返回值不再是标准库中的指针，而是返回位置（-1表示未找到）
 * memmem为扩展函数，用于内存或字符段匹配返回位置
 * memchs/memnchs/strchs/strnchs为扩展函数，用于匹配字符集合（即任一字符）
 * str2xxx系列为扩展函数，用于字符串数值转换
 */
SYS_API void SYS_memset(void* buf, int32_t val, uint32_t size);
SYS_API void SYS_memcpy(void* dst, const void* src, uint32_t size);
SYS_API void SYS_memmove(void* dst, const void* src, uint32_t size);
SYS_API int32_t SYS_memcmp(const void* dat1, const void* dat2, uint32_t size);
SYS_API int32_t SYS_memchr(const void* dat, uint8_t val, uint32_t size);
SYS_API int32_t SYS_memmem(const void* dat, uint32_t datlen, const void* sub, uint32_t sublen);
SYS_API int32_t SYS_memchs(const void* dat, uint32_t datlen, const void* chs, uint32_t chslen);
SYS_API int32_t SYS_memnchs(const void* dat, uint32_t datlen, const void* chs, uint32_t chslen);
SYS_API int32_t SYS_strcmp(const char* str1, const char* str2);
SYS_API int32_t SYS_strncmp(const char* str1, const char* str2, uint32_t size);
SYS_API uint32_t SYS_strcpy(char* dst, uint32_t size, const char* str);
SYS_API uint32_t SYS_strlen(const char* str);
SYS_API int32_t SYS_strstr(const char* str, const char* sub);
SYS_API int32_t SYS_strchr(const char* str, char ch);
SYS_API int32_t SYS_strchs(const char* str, const char* chs);
SYS_API int32_t SYS_strnchs(const char* str, const char* chs);
SYS_API float SYS_str2float(const char* str, float defval);
SYS_API double SYS_str2double(const char* str, double defval);
SYS_API int32_t SYS_str2int(const char* str, int32_t defval);
SYS_API int64_t SYS_str2int64(const char* str, int64_t defval);
SYS_API uint32_t SYS_str2uint(const char* str, uint32_t radix, uint32_t defval);
SYS_API uint64_t SYS_str2uint64(const char* str, uint32_t radix, uint64_t defval);
SYS_API int32_t SYS_snprintf(char* buf, uint32_t size, const char* fmt, ...);

/* 调试打印 */
SYS_API void SYS_printf(const char* fmt, ...);
/* 注册应用层Shell命令钩子函数（唯一），可用于调试 */
typedef bool_t(*SHELL_HOOK_FUNC)(const char* cmdLine);
SYS_API void SYS_regShellHook(SHELL_HOOK_FUNC func);
/* 添加应用层Shell命令解析函数（可多个） */
typedef bool_t(*SHELL_HANDLER_FUNC)(int32_t argc, const char** argv);
SYS_API bool_t SYS_addShellHandler(SHELL_HANDLER_FUNC func);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _XH_SYSTEM_H_ */

/**
 * 此文件是对PowerSystem在业务层的扩展，为电力保护测控装置常见业务（定值、事件、显示等）提供进一步封装
 * 扩展库设计原则是尽量简化应用层工作量，简化调用与实现过程。
 * 扩展库对象都请在初始化阶段创建，即SYS_runDevice之前调用。
 * 1) 定值仅支持四种定值，每种定值只能拥有唯一实例，一般在SYS_initDevice之后创建，若有需要也可在SYS_initDevice之前创建
 * 2）事件目前支持四个示例，其用途可用户自定义，在SYS_initDevice之后创建
 * 3）四遥信号，在SYS_initDevice之后创建
 * 3）HMI仅支持唯一实例，在SYS_initDevice之后创建
 */
#ifndef _XH_APP_H_
#define _XH_APP_H_

#include "system.h"
#include "hmi.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#if defined(_MSC_VER)
#ifdef SYSTEM_EXPORTS
#define APP_API __declspec(dllexport)
#else
#define APP_API __declspec(dllimport)
#endif

#elif defined(__GNUC__)
	//GCC -fvisibility=hidden
#ifdef SYSTEM_EXPORTS
#define APP_API __attribute__((visibility("default")))
#else
#define APP_API
#endif

#else
#define APP_API

#endif

/* 全局数据类型（与ESysDataType一致） */
typedef enum app_data_type {
	APP_DATATYPE_BOOL = 1,
	APP_DATATYPE_INT, APP_DATATYPE_UINT, APP_DATATYPE_FLOAT,
	APP_DATATYPE_INT64, APP_DATATYPE_UINT64, APP_DATATYPE_FLOAT64
} APP_DATA_TYPE;
/* 全局32位数值（与SYS_DATA_VALUE一致） */
typedef union app_data_value {
	bool_t bval;
	int32_t ival;
	uint32_t uval;
	float32_t fval;
} APP_DATA_VALUE;
/* 全局64位数值 */
typedef union ext_data_value64 {
	bool_t bval;
	int32_t i32;
	uint32_t u32;
	float32_t f32;
	int64_t i64;
	uint64_t u64;
	float64_t f64;
} APP_DATA_VALUE64;

/**
 * 定值应用扩展
 * 1）提供四种定值封装
 *  a）用户定值，常见保护测控的定值内容，含多个定值区，用户可在界面或后台整定，HMI整定需要用户密码
 *  b）系统定值，常见系统参数定值，一般不分区，HMI整定需要用户密码
 *  c）压板定值，常见压板定值，一般不分区，只存放布尔量，HMI整定可要求用户密码
 *  d）内部定值，仅对工程维护人员开放的定值一般不分区，HMI整定需要管理员密码
 *  e）库虽然未对定值做限制，用途可以混用。但部分定值有特殊行为（比如压板定值HMI显示会特殊处理，内部定值修会启用内部密码校验等）
 * 2）定值可在平台初始化之前构建，以方便根据定值来初始化板卡等配置，初始化过程：
 *  a）使用APP_createSetting构建指定类型定值，如果定值数目结构未发生变化，系统将使用存储中固化的定值数值
 *  b）使用APP_initSettingXXX系列函数初始化配置定值，如果定值无64位需求，请不要使用64位接口以提高效率
 *  c）使用APP_configSetting完成所有初始化
 * 3）在应用中可使用APP_getSettingXXX与APP_setSettingXXX来读取与修改定值
 * 4）在RTCC中建议使用APP_getRtccSettingXXX来访问定值，还可使用APP_checkRtccSettingModified等辅助函数对定值变化进行监测
 * 5）定值初步支持单位与语言切换，可使用APP_switchSettingXXX来切换（若无需要，请不要使用），使用APP_getSettingDisplayXXX来访问当前定值信息
 * 6）HMI与Powbus已经对定值显示与传输进行了封装
 */
/* 四种定值：用户定值、系统定值、压板定值、内部定值 */
typedef enum app_setting_type {
	APP_SETTING_USER = 0, APP_SETTING_SYSTEM, APP_SETTING_STRAP, APP_SETTING_INNER, APP_SETTING_MAX_TYPE
} APP_SETTING_TYPE;

/* 创建定值，在设备创建完成，正式运行前均可创建。只能创建指定的几种定值，需要指定分组数目、定值数目、分区数目以及语言数目 */
APP_API bool_t APP_createSetting(uint32_t type, uint32_t grpNum, uint32_t setNum, uint32_t zoneNum, uint32_t langNum);

/* 初始化定值版本信息，不同版本无法将不会兼容（默认版本为1，可通过指定不同版本覆盖以前定值信息） */
APP_API bool_t APP_initSettingVersion(uint32_t type, uint32_t version);
/* 初始化定值项目，为定值提供名称、单位、默认值等，定值ID如果不需要可填0 */
APP_API bool_t APP_initSettingItem(uint32_t type, uint32_t idx, uint32_t sid, uint32_t datType, const char* name, const char* unit, APP_DATA_VALUE val);
APP_API bool_t APP_initSettingItem64(uint32_t type, uint32_t idx, uint32_t sid, uint32_t datType, const char* name, const char* unit, APP_DATA_VALUE64 val);
/* 初始化定值数值范围，默认不限制范围 */
APP_API bool_t APP_initSettingRange(uint32_t type, uint32_t idx, uint32_t datType, APP_DATA_VALUE minVal, APP_DATA_VALUE maxVal);
APP_API bool_t APP_initSettingRange64(uint32_t type, uint32_t idx, uint32_t datType, APP_DATA_VALUE64 minVal, APP_DATA_VALUE64 maxVal);
/* 初始化定值分组信息，可选配置 */
APP_API bool_t APP_initSettingGroup(uint32_t type, uint32_t grp, uint32_t setNum, const char* name);
/* 初始化定值第二套单位换算配置，可用于一二次值切换等场景，可选配置 */
APP_API bool_t APP_initSettingUnitView2(uint32_t type, uint32_t idx, float32_t factor, const char* unit);
/* 初始化定值第三套单位换算配置，可选配置 */
APP_API bool_t APP_initSettingUnitView3(uint32_t type, uint32_t idx, float32_t factor, const char* unit);
/* 初始化定值项其它语言下的文本配置，可选配置 */
APP_API bool_t APP_initSettingItemLanguage(uint32_t type, uint32_t idx, uint32_t lang, const char*name, const char* unit, const char* unit2, const char* unit3);
/* 初始化定值分组其它语言下的名称，可选配置 */
APP_API bool_t APP_initSettingGroupLanguage(uint32_t type, uint32_t grp, uint32_t lang, const char* name);
/* 设置定值显示属性，可分别对人机交互和后台管理指定是否显示，默认都显示 */
APP_API bool_t APP_initSettingVisible(uint32_t type, uint32_t idx, bool_t hmiVisible, bool_t commVisible);
/* 配置定值，在所有初始化配置完成调用此接口进行定值配置 */
APP_API bool_t APP_configSetting(uint32_t type);

/* 设置当前定值区定值的值，可在人机交互或通讯服务中调用 */
APP_API bool_t APP_setSettingValue(uint32_t type, uint32_t idx, uint32_t datType, APP_DATA_VALUE val);
APP_API bool_t APP_setSettingValue64(uint32_t type, uint32_t idx, uint32_t datType, APP_DATA_VALUE64 val);
APP_API bool_t APP_setSettingBool(uint32_t type, uint32_t idx, bool_t val);
APP_API bool_t APP_setSettingInt32(uint32_t type, uint32_t idx, int32_t val);
APP_API bool_t APP_setSettingUint32(uint32_t type, uint32_t idx, uint32_t val);
APP_API bool_t APP_setSettingFloat32(uint32_t type, uint32_t idx, float32_t val);
APP_API bool_t APP_setSettingInt64(uint32_t type, uint32_t idx, int64_t val);
APP_API bool_t APP_setSettingUint64(uint32_t type, uint32_t idx, uint64_t val);
APP_API bool_t APP_setSettingFloat64(uint32_t type, uint32_t idx, float64_t val);
APP_API bool_t APP_checkSettingValue(uint32_t type, uint32_t idx, uint32_t datType, APP_DATA_VALUE val);
APP_API bool_t APP_checkSettingValue64(uint32_t type, uint32_t idx, uint32_t datType, APP_DATA_VALUE64 val);
/* 设置指定定值区定值的值，可在人机交互或通讯服务中调用 */
APP_API bool_t APP_setSettingZoneValue(uint32_t type, uint32_t zone, uint32_t idx, uint32_t datType, APP_DATA_VALUE val);
APP_API bool_t APP_setSettingZoneValue64(uint32_t type, uint32_t zone, uint32_t idx, uint32_t datType, APP_DATA_VALUE64 val);

/* 提交修改，在修改定值完成后，需要调用提交才可实时生效 */
APP_API bool_t APP_commitSetting(uint32_t type);

/* 按照当前显示单位进行数值设置 */
APP_API bool_t APP_setSettingDisplayValue(uint32_t type, uint32_t idx, uint32_t datType, APP_DATA_VALUE val);
APP_API bool_t APP_setSettingDisplayValue64(uint32_t type, uint32_t idx, uint32_t datType, APP_DATA_VALUE64 val);
APP_API bool_t APP_checkSettingDisplayValue(uint32_t type, uint32_t idx, uint32_t datType, APP_DATA_VALUE val);
APP_API bool_t APP_checkSettingDisplayValue64(uint32_t type, uint32_t idx, uint32_t datType, APP_DATA_VALUE64 val);
/* 获取当前显示单位下的数值 */
APP_API uint32_t APP_getSettingDisplayValue(uint32_t type, uint32_t idx, APP_DATA_VALUE* val);
APP_API uint32_t APP_getSettingDisplayValue64(uint32_t type, uint32_t idx, APP_DATA_VALUE64* val);

/* 获取定值数目 */
APP_API uint32_t APP_getSettingCount(uint32_t type);
/* 获取定值区数目 */
APP_API uint32_t APP_getSettingZoneCount(uint32_t type);
/* 获取定值分组数目 */
APP_API uint32_t APP_getSettingGroupCount(uint32_t type);
/* 获取定值ID，如果无效或未设置将返回0 */
APP_API uint32_t APP_getSettingId(uint32_t type, uint32_t idx);
/* 获取定值数据类型，如果无效将返回0 */
APP_API uint32_t APP_getSettingDataType(uint32_t type, uint32_t idx);
/* 获取定值数值范围，返回数据类型，最大最小值指针可为空 */
APP_API uint32_t APP_getSettingRange(uint32_t type, uint32_t idx, APP_DATA_VALUE* minVal, APP_DATA_VALUE* maxVal);
APP_API uint32_t APP_getSettingRange64(uint32_t type, uint32_t idx, APP_DATA_VALUE64* minVal, APP_DATA_VALUE64* maxVal);

/* 获取定值当前显示名称与单位，保证返回不会为空指针 */
APP_API const char* APP_getSettingDisplayName(uint32_t type, uint32_t idx);
APP_API const char* APP_getSettingDisplayUnit(uint32_t type, uint32_t idx);
APP_API const char* APP_getSettingDisplayGroup(uint32_t type, uint32_t grp);

/* 切换定值区，zone从0开始 */
APP_API bool_t APP_switchSettingZone(uint32_t type, uint32_t zone);
/* 切换定值显示单位，view从0开始 */
APP_API bool_t APP_switchSettingView(uint32_t type, uint32_t view);
/* 切换定值语言，lang从0开始 */
APP_API bool_t APP_switchSettingLanguage(uint32_t type, uint32_t lang);

/* 获取当前活动定值分区 */
APP_API uint32_t APP_getSettingZone(uint32_t type);
/* 获取当前有效的单位视图 */
APP_API uint32_t APP_getSettingView(uint32_t type);
/* 获取当前有效的语言 */
APP_API uint32_t APP_getSettingLanguage(uint32_t type);

/* 获取分组信息 */
APP_API uint32_t APP_getSettingGroupFirstItem(uint32_t type, uint32_t grp);
APP_API uint32_t APP_getSettingGroupItemCount(uint32_t type, uint32_t grp);

/* 获取当前定值区定值的值，返回数据类型，如果无效将返回0 */
APP_API uint32_t APP_getSettingValue(uint32_t type, uint32_t idx, APP_DATA_VALUE* val);
APP_API uint32_t APP_getSettingValue64(uint32_t type, uint32_t idx, APP_DATA_VALUE64* val);
/* 直接获取指定类型的当前定值区定值的值，如果失败或类型不匹配，将返回0 */
APP_API bool_t APP_getSettingBool(uint32_t type, uint32_t idx);
APP_API int32_t APP_getSettingInt32(uint32_t type, uint32_t idx);
APP_API uint32_t APP_getSettingUint32(uint32_t type, uint32_t idx);
APP_API float32_t APP_getSettingFloat32(uint32_t type, uint32_t idx);
APP_API int64_t APP_getSettingInt64(uint32_t type, uint32_t idx);
APP_API uint64_t APP_getSettingUint64(uint32_t type, uint32_t idx);
APP_API float64_t APP_getSettingFloat64(uint32_t type, uint32_t idx);
/* 获取指定定值区定值的值，返回数据类型，如果无效将返回0 */
APP_API uint32_t APP_getSettingZoneValue(uint32_t type, uint32_t zone, uint32_t idx, APP_DATA_VALUE* val);
APP_API uint32_t APP_getSettingZoneValue64(uint32_t type, uint32_t zone, uint32_t idx, APP_DATA_VALUE64* val);

/* 在RTCC中快速检查定值是否修改，将返回上一次检查到当前期间是否修改结果 */
APP_API bool_t APP_checkRtccSettingModified(RTCC_HANDLE rtcc, uint32_t type);
APP_API uint32_t APP_getRtccSettingModifiedId(RTCC_HANDLE rtcc, uint32_t type);
/* 在RTCC中快速获取定值的值，请保证传递参数准确有效 */
APP_API uint32_t APP_getRtccSettingValue(RTCC_HANDLE rtcc, uint32_t type, uint32_t idx, APP_DATA_VALUE* val);
APP_API uint32_t APP_getRtccSettingValue64(RTCC_HANDLE rtcc, uint32_t type, uint32_t idx, APP_DATA_VALUE64* val);
APP_API bool_t APP_getRtccSettingBool(RTCC_HANDLE rtcc, uint32_t type, uint32_t idx);
APP_API int32_t APP_getRtccSettingInt32(RTCC_HANDLE rtcc, uint32_t type, uint32_t idx);
APP_API uint32_t APP_getRtccSettingUint32(RTCC_HANDLE rtcc, uint32_t type, uint32_t idx);
APP_API float32_t APP_getRtccSettingFloat32(RTCC_HANDLE rtcc, uint32_t type, uint32_t idx);
APP_API int64_t APP_getRtccSettingInt64(RTCC_HANDLE rtcc, uint32_t type, uint32_t idx);
APP_API uint64_t APP_getRtccSettingUint64(RTCC_HANDLE rtcc, uint32_t type, uint32_t idx);
APP_API float64_t APP_getRtccSettingFloat64(RTCC_HANDLE rtcc, uint32_t type, uint32_t idx);

/**
 * 应用层事件封装，针对应用层常用场景，提供简单的封装
 * 1）在初始化时使用APP_createEvent构建对应的事件类型
 * 2）运行时应用或逻辑中使用APP_addEvent添加事件
 * 3）使用APP_readEvent等读取事件信息，HMI与Powbus已经封装对事件的显示与传递
 */
typedef struct app_event_item
{
	uint32_t id;		//事件ID，顺序递增
	uint32_t secs;		//时间（秒以上部分）
	uint32_t nsecs;		//时间（纳秒部分）
	uint32_t object;	//对象（用户自定义编码，可选）
	char text[48];		//事件描述
} APP_EVENT_ITEM;
/* 提供四种事件：运行事件、动作事件、操作事件、用户事件；此处含义不固定，可任意使用或在应用层重定义 */
typedef enum app_event_type {
	APP_EVENT_RUN = 0, APP_EVENT_ACTION, APP_EVENT_OPER, APP_EVENT_USER, APP_EVENT_MAX_TYPE
} APP_EVENT_TYPE;
/* 创建事件，只能在设备初始化完成，正式运行前创建 */
APP_API bool_t APP_createEvent(uint32_t type, uint32_t maxNum);
/* 添加事件，可指定时刻，若时间数字为0，内部将自动附加当前时间 */
APP_API bool_t APP_addEvent(uint32_t type, uint32_t secs, uint32_t nsec, uint32_t object, const char* text);
/* 读取所有事件，start：起始读取索引，0表示最新，返回读取的事件数目（从最新到最旧排列） */
APP_API int32_t APP_readEvent(uint32_t type, uint32_t start, APP_EVENT_ITEM* buff, int32_t count);
/* 读取近期事件（从上电到现在），start：起始读取索引，0表示最新，返回读取的事件数目（从最新到最旧排列） */
APP_API int32_t APP_readRecentEvent(uint32_t type, uint32_t start, APP_EVENT_ITEM* buff, int32_t count);
/* 读取最新事件（从上电到现在每种事件的最新状态，依赖object编号），start：起始读取索引，0表示最新，返回读取的事件数目（从最新到最旧排列） */
APP_API int32_t APP_readLatestEvent(uint32_t type, uint32_t start, APP_EVENT_ITEM* buff, int32_t count);
/* 读取指定ID及其之前的事件，id：事件ID，返回读取的事件数目（从最新到最旧排列） */
APP_API int32_t APP_readEventById(uint32_t type, uint32_t id, APP_EVENT_ITEM* buff, int32_t count);
/* 获取最新事件ID */
APP_API uint32_t APP_getLatestEventId(uint32_t type);

/**
 * 信号处理，提供四种常见信号的封装：遥信、遥测、遥控、遥调，还提供额外两种信号：内部信号、外部信号
 * 1）在平台初始化阶段进行信号初始化：
 *  a）通过APP_createSignal初始化构建对应的信号
 *  b）使用APP_initSignalXXX配置信号
 *  c）使用APP_configSignal完成构建与配置
 * 2）运行中使用APP_getSignalXXX与APP_setSignalXXX读写信号数值
 * 3）在RTCC中可使用APP_getRtccSignalXXX与APP_setRtccSignalXXX读写信号数值
 * 4）读写信号时注意方向。遥信遥测一般由逻辑与业务改写数值，遥控遥调则由HMI或后台服务写值（建议，但库并不限制）
 * 5）遥控遥调对应的HMI界面已经封装了对应操作，Powbus也已经支持遥控遥调。自行处理时需要注意：
 *  a）遥控遥调支持直控与选控，可通过APP_setSignalCtrlType配置
 *  b）控制过程可由应用层自行处理，也可由平台直接处理，可通过APP_switchSignalCtrlMode实时切换
 *  c）通讯服务程序使用APP_selectSignalCtrl/APP_executeSignalCtrl/APP_finishSignalCtrl进行控制
 *  d）应用逻辑使用APP_getSignalCtrlRequest来检查控制请求，还可使用APP_checkSignalCtrlRequest等来辅助检查
 *	e）应用逻辑使用APP_replySignalCtrl来允许或拒绝来自外部的控制请求
 *	f）通讯服务程序可使用APP_getSignalCtrlReply来检查应用逻辑是允许还是拒绝
 *  g）如果控制过程选择由平台层处理，应用逻辑可不关心控制过程，可直接取值使用，还可使用APP_checkSignalCtrlChanged等来辅助检查
 */
 /* 六种信号：遥信、遥测、内部信号、遥控、遥调、外部信号；此处信号名字只是用途建议，实际用途可以混用 */
typedef enum app_signal_type {
	APP_SIGNAL_YX = 0, APP_SIGNAL_YC, APP_SIGNAL_INN, APP_SIGNAL_YK, APP_SIGNAL_YT, APP_SIGNAL_EXT, APP_SIGNAL_MAX_TYPE
} APP_SIGNAL_TYPE;
/* 创建信号 */
APP_API bool_t APP_createSignal(uint32_t type, uint32_t grpNum, uint32_t itemNum);
/* 初始化信号 */
APP_API bool_t APP_initSignalItem(uint32_t type, uint32_t index, uint32_t dataType, const char* name, const char* unit, APP_DATA_VALUE defVal);
/* 初始化信号数值有效范围（一般用于遥调） */
APP_API bool_t APP_initSignalRange(uint32_t type, uint32_t index, uint32_t dataType, APP_DATA_VALUE minVal, APP_DATA_VALUE maxVal);
/* 初始化定值分组信息，可选配置 */
APP_API bool_t APP_initSignalGroup(uint32_t type, uint32_t grp, uint32_t itemNum, const char* name);
/* 配置定值，在所有初始化配置完成调用此接口进行定值配置 */
APP_API bool_t APP_configSignal(uint32_t type);

/* 获取信号数目 */
APP_API uint32_t APP_getSignalCount(uint32_t type);
/* 获取信号分组状况 */
APP_API uint32_t APP_getSignalGroupCount(uint32_t type);
APP_API uint32_t APP_getSignalGroupFirstItem(uint32_t type, uint32_t grp);
APP_API uint32_t APP_getSignalGroupItemCount(uint32_t type, uint32_t grp);
/* 获取信号数据类型 */
APP_API uint32_t APP_getSignalDataType(uint32_t type, uint32_t idx);
/* 获取信号描述文本，保证返回不会出现空指针 */
APP_API const char* APP_getSignalDisplayName(uint32_t type, uint32_t idx);
APP_API const char* APP_getSignalDisplayUnit(uint32_t type, uint32_t idx);
APP_API const char* APP_getSignalDisplayGroup(uint32_t type, uint32_t grp);
/* 获取信号数值范围 */
APP_API uint32_t APP_getSignalRange(uint32_t type, uint32_t idx, APP_DATA_VALUE* minVal, APP_DATA_VALUE* maxVal);
APP_API bool_t APP_checkSignalValue(uint32_t type, uint32_t idx, uint32_t datType, APP_DATA_VALUE val);

/* 获取信号数值 */
APP_API uint32_t APP_getSignalDisplayValue(uint32_t type, uint32_t index, APP_DATA_VALUE* value);
APP_API uint32_t APP_getSignalValue(uint32_t type, uint32_t index, APP_DATA_VALUE* value);
APP_API bool_t APP_getSignalBool(uint32_t type, uint32_t index);
APP_API int32_t APP_getSignalInt32(uint32_t type, uint32_t index);
APP_API uint32_t APP_getSignalUint32(uint32_t type, uint32_t index);
APP_API float32_t APP_getSignalFloat32(uint32_t type, uint32_t index);
/* 设置信号的数值，注意此接口不做拦截，由应用层保证对信号的合理调用 */
APP_API bool_t APP_setSignalValue(uint32_t type, uint32_t index, uint32_t dataType, APP_DATA_VALUE value);
APP_API bool_t APP_setSignalBool(uint32_t type, uint32_t index, bool_t value);
APP_API bool_t APP_setSignalInt32(uint32_t type, uint32_t index, int32_t value);
APP_API bool_t APP_setSignalUint32(uint32_t type, uint32_t index, uint32_t value);
APP_API bool_t APP_setSignalFloat32(uint32_t type, uint32_t index, float32_t value);
/* 信号数值强制更新选项：不更新变位时标 */
typedef enum app_signal_update_opt {
	APP_SIGNAL_UPDATE_NOTIME = 1
} APP_SIGNAL_UPDATE_OPT;
/* 强制更新信号数值，强制更新函数会视作变位处理，引起某些关联通讯重新发送，opts见APP_SIGNAL_UPDATE_OPT，默认可输入0 */
APP_API bool_t APP_updateSignalValue(uint32_t type, uint32_t index, uint32_t dataType, APP_DATA_VALUE value, uint32_t opts);
APP_API bool_t APP_updateSignalBool(uint32_t type, uint32_t index, bool_t value, uint32_t opts);
APP_API bool_t APP_updateSignalInt32(uint32_t type, uint32_t index, int32_t value, uint32_t opts);
APP_API bool_t APP_updateSignalUint32(uint32_t type, uint32_t index, uint32_t value, uint32_t opts);
APP_API bool_t APP_updateSignalFloat32(uint32_t type, uint32_t index, float32_t value, uint32_t opts);

/* 在RTCC中获取信号数值，针对RTCC优化（可获取当前所有有效数值） */
APP_API uint32_t APP_getRtccSignalValue(RTCC_HANDLE rtcc, uint32_t type, uint32_t index, APP_DATA_VALUE* value);
APP_API bool_t APP_getRtccSignalBool(RTCC_HANDLE rtcc, uint32_t type, uint32_t index);
APP_API int32_t APP_getRtccSignalInt32(RTCC_HANDLE rtcc, uint32_t type, uint32_t index);
APP_API uint32_t APP_getRtccSignalUint32(RTCC_HANDLE rtcc, uint32_t type, uint32_t index);
APP_API float32_t APP_getRtccSignalFloat32(RTCC_HANDLE rtcc, uint32_t type, uint32_t index);
/* 在RTCC中设置信号数值，针对RTCC优化（仅用于更新遥信遥测数值） */
APP_API bool_t APP_setRtccSignalValue(RTCC_HANDLE rtcc, uint32_t type, uint32_t index, uint32_t dataType, APP_DATA_VALUE value);
APP_API bool_t APP_setRtccSignalBool(RTCC_HANDLE rtcc, uint32_t type, uint32_t index, bool_t value);
APP_API bool_t APP_setRtccSignalInt32(RTCC_HANDLE rtcc, uint32_t type, uint32_t index, int32_t value);
APP_API bool_t APP_setRtccSignalUint32(RTCC_HANDLE rtcc, uint32_t type, uint32_t index, uint32_t value);
APP_API bool_t APP_setRtccSignalFloat32(RTCC_HANDLE rtcc, uint32_t type, uint32_t index, float32_t value);
/* 在RTCC中强制更新信号数值，强制更新函数会视作变位处理，引起某些关联通讯重新发送，opts见APP_SIGNAL_UPDATE_OPT，默认可输入0 */
APP_API bool_t APP_updateRtccSignalValue(RTCC_HANDLE rtcc, uint32_t type, uint32_t index, uint32_t dataType, APP_DATA_VALUE value, uint32_t opts);
APP_API bool_t APP_updateRtccSignalBool(RTCC_HANDLE rtcc, uint32_t type, uint32_t index, bool_t value, uint32_t opts);
APP_API bool_t APP_updateRtccSignalInt32(RTCC_HANDLE rtcc, uint32_t type, uint32_t index, int32_t value, uint32_t opts);
APP_API bool_t APP_updateRtccSignalUint32(RTCC_HANDLE rtcc, uint32_t type, uint32_t index, uint32_t value, uint32_t opts);
APP_API bool_t APP_updateRtccSignalFloat32(RTCC_HANDLE rtcc, uint32_t type, uint32_t index, float32_t value, uint32_t opts);

/* 信号死区数值，当数值变化超过死区值时，视作数值更改，一般用于遥测上送 */
APP_API bool_t APP_setSignalDeadZone(uint32_t type, uint32_t index, float32_t val);
APP_API float32_t APP_getSignalDeadZone(uint32_t type, uint32_t index);

/* 检查该类信号数值是否更新，返回上一次到这次调用期间是否有任一数值发生变化，可用于所有信号，但不建议多处调用 */
APP_API bool_t APP_checkSignalDataModified(uint32_t type);
/* 获取该类信号数值最新更改序号，可通过判断id是否变化，来确认是否有任一数值发生变化，可用于所有信号 */
APP_API uint32_t APP_getSignalDataModifiedId(uint32_t type);
/* 检查某信号数值是否发送更改，此接口返回是否更改结果，并重置相关标志，可用于所有信号，但不建议多处调用 */
APP_API bool_t APP_checkSignalValueChanged(uint32_t type, uint32_t index);
/* 获取某信号数值更改序号，可通过判断id是否变化，来确认数值是否发生变化，可用于所有信号 */
APP_API uint32_t APP_getSignalValueChangedId(uint32_t type, uint32_t index);
/* 获取某信号变化时刻的信息，返回数据类型，可用于所有信号 */
APP_API uint32_t APP_getSignalValueChanged(uint32_t type, uint32_t index, APP_DATA_VALUE* value, uint32_t* secs, uint32_t* nsec);

/*** 信号控制管理，如果不需要控制模型，可不使用这部分API ***/
/* 控制类型：直控，选控 */
typedef enum app_signal_ctrltype {
	APP_SIGNAL_CTRLTYPE_DIRECT = 0, APP_SIGNAL_CTRLTYPE_SELECT
} APP_SIGNAL_CTRLTYPE;
/* 设置信号操作类型（仅遥控遥调），传入APP_SIGNAL_CTRLTYPE，一般在初始化时设置 */
APP_API bool_t APP_setSignalCtrlType(uint32_t type, uint32_t index, uint32_t ctrlType);
APP_API uint32_t APP_getSignalCtrlType(uint32_t type, uint32_t index);

/* 控制模式：普通模式（需与应用交互），锁定模式（不允许任何控制），直通模式（不交互直接允许） */
typedef enum app_signal_ctrlmode {
	APP_SIGNAL_CTRLMODE_NORMAL = 0, APP_SIGNAL_CTRLMODE_LOCK, APP_SIGNAL_CTRLMODE_PASS
} APP_SIGNAL_CTRLMODE;
/* 切换信号操作模式（仅遥控遥调），传入APP_SIGNAL_CTRLMODE */
APP_API bool_t APP_switchSignalCtrlMode(uint32_t type, uint32_t index, uint32_t mode);
APP_API uint32_t APP_getSignalCtrlMode(uint32_t type, uint32_t index);

/* 选择操作（仅遥控遥调），供通讯程序调用 */
APP_API bool_t APP_selectSignalCtrl(uint32_t type, uint32_t index);
/* 执行操作（仅遥控遥调），供通讯程序调用 */
APP_API bool_t APP_executeSignalCtrl(uint32_t type, uint32_t index, uint32_t dataType, APP_DATA_VALUE value);
/* 完成操作（仅遥控遥调），供通讯程序调用，控制中调用将中断控制流程，控制完成调用将重置状态 */
APP_API bool_t APP_finishSignalCtrl(uint32_t type, uint32_t index);

/* 检查是否有控制信号数值生效（仅遥控遥调通过控制流程更新），返回上一次到这次调用期间是否数值更改 */
APP_API bool_t APP_checkSignalCtrlChanged(uint32_t type);
/* 获取控制成功序号，可通过判断id是否变化，来确认是否有新的控制生效 */
APP_API uint32_t APP_getSignalCtrlChangedId(uint32_t type);

/* 控制请求：无请求，请求选择操作，请求执行操作 */
typedef enum app_signal_ctrlreq {
	APP_SIGNAL_CTRLREQ_NONE = 0, APP_SIGNAL_CTRLREQ_SELECT, APP_SIGNAL_CTRLREQ_EXECUTE
} APP_SIGNAL_CTRLREQ;
/* 获取信号操作状态（仅遥控遥调），返回APP_SIGNAL_CTRLREQ */
APP_API uint32_t APP_getSignalCtrlRequest(uint32_t type, uint32_t index);
/* 获取信号操作数值（仅遥控遥调），注意此数值是当前请求控制值，不是最终的值，如果有效返回数据类型 */
APP_API uint32_t APP_getSignalCtrlValue(uint32_t type, uint32_t index, APP_DATA_VALUE* value);
/* 检查是否有控制请求信号待处理（仅遥控遥调），返回上一次到这次调用期间是否有请求到达 */
APP_API bool_t APP_checkSignalCtrlRequest(uint32_t type);
/* 获取控制请求最新序号，可通过判断id是否变化，来确认是否有新的控制请求 */
APP_API uint32_t APP_getSignalCtrlRequestId(uint32_t type);

/* 控制回应：无，同意选择操作，同意执行操作，选择中无回应（中间状态），执行中无回应（中间状态），拒绝操作，请求超时 */
typedef enum app_signal_ctrlreply {
	APP_SIGNAL_CTRLREPLY_NONE = 0, APP_SIGNAL_CTRLREPLY_SELECT, APP_SIGNAL_CTRLREPLY_EXECUTE,
	APP_SIGNAL_CTRLREPLY_SELING = 50, APP_SIGNAL_CTRLREPLY_EXEING,
	APP_SIGNAL_CTRLREPLY_DENY = 100, APP_SIGNAL_CTRLREPLY_TIMEOUT
} APP_SIGNAL_CTRLREPLY;
/* 响应操作结果（仅遥控遥调），仅可回应APP_SIGNAL_CTRLREPLY_NONE、APP_SIGNAL_CTRLREPLY_SELECT与APP_SIGNAL_CTRLREPLY_EXECUTE */
APP_API bool_t APP_replySignalCtrl(uint32_t type, uint32_t index, uint32_t reply);
/* 获取信号操作回应（仅遥控遥调），返回APP_SIGNAL_CTRLREPLY */
APP_API uint32_t APP_getSignalCtrlReply(uint32_t type, uint32_t index);

/*** 信号关联管理，如果不需要信号自动关联赋值，可不使用这部分API ***/
/* 将信号与BI逻辑通道关联，注意仅遥信遥测支持从BI映射 */
APP_API bool_t APP_setSignalBIMap(uint32_t type, uint32_t index, uint32_t chan);
/* 将信号与MI逻辑通道关联，注意仅遥信遥测支持从MI映射 */
APP_API bool_t APP_setSignalMIMap(uint32_t type, uint32_t index, uint32_t chan);
/* 将信号与BO逻辑通道关联，注意仅遥控遥调支持从BO映射 */
APP_API bool_t APP_setSignalBOMap(uint32_t type, uint32_t index, uint32_t chan);
/* 将信号与MO逻辑通道关联，注意仅遥控遥调支持从MO映射 */
APP_API bool_t APP_setSignalMOMap(uint32_t type, uint32_t index, uint32_t chan);
/* 信号映射数据同步，如果设置了映射关联，需要在RTCC或其它周期函数中调用此接口用于刷新平台数据 */
APP_API void APP_syncSignalMap(void);

/**
 * HMI扩展
 * 1）HMI所有构建函数建议在其它业务初始化之后，系统运行前完成全部构建
 * 2）构建与配置完成后调用APP_startHmi启动HMI服务
 * 3）如果有需要，可在HMI响应的回调对HMI进行操作处理（比如验证密码等）
 * 需要注意的是，HMI相关函数大部分都用于HMI的配置与构造，除非是特殊说明，运行时不要在保护逻辑或其它任务中对HMI进行控制或调用
 */
/* 构建HMI模块与主界面，返回主窗体对象指针 */
APP_API HMI_WIDGET* APP_createHmi(const char* name, uint32_t width, uint32_t height, uint32_t font);
/* 构建HMI标准主界面内容（构建空白内容区与默认状态栏），返回内容区的组合框容器指针 */
APP_API HMI_GROUP* APP_buildHmiMainFrame(HMI_WIDGET* frame, uint32_t opts);
enum app_hmi_mainframe_opts { APPHMI_MAINFRAME_OPT_NOSETZONE = 1, APPHMI_MAINFRAME_OPT_NOSYNC = 2};
/* 为当前HMI菜单项，parent为空将创建主菜单，否则创建子菜单 */
APP_API HMI_MENU* APP_createHmiMenu(const char* name, HMI_MENU* parent);
/* 关联菜单项与窗体 */
APP_API bool_t APP_linkHmiMenuWidget(HMI_MENU* menu, HMI_WIDGET* widget);
/* 获取对应窗体 */
APP_API HMI_WIDGET* APP_getHmiMainWidget(void);
APP_API HMI_WIDGET* APP_getHmiShowWidget(void);

/* 创建版本信息页面，opts：1构建详细版本信息页面 */
APP_API HMI_WIDGET* APP_createHmiVersionPage(const char* name, uint32_t opts, HMI_MENU* menu);
enum app_hmi_versionpage_opts { APPHMI_VERSIONPAGE_OPT_DETAIL = 1, APPHMI_VERSIONPAGE_OPT_NOFPGA = 2 };
/* 创建AI信息页面，opts：1启用波形图 */
APP_API HMI_WIDGET* APP_createHmiAIPage(const char* name, uint32_t opts, HMI_MENU* menu);
enum app_hmi_aipage_opts { APPHMI_AIPAGE_OPT_WAVE = 1 };
/* 创建BI信息页面，opts：仅备用 */
APP_API HMI_WIDGET* APP_createHmiBIPage(const char* name, uint32_t opts, HMI_MENU* menu);
/* 创建日志信息页面，type：日志类型 */
APP_API HMI_WIDGET* APP_createHmiLogPage(const char* name, uint32_t type, HMI_MENU* menu);
/* 录波信息解析回调接口，将录波信息解析为字符串存放到szbuf中，返回字符串长度 */
typedef int32_t(*APP_HMI_RECORDINFO_FUNC)(char* szbuf, int32_t szlen, const RECORD_INFO* info);
/* 创建录波信息页面，func：录波信息解析回调函数 */
APP_API HMI_WIDGET* APP_createHmiRecordPage(const char* name, APP_HMI_RECORDINFO_FUNC func, HMI_MENU* menu);
/* 创建系统报告查看页面，opts：0顺序显示所有报告，1显示各系统对象最新报告，2显示上电以来的所有报告 */
APP_API HMI_WIDGET* APP_createHmiReportPage(const char* name, uint32_t type, uint32_t opts, HMI_MENU* menu);
enum app_hmi_reportpage_opts { APPHMI_REPORTPAGE_OPT_RTDAT = 1, APPHMI_REPORTPAGE_OPT_CURDAT = 2 };
/* 创建事件报告查看页面，opts：0顺序显示所有事件，1显示各事件对象最新状态，2显示上电以来的所有事件  */
APP_API HMI_WIDGET* APP_createHmiEventPage(const char* name, uint32_t type, uint32_t opts, HMI_MENU* menu);
enum app_hmi_eventpage_opts { APPHMI_EVENTPAGE_OPT_RTDAT = 1, APPHMI_EVENTPAGE_OPT_CURDAT = 2 };
/* 创建系统报告弹出页面，opts：见APP_createHmiReportPage */
APP_API HMI_WIDGET* APP_createHmiReportPopPage(const char* name, uint32_t type, uint32_t opts);
/* 创建事件报告弹出页面，opts：见APP_createHmiEventPage */
APP_API HMI_WIDGET* APP_createHmiEventPopPage(const char* name, uint32_t type, uint32_t opts);
/* 创建网口设置页面，port：网络端口号，0起始；opts：1需要密码 */
APP_API HMI_WIDGET* APP_createHmiNetworkPage(const char* name, uint32_t port, uint32_t opts, HMI_MENU* menu);
enum app_hmi_networkpage_opts { APPHMI_NETWORKPAGE_OPT_PWD = 1 };
/* 创建时间设置页面，opts：1需要密码 */
APP_API HMI_WIDGET* APP_createHmiDateTimePage(const char* name, uint32_t opts, HMI_MENU* menu);
enum app_hmi_datetimepage_opts { APPHMI_DATETIMEPAGE_OPT_PWD = 1 };
/* 创建定值查看页面，type：定值类型；opts：备用*/
APP_API HMI_WIDGET* APP_createHmiSettingViewPage(const char* name, uint32_t type, uint32_t opts, HMI_MENU* menu);
/* 创建定值编辑页面，type：定值类型；opts：1禁用密码，2修改后立刻生效 */
APP_API HMI_WIDGET* APP_createHmiSettingEditPage(const char* name, uint32_t type, uint32_t opts, HMI_MENU* menu);
enum app_hmi_settingeditpage_opts { APPHMI_SETTINGEDITPAGE_OPT_NOPWD = 1, APPHMI_SETTINGEDITPAGE_OPT_RTSAVE = 2 };
/* 创建定值区切换页面，type：定值类型；opts：1禁用密码 */
APP_API HMI_WIDGET* APP_createHmiSettingZoneEditPage(const char* name, uint32_t type, uint32_t opts, HMI_MENU* menu);
enum app_hmi_settingzoneeditpage_opts { APPHMI_SETTINGZONEEDITPAGE_OPT_NOPWD = 1 };
/* 创建信号查看页面，type：信号类型 */
APP_API HMI_WIDGET* APP_createHmiSignalViewPage(const char* name, uint32_t type, uint32_t opts, HMI_MENU* menu);
/* 创建信号控制页面，type：信号类型（仅遥控遥调）；opts：1禁用密码 */
APP_API HMI_WIDGET* APP_createHmiSignalEditPage(const char* name, uint32_t type, uint32_t opts, HMI_MENU* menu);
enum app_hmi_signaleditpage_opts { APPHMI_SIGNALEDITPAGE_OPT_NOPWD = 1 };
/* HMI定值修改回调函数 */
typedef void(*APP_HMI_SETTING_CHANGE_FUNC)(uint32_t type, uint32_t index, uint32_t dataType, const void* value);
/* 设置HMI定值修改回调函数，将在HMI修改定值时调用 */
APP_API bool_t APP_setHmiSettingChangedFunc(APP_HMI_SETTING_CHANGE_FUNC func);
/* HMI定值区修改回调函数 */
typedef void(*APP_HMI_SETTINGZONE_CHANGE_FUNC)(uint32_t type, uint32_t zone);
/* 设置HMI定值区修改回调函数，将在HMI切换定值区时调用 */
APP_API bool_t APP_setHmiSettingZoneChangedFunc(APP_HMI_SETTINGZONE_CHANGE_FUNC func);
/* HMI信号量修改回调函数，其中ctrlReq参见APP_SIGNAL_CTRLREQ，如果是选择操作，将不附带数据（value为空） */
typedef void(*APP_HMI_SIGNAL_CHANGE_FUNC)(uint32_t type, uint32_t index, uint32_t ctrlReq, uint32_t dataType, const void* value);
/* 设置HMI信号量控制回调函数，将在HMI控制遥控遥调时调用 */
APP_API bool_t APP_setHmiSignalChangedFunc(APP_HMI_SIGNAL_CHANGE_FUNC func);

/* 弹出界面修改判断函数 */
typedef uint32_t(*APP_HMI_POPPAGE_MODIFIEDID_FUNC)(void);
/* 注册自定义弹出界面，界面将在界面空闲且发生变化时弹出 */
APP_API bool_t APP_regHmiPopPage(HMI_WIDGET* widget, APP_HMI_POPPAGE_MODIFIEDID_FUNC func);
/* 复归所有报告弹出界面，可在任意逻辑中调用 */
APP_API bool_t APP_resetHmiPopPages(void);
/* 在HMI上对某遥控遥调信号进行控制，可在HMI响应函数中动态调用，opts：1禁用密码 */
APP_API void APP_controlHmiSignal(uint32_t type, uint32_t index, uint32_t opts);
enum app_hmi_controlsignal_opts { APPHMI_CONTROLSIGNAL_OPT_NOPWD = 1 };

/* 快速密码验证回调函数，ret>0：密码验证通过，ret<0：取消操作，0==ret：密码验证失败 */
typedef void(*APP_HMI_PASSWORD_FUNC)(HMI_INPUTBOX* box, int32_t ret);
/* 快速验证密码，可在HMI响应函数中动态调用，type：0用户密码，1系统密码，retry重试次数 */
APP_API HMI_INPUTBOX* APP_verifyHmiPassword(HMI_WIDGET* widget, uint32_t type, uint32_t retry, APP_HMI_PASSWORD_FUNC func);
/* 修改密码，type：0用户密码，1系统密码 */
APP_API void APP_modifyHmiPassword(HMI_WIDGET* widget, uint32_t type);
/* 设置密码错误上限与惩罚措施，maxNum：错误次数上限（默认无），delaySec：达到上限后输入等待时间(最大24h） */
APP_API void APP_setHmiPasswordLimit(uint32_t maxNum, uint32_t delaySec, uint32_t opts);
enum app_hmi_passwordlimit_opts { APPHMI_PASSWORDLIMIT_OPT_RETURN = 1 };

/* HMI界面定时器回调 */
typedef void(*APP_HMI_TIMER_FUNC)(void);
/* 设置HMI界面定时器，必须在HMI启动之前设置 */
APP_API bool_t APP_setHmiTimer(uint32_t ms, APP_HMI_TIMER_FUNC func);

/* 启动HMI，将自动开启打开HMI通讯端口并开启HMI服务，level：HMI任务优先级（0最高，15最低） */
APP_API bool_t APP_startHmi(uint32_t level);

/* 设置配置版本信息，主要用于HMI显示 */
APP_API void APP_setConfigVersion(uint32_t ver, uint32_t crc, const char* typ);
/* 设置应用层软件版本信息，主要用于HMI显示 */
APP_API void APP_setSoftwareVersion(uint32_t ver, uint32_t crc, const char* typ);
/* 设置FPGA的自定义版本信息（覆盖系统实际版本），值若为0，表示该项不覆盖，可用于特殊场合固定版本 */
APP_API void APP_setFpgaVersion(uint32_t ver, uint32_t crc);
/* 设置HMI的自定义版本信息（覆盖系统实际版本），值若为0，表示该项不覆盖，可用于特殊场合固定版本 */
APP_API void APP_setHmiVersion(uint32_t ver, uint32_t crc);

/**
 * 通讯服务
 * 1）在初始化阶段配置，如果需要关联远程复归，请调用APP_setPowbusResetHook关联
 * 2）调用APP_startPowbus或APP_startPowbusClient启动服务
 * 3）运行过程若需要检查状态可使用APP_checkPowbus轮询检查
 */
/* 启动POWBUS内部通讯服务，默认服务端模式 */
APP_API bool_t APP_startPowbus(uint16_t port);
/* 启动POWBUS内部通讯服务，客户端模式 */
APP_API bool_t APP_startPowbusClient(const uint8_t* ipv4, uint16_t port);
/* 检查内部通讯状态，后台已经连接且工作正常返回TRUE，否则返回FALSE */
APP_API bool_t APP_checkPowbus(void);
/* HMI界面定时器回调 */
typedef void(*APP_POWBUS_RESET_CMD_FUNC)(void);
/* 设置内部通讯远程复归命令钩子函数（HMI复归需要调用全局按键钩子去捕捉复归键），必须在启动服务前调用 */
APP_API bool_t APP_setPowbusResetHook(APP_POWBUS_RESET_CMD_FUNC func);

/**
 * 录波HDR文件
 * 1）在系统初始化后，调用APP_createHdrFile初始化HDR相关配置
 * 2）在应用逻辑的录波启动前或启动中调用APP_openHdrFile生成hdr文件
 * 3）调用APP_addHdrXXX系列接口写入具体内容，实际内容请参考国网相关HDR规范
 * 4）写入完成及时调用APP_closeHdrFile提交修改
 */
/* 初始化时调用，创建录波HDR文件，受录波格式与资源限制，HDR文件长度受限，一般不能大于64k，可填0取默认值 */
APP_API bool_t APP_createHdrFile(uint32_t size);
/* 生成并打开一个新的HDR文件 */
APP_API bool_t APP_openHdrFile(void);
/* 关闭并提交HDR内容，并附加到将要或正在录波的记录上 */
APP_API bool_t APP_closeHdrFile(void);
/* 增加故障持续时间数据 */
APP_API bool_t APP_addHdrFaultKeepingTime(float ms);
/* 增加装置描述数据，一般包括厂站地址等，如果不写任何信息，后台转换程序会自动生成DeviceInfo节点 */
APP_API bool_t APP_addHdrDeviceInfo(const char* name, const char* val);
/* 增加启动信息数据，记录启动时间、启动原因，启动数值与定值值 */
APP_API bool_t APP_addHdrTrigInfo(const char* name, uint32_t secs, uint32_t nsec, const char* val, const char* set);
APP_API bool_t APP_addHdrTrigInfoF(const char* name, uint32_t secs, uint32_t nsec, float val, float set);
/* 增加动作事件数据，一般包括保护动作，重合闸等，不需要的字段可以填空 */
APP_API bool_t APP_addHdrTripInfo(const char* name, const char* phase, float ms, bool_t val);
/* 增加故障信息数据，一般指首次故障过程时的电压、相别等，不需要的字段可以填空，当非故障启动时可选 */
APP_API bool_t APP_addHdrFaultInfo(const char* name, const char* val, const char* unit);
APP_API bool_t APP_addHdrFaultInfoF(const char* name, float val, const char* unit);
/* 增加开关状态数据，一般指故障前开关量信息 */
APP_API bool_t APP_addHdrDigitalStatus(const char* name, bool_t val);
/* 增加变化事件数据，一般指故障过程中除保护动作事件外的其它变化事件 */
APP_API bool_t APP_addHdrDigitalEvent(const char* name, float ms, bool_t val);

/*
 * 配置相关
 */
/* 加载配置的选项：自动判断校验，文件带校验，文件不带校验，是否不加载UID以节省资源（默认加载） */
enum EAppConfigOpts { APPCFG_OPT_AUTOCHECK = 0, APPCFG_OPT_CHECK, APPCFG_OPT_NOCHECK, APPCFG_OPT_NOUID = 4 };
/* 加载指定配置，szFile文件路径，size文件预分配大小，mode参见EAppConfigMode */
APP_API bool_t APP_loadConfig(const char* szFile, uint32_t size, uint32_t opts);
/* 获取定值UID字符串，UID用于唯一标识命名，需结合配置文件使用，若不使用UID可不关心 */
APP_API const char* APP_getSettingUid(uint32_t type, uint32_t index);
/* 获取信号UID字符串，UID用于唯一标识命名，需结合配置文件使用，若不使用UID可不关心 */
APP_API const char* APP_getSignalUid(uint32_t type, uint32_t index);
/* 逻辑通道类型 */
enum EAppChannel { APP_CHANNEL_AI = 0, APP_CHANNEL_BI, APP_CHANNEL_MI, APP_CHANNEL_AO, APP_CHANNEL_BO, APP_CHANNEL_MO, APP_CHANNEL_MAX_TYPE };
/* 获取逻辑通道UID字符串，UID用于唯一标识命名，需结合配置文件使用，若不使用UID可不关心 */
APP_API const char* APP_getChannelUid(uint32_t type, uint32_t index);

/*
 * APP计算API扩展
 */
/* 初始化高精度基波指标计算 */
APP_API bool_t APP_initHighFund(void);
/* 通道高精度基波指标计算（频率、有效值、相角、向量），需要至少5周波数据，如果基波未加量或特征不明显可能无法计算基波指标，将返回FALSE */
APP_API bool_t APP_calcHighFund(uint32_t savIndex, uint32_t aiChan, float* freq, float* value, float* angle, COMPLEX* vec);

/*
 * COMM板通讯服务，特殊硬件支持
 */
/* 创建COMM接收包 */
APP_API int32_t APP_createRxCommBus(uint32_t cid, uint32_t aid, uint32_t num);
/* 创建COMM发送包 */
APP_API int32_t APP_createTxCommBus(uint32_t cid, uint32_t aid, uint32_t num);
/* 初始化COMM接收数据成员 */
APP_API bool_t APP_setRxCommBusEntry(uint32_t comm, uint32_t entry, uint32_t sigType, uint32_t sigIndex, uint32_t datType);
/* 初始化COMM发送数据成员 */
APP_API bool_t APP_setTxCommBusEntry(uint32_t comm, uint32_t entry, uint32_t sigType, uint32_t sigIndex, uint32_t datType);
/* 启动COMM板卡通讯服务 */
APP_API bool_t APP_startCommBus(void);
/* 查询COMM通讯是否配置 */
APP_API bool_t APP_hasCommBus(void);
/* 检查COMM板卡通讯状态，正常通讯返回1，无通讯返回0，异常错误返回-1 */
APP_API int32_t APP_checkCommBus(void);

/*
 * Modbus通讯封装
 */
/* 创建Modbus服务端 */
APP_API bool_t APP_createModbusCom(uint32_t port, const COM_CONFIG* cfg);
APP_API bool_t APP_createModbusTcp(uint32_t port, uint32_t num);
/* 初始化Modbus信号数目 */
APP_API bool_t APP_initModbusSignal(uint32_t num);
/* Modbus信号类型 */
enum APP_MODBUS_DTYPE {
	APP_MODBUS_DTYPE_COIL = 1, APP_MODBUS_DTYPE_DIN, APP_MODBUS_DTYPE_HREG, APP_MODBUS_DTYPE_IREG
};
/* Modbus信号选项 */
enum APP_MODBUS_SINGAL_OPTS {
	APP_MODBUS_SOPT_INT16 = 0, APP_MODBUS_SOPT_INT16LE, APP_MODBUS_SOPT_UINT16, APP_MODBUS_SOPT_UINT16LE,
	APP_MODBUS_SOPT_INT32, APP_MODBUS_SOPT_INT32LE, APP_MODBUS_SOPT_UINT32, APP_MODBUS_SOPT_UINT32LE, APP_MODBUS_SOPT_FLOAT, APP_MODBUS_SOPT_FLOATLE,
	APP_MODBUS_SOPTS_STYPE = 0x7f,
	APP_MODBUS_SOPT_WRITABLE = 0x80
};
/* 设置Modbus信号数据配置 */
APP_API bool_t APP_setModbusSignal(uint32_t sigTyp, uint32_t sigIdx, uint32_t addr, uint32_t opts);
/* 初始化Modbus公共地址，对于RTU是设备地址，TCP不支持 */
APP_API bool_t APP_setModbusCommonAddress(uint32_t addr);
/* 启动Modbus通讯服务 */
APP_API bool_t APP_startModbus(void);
/* 查询Modbus是否配置 */
APP_API bool_t APP_hasModbus(void);
/* 检查内部通讯状态，工作正常返回正常客户端数目，否则返回-1 */
APP_API int32_t APP_checkModbus(void);

/* 创建Modbus下行客户端，成功返回编号，失败返回负数 */
APP_API int32_t APP_createModbusClientCom(uint32_t port, const COM_CONFIG* cfg);
APP_API int32_t APP_createModbusClientTcp(const uint8_t* ipv4, uint16_t port);
/* 初始化Modbus客户端信号 */
APP_API bool_t APP_initModbusClientSignal(uint32_t index, uint32_t num);
/* 增加并设置Modbus客户端信号映射配置，其中addr高8位定义数据类型，低24位表示数据地址 */
APP_API bool_t APP_setModbusClientSignal(uint32_t index, uint32_t sigTyp, uint32_t sigIdx, uint32_t addr, uint32_t opts);
/* 初始化Modbus客户端公共地址，对于TCP是单元标识符，对于RTU是设备地址 */
APP_API bool_t APP_setModbusClientCommonAddress(uint32_t index, uint32_t addr);
/* 初始化Modbus客户端读取周期，0表示不周期读取，单位毫秒，默认3000ms */
APP_API bool_t APP_setModbusClientReadPeriod(uint32_t index, uint32_t msecs);
/* 初始化Modbus客户端写入周期，0表示不周期写入，单位毫秒，默认不周期写 */
APP_API bool_t APP_setModbusClientWritePeriod(uint32_t index, uint32_t msecs);
/* 启动所有Modbus通讯客户端 */
APP_API bool_t APP_startModbusClients(void);
/* 获取Modbus客户端数目 */
APP_API uint32_t APP_getModbusClientCount(void);
/* 检查Modbus客户端状态，正常通讯返回1，无通讯返回0，异常错误返回-1 */
APP_API int32_t APP_checkModbusClient(uint32_t index);

/*
 * IEC104通讯封装：目前支持作为服务端的从站与作为客户端的主站协议，其中服务端只支持一个实例，客户端可以多个
 */
/* IEC104数据类型（与对应ASDU类型保持一致） */
enum APP_IEC104_DTYPE {
	APP_IEC104_DTYPE_MSP = 1, APP_IEC104_DTYPE_MDP = 3, APP_IEC104_DTYPE_MMEN = 9, APP_IEC104_DTYPE_MMES = 11, APP_IEC104_DTYPE_MMEF = 13, APP_IEC104_DTYPE_MIT = 15,
	APP_IEC104_DTYPE_CSC = 45, APP_IEC104_DTYPE_CDC = 46, APP_IEC104_DTYPE_CSEN = 48, APP_IEC104_DTYPE_CSES = 49, APP_IEC104_DTYPE_CSEF = 50
};
/* 创建IEC104服务端 */
APP_API bool_t APP_createIec104(uint32_t port, uint32_t num);
/* 初始化函数，初始化IEC104信号 */
APP_API bool_t APP_initIec104Signal(uint32_t num);
/* 初始化函数，增加并设置IEC104信号映射配置，其中addr高8位定义数据类型，低24位表示数据地址 */
APP_API bool_t APP_setIec104Signal(uint32_t sigTyp, uint32_t sigIdx, uint32_t addr, uint32_t opts);
/* 初始化函数，设置IEC104信号的转换系数 */
APP_API bool_t APP_setIec104SignalFactor(uint32_t addr, float factor, int32_t offset);
/* 初始化函数，设置IEC104信号的控制类型，类型参考APP_SIGNAL_CTRLTYPE */
APP_API bool_t APP_setIec104SignalCtrlType(uint32_t addr, uint32_t type);
/* 初始化函数，初始化IEC104公共地址 */
APP_API bool_t APP_setIec104CommonAddress(uint32_t addr);
/* 启动IEC104通讯服务 */
APP_API bool_t APP_startIec104(void);
/* 查询IEC104是否配置 */
APP_API bool_t APP_hasIec104(void);
/* 检查IEC104服务状态，工作正常返回正常客户端数目，否则返回-1 */
APP_API int32_t APP_checkIec104(void);
/* 设置信号是否可被IEC104客户端主站修改（一般可用于整体的远方与就地控制切换），默认使能，运行中可更改 */
APP_API bool_t APP_setIec104SignalWritable(bool_t enabled, uint32_t opts);
/* 查询信号是否可被IEC104客户端主站修改 */
APP_API bool_t APP_isIec104SignalWritable(void);

/* 创建IEC104下行客户端，成功返回编号，失败返回负数 */
APP_API int32_t APP_createIec104Client(const uint8_t* ipv4, uint16_t port);
/* 初始化IEC104客户端信号 */
APP_API bool_t APP_initIec104ClientSignal(uint32_t index, uint32_t num);
/* 增加并设置IEC104客户端信号映射配置，其中addr高8位定义数据类型，低24位表示数据地址 */
APP_API bool_t APP_setIec104ClientSignal(uint32_t index, uint32_t sigTyp, uint32_t sigIdx, uint32_t addr, uint32_t opts);
/* 设置IEC104客户端信号的转换系数 */
APP_API bool_t APP_setIec104ClientSignalFactor(uint32_t index, uint32_t addr, float factor, int32_t offset);
/* 设置IEC104客户端信号的控制类型，类型参考APP_SIGNAL_CTRLTYPE */
APP_API bool_t APP_setIec104ClientSignalCtrlType(uint32_t index, uint32_t addr, uint32_t type);
/* 初始化IEC104客户端公共地址 */
APP_API bool_t APP_setIec104ClientCommonAddress(uint32_t index, uint32_t addr);
/* 初始化IEC104客户端总招周期，0表示不周期性总招，单位秒 */
APP_API bool_t APP_setIec104ClientCallPeriod(uint32_t index, uint32_t secs);
/* 初始化IEC104客户端累计量召唤周期，0表示不周期性召唤，单位秒 */
APP_API bool_t APP_setIec104ClientTotalPeriod(uint32_t index, uint32_t secs);
/* 初始化IEC104客户端对时同步周期，0表示不对时，单位秒 */
APP_API bool_t APP_setIec104ClientSyncPeriod(uint32_t index, uint32_t secs);
/* 启动所有IEC104通讯客户端 */
APP_API bool_t APP_startIec104Clients(void);
/* 获取IEC104客户端数目 */
APP_API uint32_t APP_getIec104ClientCount(void);
/* 检查IEC104客户端状态，连接正常返回1，无连接返回0，异常错误返回-1 */
APP_API int32_t APP_checkIec104Client(uint32_t index);

/*
 * MMS服务
 */
/* 启动MMS服务 */
APP_API bool_t APP_startMms(void);
/* 设置信号是否可被MMS客户端主站修改（一般可用于整体的远方与就地控制切换），默认使能，运行中可更改 */
APP_API bool_t APP_setMmsSignalWritable(bool_t enabled, uint32_t opts);
/* 设置定值是否可被MMS客户端主站修改（一般可用于整体的远方与就地控制切换），默认使能，运行中可更改 */
APP_API bool_t APP_setMmsSettingWritable(bool_t enabled, uint32_t opts);
/* 查询信号是否可被MMS客户端主站修改 */
APP_API bool_t APP_isMmsSignalWritable(void);
/* 查询定值是否可被MMS客户端主站修改 */
APP_API bool_t APP_isMmsSettingWritable(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _XH_APP_H_ */

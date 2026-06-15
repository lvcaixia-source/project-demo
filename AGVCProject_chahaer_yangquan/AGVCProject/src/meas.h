/**
 * 本示例代码演示使用高精度基波算法和公共基波运算机制计算电压电流对象基波的基本指标
 * - 其中高精度基波算法可以变频适应45~55Hz的波形变化，并精准计算频率、有效值与相角，但此算法较慢，需要5周波数据缓存
 * - 公共基波运算使用平台公共运算字典机制，可以快速实时获取波形基波量，其中频率使用快速算法，精度略差
 * - 高精度基波算法在波形异常找不到主频主瓣分量时，可能会返回失败，这时候会退化为公共基波运算
 *
 * 20240321 hxc 1.0.2 增加主频率三相取中算法，增加频率平均校正支持
 * 20240325 hxc 1.0.3 增加对外频率算法切换
 * 20240330 hxc 1.0.4 增加多重计算、凑整与消抖等支持
 * 20240330 hxc 1.0.5 比对模式与幅值关联优化
 */
#ifndef USER_MEAS_H
#define USER_MEAS_H

#include "system.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* 程序选项 */
#define MEAS_FREQ_COMPMODE		1	/* 频率比对模式，1开启比对模式 */
#define MEAS_FREQ_TOTALMODE		1	/* 总频率计算模式，0加权平均，1三相取中 */
#define MEAS_FREQ_ROUNDMODE		1	/* 频率凑整模式，1开启凑整处理 */
#define MEAS_FREQ_DEBOUNMODE	1	/* 频率消抖模式，1开启消抖处理 */
#define MEAS_FREQ_AVGADJPTS		64	/* 频率平均值校正点数，>1表示支持校正，此校正功能默认关闭，可通过接口动态启用，仅用于精度严苛的测试场合 */

/* 线路测量值，计算后的指标存于此处 */
typedef struct LineMeas
{
	float F;				//总频率
	float Ua, Ub, Uc;		//相电压
	float Ia, Ib, Ic;		//相电流
	float Aua, Aub, Auc;	//电压相角
	float Aia, Aib, Aic;	//电流相角
	float Fua, Fub, Fuc;	//电压频率
	float Sa, Pa, Qa, Cosa;	//A相功率
	float Sb, Pb, Qb, Cosb;	//B相功率
	float Sc, Pc, Qc, Cosc;	//C相功率
	float S, P, Q, Cos;		//总功率
	float Uab, Ubc, Uca;	//线电压
	float U1, U2, U0;		//电压序分量
	float I1, I2, I0;		//电流序分量
} LINE_MEAS;

/* 线路配置 */
typedef struct LineInfo {
	uint32_t Ua, Ub, Uc;
	uint32_t Ia, Ib, Ic;
#if 0 != MEAS_FREQ_COMPMODE
	uint32_t freqCmpIdx;
	int freqCmpCnt[3];
	float freqCmpUxs[3][8];
	float freqCmpDat[3][8];
#endif
#if 0 != MEAS_FREQ_DEBOUNMODE
	float freqDebDat[3][8];
#endif
#if MEAS_FREQ_AVGADJPTS > 1
	uint32_t freqAdjIdx;
	uint32_t freqAdjNum;
	float freqAdjDat[3][MEAS_FREQ_AVGADJPTS];
#endif
} LINE_INFO;

/* 初始化线路运算，在创建RTCC时调用 */
void initRtccLineMeas(RTCC_HANDLE rtcc, LINE_INFO* info);
/* 周期线路运算，建议在RTCC中计算，计算频度按照装置性能调整，一般建议每周波计算一次即可 */
void calcRtccLineMeas(RTCC_HANDLE rtcc, LINE_INFO* info, LINE_MEAS* meas);

/* 频率可选算法 */
enum EMeasFreqMode { MEAS_FREQMODE_HIGH = 0, MEAS_FREQMODE_FAST };
/* 设置频率计算模式，默认高精度模式 */
bool_t setMeasFreqMode(int mode);
/* 查询频率计算模式 */
int getMeasFreqMode(void);

/* 设置频率凑整精度，单位0.001Hz，默认不凑整 */
bool_t setMeasFreqRound(int mhz);
/* 查询频率凑整精度 */
int getMeasFreqRound(void);

/* 设置频率消抖模式，默认不消抖 */
bool_t setMeasFreqDeboun(int mode);
/* 查询频率消抖模式 */
int getMeasFreqDeboun(void);

/* 设置频率重复计算次数 */
bool_t setMeasFreqCalcTimes(uint32_t times);
/* 查询频率重复计算次数 */
uint32_t getMeasFreqCalcTimes(void);

/* 设置频率平均校正，参数为要平均点数，不能超过MEAS_FREQ_FAVGADJ宏，大于1将启用频率平均校正 */
bool_t setMeasFreqAvgAdjustPts(uint32_t num);
/* 获取频率平均校正点数，大于1表示已经启用 */
uint32_t getMeasFreqAvgAdjustPts(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* USER_MEAS_H */

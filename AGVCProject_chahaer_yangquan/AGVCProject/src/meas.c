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
#include "meas.h"
#include "app.h"

static int gMeasFreqMode = 0;
static uint32_t gMeasCalcTimes = 0;
static uint32_t gMeasCalcSmpCnt = 0;

static uint32_t gCalcMeasWavePts = 80;

#if 0 != MEAS_FREQ_ROUNDMODE
static int gMeasFreqRound = 0;
#define FREQ_ROUND_ADJ(a, b) do {\
	if((a) > 45 && (a) < 55) {\
		int iv = (int)((a) * 10000 + 0.5f);\
		(a) = (((iv + (b)/2) / (b)) * (b)) / 10000.0f;\
	}\
} while(0)
#endif

#if 0 != MEAS_FREQ_DEBOUNMODE
static int gMeasFreqDeboun = 0;
static float debounFreq(float* dat, float val, int dmhz)
{
	const float prec = dmhz * 0.0001f;
	float ret = val;
	float ct1 = val - dat[1];
	float ct2 = val - dat[2];
	if(ct1 > -prec && ct1 < prec && ct2 > -prec && ct2 < prec)
	{
		dat[0] = val;
	}
	else
	{
		float ct3;
		ct2 = dat[1] - dat[2];
		ct3 = ct1 - ct2;
		if(ct1 <= -prec && ct2 <= -prec && ct3 > -prec && ct3 < prec)
		{
			dat[0] = val;
		}
		else if(ct1 >= prec && ct2 >= prec && ct3 > -prec && ct3 < prec)
		{
			dat[0] = val;
		}
		else
		{
			ret = dat[0];
		}
	}
	dat[2] = dat[1];
	dat[1] = val;
	return ret;
}
#endif

#if MEAS_FREQ_AVGADJPTS > 1
static uint32_t gMeasFreqFAvgAdjNum = 0;
#endif

#if 0 != MEAS_FREQ_COMPMODE
#define FREQ_COMPARE_NUM 8
#define FREQ_COMPARE_MSK (FREQ_COMPARE_NUM - 1)
#define FREQ_CMP_VAL(_pos, _dat, _idx) ((_dat)[((_pos) - (_idx)) & FREQ_COMPARE_MSK])
static bool_t equalFreqValue(float val1, float val2, float prec)
{
	float val = val1 - val2;
	return val < prec && val > -prec;
}
static float compareFreq(uint32_t pos, const float* dat, float frq)
{
	float ret = frq;
	if(!equalFreqValue(frq, FREQ_CMP_VAL(pos, dat, 0), 0.005f))
	{
		if(equalFreqValue(FREQ_CMP_VAL(pos, dat, 0), FREQ_CMP_VAL(pos, dat, 1), 0.002f) ||
			equalFreqValue(FREQ_CMP_VAL(pos, dat, 0), FREQ_CMP_VAL(pos, dat, 2), 0.002f) ||
			equalFreqValue(FREQ_CMP_VAL(pos, dat, 0), FREQ_CMP_VAL(pos, dat, 3), 0.002f) ||
			equalFreqValue(FREQ_CMP_VAL(pos, dat, 0), FREQ_CMP_VAL(pos, dat, 4), 0.002f))
		{
			ret = FREQ_CMP_VAL(pos, dat, 0);
		}
		else if(equalFreqValue(FREQ_CMP_VAL(pos, dat, 1), FREQ_CMP_VAL(pos, dat, 2), 0.002f) ||
			equalFreqValue(FREQ_CMP_VAL(pos, dat, 1), FREQ_CMP_VAL(pos, dat, 3), 0.002f) ||
			equalFreqValue(FREQ_CMP_VAL(pos, dat, 1), FREQ_CMP_VAL(pos, dat, 4), 0.002f))
		{
			ret = FREQ_CMP_VAL(pos, dat, 1);
		}
		else if(equalFreqValue(FREQ_CMP_VAL(pos, dat, 2), FREQ_CMP_VAL(pos, dat, 3), 0.002f) ||
			equalFreqValue(FREQ_CMP_VAL(pos, dat, 2), FREQ_CMP_VAL(pos, dat, 4), 0.002f))
		{
			ret = FREQ_CMP_VAL(pos, dat, 2);
		}
		else if(equalFreqValue(FREQ_CMP_VAL(pos, dat, 3), FREQ_CMP_VAL(pos, dat, 4), 0.002f))
		{
			ret = FREQ_CMP_VAL(pos, dat, 3);
		}
	}
	return ret;
}
static float calcRtccChanValue(RTCC_HANDLE rtcc, uint32_t chan)
{
	uint32_t i;
	const uint32_t pts = gCalcMeasWavePts;
	const AI_VALUE* dat = SYS_getRtccAIData(rtcc, chan, pts);
	AI_VALUE fmax = dat[0];
	AI_VALUE fmin = dat[0];
	for(i = 1; i < pts; ++i)
	{
		AI_VALUE fval = dat[i];
		fmax = fmax < fval ? fval : fmax;
		fmin = fmin > fval ? fval : fmin;
	}
	fmax = fmax < 0 ? -fmax : fmax;
	fmin = fmin < 0 ? -fmin : fmin;
	return (float)(fmax + fmin) / 2;
}
#endif /* MEAS_FREQ_COMPMODE */

#if MEAS_FREQ_AVGADJPTS > 1
static float calcFreqAvg(const float* dat, uint32_t num)
{
	uint32_t i;
	float fval = 0;
	for(i = 0; i < num; ++i)
	{
		fval += dat[i];
	}
	return num > 0 ? fval / num : 0;
}
#endif /* MEAS_FREQ_AVGADJPTS */

static float calcRtccChanFreq(RTCC_HANDLE rtcc, uint32_t chan)
{
	uint32_t i;
	float fval, fsum, fmax, fmin;
	const uint32_t pts = gCalcMeasWavePts * 2;
	const uint32_t stp = gCalcMeasWavePts < 32 ? 1 : gCalcMeasWavePts / (8 * 4);
	const AI_VALUE* dat = SYS_getRtccAIData(rtcc, chan, pts + stp * 6);
	fval = SYS_calcAIsFreq(dat, pts, gCalcMeasWavePts, 10000);
	fmax = fval;
	fmin = fval;
	fsum = fval;
	for(i = 1; i < 6; ++i)
	{
		dat += stp;
		fval = SYS_calcAIsFreq(dat, pts, gCalcMeasWavePts, 10000);
		fmax = fmax < fval ? fval : fmax;
		fmin = fmin > fval ? fval : fmin;
		fsum += fval;
	}
	return (fsum - fmax - fmin) / 4.0f;
}
static float calcRtccChanHighFreq(RTCC_HANDLE rtcc, uint32_t chan, uint32_t times, float freq)
{
	int i;
	const int num = times;
	const uint32_t idx = SYS_getRtccSampleCnt(rtcc);
	const uint32_t pts = gCalcMeasWavePts / num;
	float fsum = freq;
	float fmax = freq;
	float fmin = freq;
	for(i = 1; i < num; ++i)
	{
		float fval = 0;
		APP_calcHighFund(idx - i * pts, chan, &fval, NULL, NULL, NULL);
		fsum += fval;
		fmax = fmax < fval ? fval : fmax;
		fmin = fmin > fval ? fval : fmin;
	}
	return (fsum - fmax - fmin) / (num - 2);
}

void initRtccLineMeas(RTCC_HANDLE rtcc, LINE_INFO* info)
{
	APP_initHighFund();
	SYS_regRtccAICalc(rtcc, info->Ia, CALC_AI_FUND);
	SYS_regRtccAICalc(rtcc, info->Ib, CALC_AI_FUND);
	SYS_regRtccAICalc(rtcc, info->Ic, CALC_AI_FUND);
	SYS_regRtccAICalc(rtcc, info->Ua, CALC_AI_FUND);
	SYS_regRtccAICalc(rtcc, info->Ub, CALC_AI_FUND);
	SYS_regRtccAICalc(rtcc, info->Uc, CALC_AI_FUND);
	gCalcMeasWavePts = SYS_getSampleRate() / 50;
}
#define FORMAT_ANGLE(a) do { if((a) > 180) (a) -= 360; else if((a) < -180) (a) += 360; } while(0)
void calcRtccLineMeas(RTCC_HANDLE rtcc, LINE_INFO* info, LINE_MEAS* meas)
{
	int h;
	float f;
	float fa, fb, fc;
	COMPLEX ua, ub, uc;
	COMPLEX ia, ib, ic;
	//高精度计算
	h = 0;
	fa = 0;
	fb = 0;
	fc = 0;
	if(MEAS_FREQMODE_FAST != gMeasFreqMode)
	{
		//仅第一组电压支持多次频率计算
		const uint32_t times = gMeasCalcSmpCnt != SYS_getRtccSampleCnt(rtcc) ? gMeasCalcTimes : 0;
		gMeasCalcSmpCnt = SYS_getRtccSampleCnt(rtcc);
		h = 1;
		if(!APP_calcHighFund(SYS_getRtccSampleCnt(rtcc), info->Ua, &fa, NULL, NULL, &ua))
		{
			h = 0;
		}
		else if(times > 1)
		{
			fa = calcRtccChanHighFreq(rtcc, info->Ua, times, fa);
		}
		if(!APP_calcHighFund(SYS_getRtccSampleCnt(rtcc), info->Ub, &fb, NULL, NULL, &ub))
		{
			h = 0;
		}
		else if(times > 1)
		{
			fb = calcRtccChanHighFreq(rtcc, info->Ub, times, fb);
		}
		if(!APP_calcHighFund(SYS_getRtccSampleCnt(rtcc), info->Uc, &fc, NULL, NULL, &uc))
		{
			h = 0;
		}
		else if(times > 1)
		{
			fc = calcRtccChanHighFreq(rtcc, info->Uc, times, fc);
		}
		if( !APP_calcHighFund(SYS_getRtccSampleCnt(rtcc), info->Ia, NULL, NULL, NULL, &ia) ||
			!APP_calcHighFund(SYS_getRtccSampleCnt(rtcc), info->Ib, NULL, NULL, NULL, &ib) ||
			!APP_calcHighFund(SYS_getRtccSampleCnt(rtcc), info->Ic, NULL, NULL, NULL, &ic) )
		{
			h = 0;
		}
	}
	//快速频率辅助
#if 0 != MEAS_FREQ_COMPMODE
	{
		const float limit = 600;
		float qa = calcRtccChanFreq(rtcc, info->Ua);
		float qb = calcRtccChanFreq(rtcc, info->Ub);
		float qc = calcRtccChanFreq(rtcc, info->Uc);
		FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpDat[0], 0) = qa;
		FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpDat[1], 0) = qb;
		FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpDat[2], 0) = qc;
		FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[0], 0) = calcRtccChanValue(rtcc, info->Ua);
		FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[1], 0) = calcRtccChanValue(rtcc, info->Ub);
		FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[2], 0) = calcRtccChanValue(rtcc, info->Uc);
		f = FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[0], 0) - FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[0], 1);
		if(f < -limit || f > limit)
		{
			info->freqCmpCnt[0] = 4;
		}
		if( FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[0], 0) < 200 || 
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[0], 1) < 200 ||
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[0], 2) < 200 ||
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[0], 3) < 200 ||
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[0], 4) < 200)
		{
			qa = 0;
		}
		else if(fa > 40 && fa < 60)
		{
			qa = info->freqCmpCnt[0] <= 0 || equalFreqValue(fa, meas->Fua, 0.005f) ? fa : compareFreq(info->freqCmpIdx, info->freqCmpDat[0], fa);
		}
		if(info->freqCmpCnt[0] > 0)
		{
			info->freqCmpCnt[0]--;
		}

		f = FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[1], 0) - FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[1], 1);
		if(f < -limit || f > limit)
		{
			info->freqCmpCnt[1] = 4;
		}
		if( FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[1], 0) < 200 ||
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[1], 1) < 200 ||
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[1], 2) < 200 ||
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[1], 3) < 200 ||
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[1], 4) < 200)
		{
			qb = 0;
		}
		else if(fb > 40 && fb < 60)
		{
			qb = info->freqCmpCnt[1] <= 0 || equalFreqValue(fb, meas->Fub, 0.005f) ? fb : compareFreq(info->freqCmpIdx, info->freqCmpDat[1], fb);
		}
		if(info->freqCmpCnt[1] > 0)
		{
			info->freqCmpCnt[1]--;
		}
		f = FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[2], 0) - FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[2], 1);
		if(f < -limit || f > limit)
		{
			info->freqCmpCnt[2] = 4;
		}
		if( FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[2], 0) < 200 ||
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[2], 1) < 200 ||
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[2], 2) < 200 ||
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[2], 3) < 200 ||
			FREQ_CMP_VAL(info->freqCmpIdx, info->freqCmpUxs[2], 4) < 200)
		{
			qc = 0;
		}
		else if(fc > 40 && fc < 60)
		{
			qc = info->freqCmpCnt[2] <= 0 || equalFreqValue(fc, meas->Fuc, 0.005f) ? fc : compareFreq(info->freqCmpIdx, info->freqCmpDat[2], fc);
		}
		if(info->freqCmpCnt[2] > 0)
		{
			info->freqCmpCnt[2]--;
		}
		fa = qa;
		fb = qb;
		fc = qc;
		info->freqCmpIdx++;
	}
#else
	//快速频率计算
	if(fa < 40 || fa > 60)
	{
		fa = calcRtccChanFreq(rtcc, info->Ua);
	}
	if(fb < 40 || fb > 60)
	{
		fb = calcRtccChanFreq(rtcc, info->Ub);
	}
	if(fc < 40 || fc > 60)
	{
		fc = calcRtccChanFreq(rtcc, info->Uc);
	}
#endif /* MEAS_FREQ_COMPMODE */

#if MEAS_FREQ_AVGADJPTS > 1
	//频率平均校正
	{
		uint32_t num = gMeasFreqFAvgAdjNum;
		num = num < MEAS_FREQ_AVGADJPTS ? num : MEAS_FREQ_AVGADJPTS;
		if(num > 1)
		{
			uint32_t idx = info->freqAdjIdx % num;
			info->freqAdjIdx++;
			info->freqAdjDat[0][idx] = fa;
			info->freqAdjDat[1][idx] = fb;
			info->freqAdjDat[2][idx] = fc;
			info->freqAdjNum = info->freqAdjNum < num ? info->freqAdjNum + 1 : num;
			fa = calcFreqAvg(info->freqAdjDat[0], info->freqAdjNum);
			fb = calcFreqAvg(info->freqAdjDat[1], info->freqAdjNum);
			fc = calcFreqAvg(info->freqAdjDat[2], info->freqAdjNum);
		}
	}
#endif //MEAS_FREQ_AVGADJPTS

#if 0 != MEAS_FREQ_ROUNDMODE
	//凑整消抖
	if(gMeasFreqRound > 0)
	{
		const int base = gMeasFreqRound * 10;
		FREQ_ROUND_ADJ(fa, base);
		FREQ_ROUND_ADJ(fb, base);
		FREQ_ROUND_ADJ(fc, base);
	}
#endif /* MEAS_FREQ_ROUNDMODE */

#if 0 != MEAS_FREQ_DEBOUNMODE
	if(gMeasFreqDeboun > 0)
	{
		const int dmhz = gMeasFreqDeboun;
		fa = debounFreq(info->freqDebDat[0], fa, dmhz);
		fb = debounFreq(info->freqDebDat[1], fb, dmhz);
		fc = debounFreq(info->freqDebDat[2], fc, dmhz);
	}
#endif
	
	//频率
	meas->Fua = fa;
	meas->Fub = fb;
	meas->Fuc = fc;

	//基波
	if(0 == h)
	{
		ia.real = SYS_getRtccAIDict(rtcc, info->Ia, DICT_FUND_REAL);
		ia.imag = SYS_getRtccAIDict(rtcc, info->Ia, DICT_FUND_IMAG);
	}
	f = SYS_getAIFactor(info->Ia);
	ia.real *= f;
	ia.imag *= f;
	if(0 == h)
	{
		ib.real = SYS_getRtccAIDict(rtcc, info->Ib, DICT_FUND_REAL);
		ib.imag = SYS_getRtccAIDict(rtcc, info->Ib, DICT_FUND_IMAG);
	}
	f = SYS_getAIFactor(info->Ib);
	ib.real *= f;
	ib.imag *= f;
	if(0 == h)
	{
		ic.real = SYS_getRtccAIDict(rtcc, info->Ic, DICT_FUND_REAL);
		ic.imag = SYS_getRtccAIDict(rtcc, info->Ic, DICT_FUND_IMAG);
	}
	f = SYS_getAIFactor(info->Ic);
	ic.real *= f;
	ic.imag *= f;

	if(0 == h)
	{
		ua.real = SYS_getRtccAIDict(rtcc, info->Ua, DICT_FUND_REAL);
		ua.imag = SYS_getRtccAIDict(rtcc, info->Ua, DICT_FUND_IMAG);
	}
	f = SYS_getAIFactor(info->Ua);
	ua.real *= f;
	ua.imag *= f;
	if(0 == h)
	{
		ub.real = SYS_getRtccAIDict(rtcc, info->Ub, DICT_FUND_REAL);
		ub.imag = SYS_getRtccAIDict(rtcc, info->Ub, DICT_FUND_IMAG);
	}
	f = SYS_getAIFactor(info->Ub);
	ub.real *= f;
	ub.imag *= f;
	if(0 == h)
	{
		uc.real = SYS_getRtccAIDict(rtcc, info->Uc, DICT_FUND_REAL);
		uc.imag = SYS_getRtccAIDict(rtcc, info->Uc, DICT_FUND_IMAG);
	}
	f = SYS_getAIFactor(info->Uc);
	uc.real *= f;
	uc.imag *= f;

	//相电压电流
	meas->Ua = SYS_sqrtAB(ua.real, ua.imag) * (1 / SQRT2);
	meas->Ub = SYS_sqrtAB(ub.real, ub.imag) * (1 / SQRT2);
	meas->Uc = SYS_sqrtAB(uc.real, uc.imag) * (1 / SQRT2);
	meas->Ia = SYS_sqrtAB(ia.real, ia.imag) * (1 / SQRT2);
	meas->Ib = SYS_sqrtAB(ib.real, ib.imag) * (1 / SQRT2);
	meas->Ic = SYS_sqrtAB(ic.real, ic.imag) * (1 / SQRT2);
	//功率
	meas->Sa = meas->Ua * meas->Ia;
	meas->Pa = SYS_calcComplexP(&ua, &ia);
	meas->Qa = SYS_calcComplexQ(&ua, &ia);
	meas->Cosa = meas->Sa > 0.000001f ? meas->Pa / meas->Sa : 0;
	meas->Sb = meas->Ub * meas->Ib;
	meas->Pb = SYS_calcComplexP(&ub, &ib);
	meas->Qb = SYS_calcComplexQ(&ub, &ib);
	meas->Cosb = meas->Sb > 0.000001f ? meas->Pb / meas->Sb : 0;
	meas->Sc = meas->Uc * meas->Ic;
	meas->Pc = SYS_calcComplexP(&uc, &ic);
	meas->Qc = SYS_calcComplexQ(&uc, &ic);
	meas->Cosc = meas->Sc > 0.000001f ? meas->Pc / meas->Sc : 0;
	meas->S = meas->Sa + meas->Sb + meas->Sc;
	meas->P = meas->Pa + meas->Pb + meas->Pc;
	meas->Q = meas->Qa + meas->Qb + meas->Qc;
	meas->Cos = meas->S > 0.000001f ? meas->P / meas->S : 0;
	//序分量
	meas->U1 = SYS_calcComplexSeq1(&ua, &ub, &uc);
	meas->U2 = SYS_calcComplexSeq2(&ua, &ub, &uc);
	meas->U0 = SYS_calcComplexSeq0(&ua, &ub, &uc);
	meas->I1 = SYS_calcComplexSeq1(&ia, &ib, &ic);
	meas->I2 = SYS_calcComplexSeq2(&ia, &ib, &ic);
	meas->I0 = SYS_calcComplexSeq0(&ia, &ib, &ic);
	//相角
	meas->Aua = SYS_atan2(ua.imag, ua.real) * (180 / PI);
	meas->Aub = SYS_atan2(ub.imag, ub.real) * (180 / PI);
	meas->Auc = SYS_atan2(uc.imag, uc.real) * (180 / PI);
	meas->Aia = SYS_atan2(ia.imag, ia.real) * (180 / PI);
	meas->Aib = SYS_atan2(ib.imag, ib.real) * (180 / PI);
	meas->Aic = SYS_atan2(ic.imag, ic.real) * (180 / PI);
	meas->Aub -= meas->Aua;
	FORMAT_ANGLE(meas->Aub);
	meas->Auc -= meas->Aua;
	FORMAT_ANGLE(meas->Auc);
	meas->Aia -= meas->Aua;
	FORMAT_ANGLE(meas->Aia);
	meas->Aib -= meas->Aua;
	FORMAT_ANGLE(meas->Aib);
	meas->Aic -= meas->Aua;
	FORMAT_ANGLE(meas->Aic);
	meas->Aua = 0;
	//线电压
	SYS_calcComplexDif(&ua, &ub, &ia);
	SYS_calcComplexDif(&ub, &uc, &ib);
	SYS_calcComplexDif(&uc, &ua, &ic);
	meas->Uab = SYS_sqrtAB(ia.real, ia.imag) * (1 / SQRT2);
	meas->Ubc = SYS_sqrtAB(ib.real, ib.imag) * (1 / SQRT2);
	meas->Uca = SYS_sqrtAB(ic.real, ic.imag) * (1 / SQRT2);
	//总频率
#if (0 == MEAS_FREQ_TOTALMODE)
	//幅值加权平均
	f = meas->Ua + meas->Ub + meas->Uc;
	meas->F = f > 0.000001f ? (meas->Ua * meas->Fua + meas->Ub * meas->Fub + meas->Uc * meas->Fuc) / f : 0;
#else
	//三相中值
	{
		float fmax;
		float fmin;
		fmax = meas->Fua;
		fmax = fmax < meas->Fub ? meas->Fub : fmax;
		fmax = fmax < meas->Fuc ? meas->Fuc : fmax;
		fmin = meas->Fua;
		fmin = fmin > meas->Fub ? meas->Fub : fmin;
		fmin = fmin > meas->Fuc ? meas->Fuc : fmin;
		meas->F = meas->Fua + meas->Fub + meas->Fuc - fmax - fmin;
		meas->F = meas->F > 0 ? meas->F : fmax;
	}
#endif
}

bool_t setMeasFreqMode(int mode)
{
	gMeasFreqMode = mode;
	return TRUE;
}
int getMeasFreqMode(void)
{
	return gMeasFreqMode;
}

bool_t setMeasFreqRound(int mhz)
{
#if 0 != MEAS_FREQ_ROUNDMODE
	gMeasFreqRound = mhz;
	return TRUE;
#else
	return FALSE;
#endif
}
int getMeasFreqRound(void)
{
#if 0 != MEAS_FREQ_ROUNDMODE
	return gMeasFreqRound;
#else
	return 0;
#endif
}

bool_t setMeasFreqDeboun(int mode)
{
#if 0 != MEAS_FREQ_DEBOUNMODE
	gMeasFreqDeboun = mode;
	return TRUE;
#else
	return FALSE;
#endif
}
int getMeasFreqDeboun(void)
{
#if 0 != MEAS_FREQ_DEBOUNMODE
	return gMeasFreqDeboun;
#else
	return 0;
#endif
}

bool_t setMeasFreqCalcTimes(uint32_t times)
{
	bool_t ret = FALSE;
	if(times < gCalcMeasWavePts)
	{
		gMeasCalcTimes = times;
		ret = TRUE;
	}
	return ret;
}
uint32_t getMeasFreqCalcTimes(void)
{
	return gMeasCalcTimes;
}

bool_t setMeasFreqAvgAdjustPts(uint32_t num)
{
	bool_t ret = FALSE;
#if MEAS_FREQ_AVGADJPTS > 1
	if(num <= MEAS_FREQ_AVGADJPTS)
	{
		gMeasFreqFAvgAdjNum = num;
		ret = TRUE;
	}
#endif
	return ret;
}
uint32_t getMeasFreqAvgAdjustPts(void)
{
#if MEAS_FREQ_AVGADJPTS > 1
	return gMeasFreqFAvgAdjNum;
#else
	return 0;
#endif
}

#include "freq.h"
#include "meas.h"

//快速频率算法，6次平均
float calcFastFreq(RTCC_HANDLE rtcc, uint32_t chn)
{
	uint32_t i;
	uint32_t n;
	float fmax, fmin;
	const uint32_t wav = SYS_getSampleRate() / 50;
	const AI_VALUE* dat = SYS_getRtccAIData(rtcc, chn, wav * 2 + wav / 4);
	float frq = SYS_calcAIsFreq(dat, wav * 2, wav, 30000);
	fmax = frq;
	fmin = frq;
	n = wav / 8;
	n = n > 0 ? n : 1;
	n = n < 6 ? n : 6;
	for(i = 1; i < n; ++i)
	{
		float val = SYS_calcAIsFreq(dat + i * 2, wav * 2, wav, 30000);
		frq += val;
		if(fmax < val)
		{
			fmax = val;
		}
		if(fmin > val)
		{
			fmin = val;
		}
	}
	frq = (frq - fmax - fmin) / (n - 2);
	return frq;
}
#define FREQ_RATE_AT(i) (data->freqs[(i) & (FREQ_RATE_DATNUM - 1)])
//20ms一次，计算频率变化率
float calcFreqRate(FREQ_RATE* data, float freq, uint32_t pts)
{
	float rate = 0;
	uint32_t index = data->index;
	FREQ_RATE_AT(index) = freq;
	data->index++;
	if(0 == data->flag && data->index >= pts + 3)
	{
		data->flag = 1;
	}
	if(0 != data->flag)
	{
		float f0 = (FREQ_RATE_AT(index - pts) + FREQ_RATE_AT(index - pts - 1) + FREQ_RATE_AT(index - pts - 2)) / 3;
		float f1 = (FREQ_RATE_AT(index - 0) + FREQ_RATE_AT(index - 1) + FREQ_RATE_AT(index - 2)) / 3;
		rate = (f1 - f0) / (pts * 0.02f);
	}
	return rate;
}
void testFreqRate(RTCC_HANDLE rtcc, uint32_t pts, float freq, bool_t rec)
{
	static FREQ_RATE data = { 0 };
	static float lastRate = 0;
	float rate = calcFreqRate(&data, freq, pts);
	//float val = rate - lastRate;
	//if(val > TEST_FREQ_RATE_LIMIT || val < -TEST_FREQ_RATE_LIMIT)
	{
		SYS_DATE dt;
		lastRate = rate;
		SYS_time2Date(SYS_getRtccSeconds(rtcc), &dt);
		SYS_printf("%02d:%02d:%02d.%03d Rate=%gHz/s\n", dt.hour, dt.minute, dt.second, SYS_getRtccNanoSeconds(rtcc) / 1000000u, rate);
		if(rec)
		{
			SYS_triggerRtccRecord(rtcc, 0, 0, 0);
		}
	}
}
//频率测试
void testFreqChange(RTCC_HANDLE rtcc, uint32_t bichn, float freq1, float freq2, bool_t rec)
{
	{
		static int lastBi = 0;
		int val = SYS_getRtccBIValue(rtcc, 0);
		if(val != lastBi)
		{
			SYS_DATE dt;
			lastBi = val;
			SYS_time2Date(SYS_getRtccSeconds(rtcc), &dt);
			SYS_printf("%02d:%02d:%02d.%03d BI[0]=%d\n", dt.hour, dt.minute, dt.second, SYS_getRtccNanoSeconds(rtcc) / 1000000u, val);
			if(rec)
			{
				SYS_triggerRtccRecord(rtcc, 0, 0, 0);
			}
		}
	}
	{
		static float lastFreq = 50;
		float frq = freq1;
		float val = frq - lastFreq;
		if(val > TEST_FREQ_CHANGE_LIMIT || val < -TEST_FREQ_CHANGE_LIMIT)
		{
			SYS_DATE dt;
			lastFreq = frq;
			SYS_time2Date(SYS_getRtccSeconds(rtcc), &dt);
			SYS_printf("%02d:%02d:%02d.%03d Freq1=%g\n", dt.hour, dt.minute, dt.second, SYS_getRtccNanoSeconds(rtcc) / 1000000u, frq);
			if(rec)
			{
				SYS_triggerRtccRecord(rtcc, 0, 0, 0);
			}
		}
	}
	{
		static float lastFreq = 50;
		float frq = freq2;
		float val = frq - lastFreq;
		if(val > TEST_FREQ_CHANGE_LIMIT || val < -TEST_FREQ_CHANGE_LIMIT)
		{
			SYS_DATE dt;
			lastFreq = frq;
			SYS_time2Date(SYS_getRtccSeconds(rtcc), &dt);
			SYS_printf("%02d:%02d:%02d.%03d Freq2=%g\n", dt.hour, dt.minute, dt.second, SYS_getRtccNanoSeconds(rtcc) / 1000000u, frq);
			if(rec)
			{
				SYS_triggerRtccRecord(rtcc, 0, 0, 0);
			}
		}
	}
}


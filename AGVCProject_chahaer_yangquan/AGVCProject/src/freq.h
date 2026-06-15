#ifndef USER_FREQ_H
#define USER_FREQ_H

#include "system.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define FREQ_RATE_DATNUM  256
typedef struct FreqRate {
	uint32_t flag;
	uint32_t index;
	float freqs[FREQ_RATE_DATNUM];
} FREQ_RATE;
float calcFreqRate(FREQ_RATE* data, float freq, uint32_t pts);

float calcFastFreq(RTCC_HANDLE rtcc, uint32_t chn);

#define TEST_FREQ_CHANGE_LIMIT (0.01f)
void testFreqChange(RTCC_HANDLE rtcc, uint32_t bichn, float freq1, float freq2, bool_t rec);

#define TEST_FREQ_RATE_LIMIT (0.01f)
void testFreqRate(RTCC_HANDLE rtcc, uint32_t pts, float freq, bool_t rec);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* USER_MEAS_H */

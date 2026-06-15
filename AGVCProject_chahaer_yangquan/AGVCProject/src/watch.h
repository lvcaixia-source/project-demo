/**
 * 本示例代码提供一种简单的基于报文的数据监视功能
 *
 * 20240330 hxc 1.0.1 初步实现
 */
#ifndef USER_WATCH_H
#define USER_WATCH_H

#include "system.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

bool_t startWatch(uint32_t num, uint32_t ms);
bool_t isWatchStarted(void);

bool_t pauseWatch(bool_t paused);
bool_t isWatchPaused(void);

bool_t isWatchRunning(void);

bool_t setWatchValue(uint32_t idx, float val);

bool_t triggerWatch(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* USER_MEAS_H */

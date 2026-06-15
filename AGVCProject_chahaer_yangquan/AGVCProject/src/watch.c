#include "watch.h"

#define MAX_WATCH_NUM 256
typedef struct WatchCtrl {
	uint32_t count;
	uint32_t spanMs;
	float data[MAX_WATCH_NUM];
	uint8_t txBuff[1600];
	uint8_t rxBuff[1600];
} WATCH_CTRL;

static SEM_HANDLE gWatchSemb = NULL;
static TASK_HANDLE gWatchTask = NULL;
static SOCKET_HANDLE gWatchSock = NULL;
static WATCH_CTRL* gWatchCtrl = NULL;
static SOCKET_HOST gWatchHost;
static bool_t gWatchPaused = FALSE;

static void watchTask(void* arg);
bool_t startWatch(uint32_t num, uint32_t ms)
{
	if(NULL != gWatchTask)
	{
		return TRUE;
	}
	if(NULL == gWatchCtrl)
	{
		gWatchCtrl = (WATCH_CTRL*)SYS_allocMem(sizeof(WATCH_CTRL));
		if(NULL == gWatchCtrl)
		{
			return FALSE;
		}
		SYS_memset(gWatchCtrl, 0, sizeof(WATCH_CTRL));
	}
	gWatchCtrl->count = num < MAX_WATCH_NUM ? num : MAX_WATCH_NUM;
	gWatchCtrl->spanMs = ms < 1000 ? ms : 1000;
	if(NULL == gWatchSemb)
	{
		gWatchSemb = SYS_newSem();
		if(NULL == gWatchSemb)
		{
			return FALSE;
		}
	}
	if(NULL == gWatchSock)
	{
		gWatchSock = SYS_openUdpSocket(51718, FALSE);
		if(NULL == gWatchSock)
		{
			return FALSE;
		}
		gWatchHost.addr.ip[0] = 172;
		gWatchHost.addr.ip[1] = 16;
		gWatchHost.addr.ip[2] = 5;
		gWatchHost.addr.ip[3] = 20;
		gWatchHost.port = 51717;
	}
	gWatchTask = SYS_newTask("dwatch", 10, watchTask, NULL);
	return NULL != gWatchTask;
}

bool_t isWatchStarted(void)
{
	return NULL != gWatchTask;
}

bool_t pauseWatch(bool_t paused)
{
	bool_t ret = FALSE;
	if(NULL != gWatchTask)
	{
		gWatchPaused = paused;
		ret = TRUE;
	}
	return ret;
}
bool_t isWatchPaused(void)
{
	return gWatchPaused;
}

bool_t isWatchRunning(void)
{
	return NULL != gWatchTask && !gWatchPaused;
}

bool_t setWatchValue(uint32_t idx, float val)
{
	bool_t ret = FALSE;
	if(NULL != gWatchCtrl && idx < MAX_WATCH_NUM && idx < gWatchCtrl->count)
	{
		gWatchCtrl->data[idx] = val;
		ret = TRUE;
	}
	return ret;
}

bool_t triggerWatch(void)
{
	bool_t ret = FALSE;
	if(!gWatchPaused && NULL != gWatchSemb)
	{
		SYS_giveSem(gWatchSemb);
		ret = TRUE;
	}
	return ret;
}

static void watchTask(void* arg)
{
	uint32_t id = 0;
	uint32_t span = gWatchCtrl->spanMs;
	span = span < 1000 ? span : 1000;
	while(1)
	{
		uint32_t i;
		bool_t wait = SYS_takeSem(gWatchSemb, 0 != span ? span : 500);
		if(gWatchPaused)
		{
			continue;
		}
		if(0 != span || wait)
		{
			uint8_t* ptr = gWatchCtrl->txBuff;
			uint32_t num = gWatchCtrl->count;
			num = num < MAX_WATCH_NUM ? num : MAX_WATCH_NUM;
			id++;
			SET_UINT32_LE(ptr, id);
			ptr += 4;
			{
				uint32_t sec;
				uint32_t nsec;
				SYS_getTime(&sec, &nsec, NULL);
				SET_UINT32_LE(ptr, sec);
				ptr += 4;
				SET_UINT32_LE(ptr, sec);
				ptr += 4;
			}
			for(i = 0; i < num; ++i)
			{
				SYS_DATA_VALUE d;
				d.fval = gWatchCtrl->data[i];
				SET_UINT32_LE(ptr, d.uval);
				ptr += 4;
			}
			SYS_writeUdp(gWatchSock, gWatchCtrl->txBuff, num * 4 + 12, &gWatchHost);
		}
		for(i = 0; i < 100; ++i)
		{
			if(SYS_readUdpTimeout(gWatchSock, gWatchCtrl->rxBuff, sizeof(gWatchCtrl->rxBuff), &gWatchHost, 0) <= 0)
			{
				break;
			}
		}
	}
}

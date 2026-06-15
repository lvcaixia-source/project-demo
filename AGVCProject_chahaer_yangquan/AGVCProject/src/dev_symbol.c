#include "dev_symbol.h"

#define DEV_SYMBOL(a) #a,

static const char* g_AI_CHANNEL_SYMBOLS[] = {
#include "symbols/AI_CHANNEL.inc"
	""
};

static const char* g_BI_CHANNEL_SYMBOLS[] = {
#include "symbols/BI_CHANNEL.inc"
	""
};

static const char* g_MI_CHANNEL_SYMBOLS[] = {
#include "symbols/MI_CHANNEL.inc"
	""
};

static const char* g_BO_CHANNEL_SYMBOLS[] = {
#include "symbols/BO_CHANNEL.inc"
	""
};

static const char* g_MO_CHANNEL_SYMBOLS[] = {
#include "symbols/MO_CHANNEL.inc"
	""
};

static const char* g_YX_SIGNAL_SYMBOLS[] = {
#include "symbols/YX_SIGNAL.inc"
	""
};

static const char* g_YC_SIGNAL_SYMBOLS[] = {
#include "symbols/YC_SIGNAL.inc"
	""
};

static const char* g_INN_SIGNAL_SYMBOLS[] = {
#include "symbols/INN_SIGNAL.inc"
	""
};

static const char* g_YK_SIGNAL_SYMBOLS[] = {
#include "symbols/YK_SIGNAL.inc"
	""
};

static const char* g_YT_SIGNAL_SYMBOLS[] = {
#include "symbols/YT_SIGNAL.inc"
	""
};

static const char* g_EXT_SIGNAL_SYMBOLS[] = {
#include "symbols/EXT_SIGNAL.inc"
	""
};

static const char* g_USR_SETTING_SYMBOLS[] = {
#include "symbols/USR_SETTING.inc"
	""
};

static const char* g_SYS_SETTING_SYMBOLS[] = {
#include "symbols/SYS_SETTING.inc"
	""
};

static const char* g_STRAP_SETTING_SYMBOLS[] = {
#include "symbols/STRAP_SETTING.inc"
	""
};

static const char* g_INNER_SETTING_SYMBOLS[] = {
#include "symbols/INNER_SETTING.inc"
	""
};

#undef DEV_SYMBOL

static char gSymbolErrorText[256] = { 0 };
#define CHECK_SYMBOLS(NAME, func) do {\
	uint32_t i;\
	for(i = 0; i < MAX_##NAME##_SYMBOL; ++i) {\
		const char* uid = func;\
		if(0 != SYS_strcmp(g_##NAME##_SYMBOLS[i], uid)) {\
			if(NULL != msg) {\
				SYS_snprintf(gSymbolErrorText, sizeof(gSymbolErrorText), #NAME "[%d] error: %s != %s", i, g_##NAME##_SYMBOLS[i], uid);\
				*msg = gSymbolErrorText;\
			}\
			return FALSE;\
		}\
	}\
} while(0)

bool_t APP_checkConfigSymbols(const char** msg)
{
	CHECK_SYMBOLS(AI_CHANNEL, APP_getChannelUid(APP_CHANNEL_AI, i));
	CHECK_SYMBOLS(BI_CHANNEL, APP_getChannelUid(APP_CHANNEL_BI, i));
	CHECK_SYMBOLS(MI_CHANNEL, APP_getChannelUid(APP_CHANNEL_MI, i));
	CHECK_SYMBOLS(BO_CHANNEL, APP_getChannelUid(APP_CHANNEL_BO, i));
	CHECK_SYMBOLS(MO_CHANNEL, APP_getChannelUid(APP_CHANNEL_MO, i));
	CHECK_SYMBOLS(YX_SIGNAL, APP_getSignalUid(APP_SIGNAL_YX, i));
	CHECK_SYMBOLS(YC_SIGNAL, APP_getSignalUid(APP_SIGNAL_YC, i));
	CHECK_SYMBOLS(INN_SIGNAL, APP_getSignalUid(APP_SIGNAL_INN, i));
	CHECK_SYMBOLS(YK_SIGNAL, APP_getSignalUid(APP_SIGNAL_YK, i));
	CHECK_SYMBOLS(YT_SIGNAL, APP_getSignalUid(APP_SIGNAL_YT, i));
	CHECK_SYMBOLS(EXT_SIGNAL, APP_getSignalUid(APP_SIGNAL_EXT, i));
	CHECK_SYMBOLS(USR_SETTING, APP_getSettingUid(APP_SETTING_USER, i));
	CHECK_SYMBOLS(SYS_SETTING, APP_getSettingUid(APP_SETTING_SYSTEM, i));
	CHECK_SYMBOLS(STRAP_SETTING, APP_getSettingUid(APP_SETTING_STRAP, i));
	CHECK_SYMBOLS(INNER_SETTING, APP_getSettingUid(APP_SETTING_INNER, i));
	return TRUE;
}

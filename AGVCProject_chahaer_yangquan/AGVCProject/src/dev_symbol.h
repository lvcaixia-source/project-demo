#ifndef DEV_SYMBOL_H
#define DEV_SYMBOL_H

#include "system.h"
#include "app.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define DEV_SYMBOL(a) a,

enum AI_CHANNEL_SYMBOL {
#include "symbols/AI_CHANNEL.inc"
	MAX_AI_CHANNEL_SYMBOL
};

enum BI_CHANNEL_SYMBOL {
#include "symbols/BI_CHANNEL.inc"
	MAX_BI_CHANNEL_SYMBOL
};

enum MI_CHANNEL_SYMBOL {
#include "symbols/MI_CHANNEL.inc"
	MAX_MI_CHANNEL_SYMBOL
};

enum BO_CHANNEL_SYMBOL {
#include "symbols/BO_CHANNEL.inc"
	MAX_BO_CHANNEL_SYMBOL
};

enum MO_CHANNEL_SYMBOL {
#include "symbols/MO_CHANNEL.inc"
	MAX_MO_CHANNEL_SYMBOL
};

enum YX_SIGNAL_SYMBOL {
#include "symbols/YX_SIGNAL.inc"
	MAX_YX_SIGNAL_SYMBOL
};

enum YC_SIGNAL_SYMBOL {
#include "symbols/YC_SIGNAL.inc"
	MAX_YC_SIGNAL_SYMBOL
};

enum INN_SIGNAL_SYMBOL {
#include "symbols/INN_SIGNAL.inc"
	MAX_INN_SIGNAL_SYMBOL
};

enum YK_SIGNAL_SYMBOL {
#include "symbols/YK_SIGNAL.inc"
	MAX_YK_SIGNAL_SYMBOL
};

enum YT_SIGNAL_SYMBOL {
#include "symbols/YT_SIGNAL.inc"
	MAX_YT_SIGNAL_SYMBOL
};

enum EXT_SIGNAL_SYMBOL {
#include "symbols/EXT_SIGNAL.inc"
	MAX_EXT_SIGNAL_SYMBOL
};

enum USR_SETTING_SYMBOL {
#include "symbols/USR_SETTING.inc"
	MAX_USR_SETTING_SYMBOL
};

enum SYS_SETTING_SYMBOL {
#include "symbols/SYS_SETTING.inc"
	MAX_SYS_SETTING_SYMBOL
};

enum STRAP_SETTING_SYMBOL {
#include "symbols/STRAP_SETTING.inc"
	MAX_STRAP_SETTING_SYMBOL
};

enum INNER_SETTING_SYMBOL {
#include "symbols/INNER_SETTING.inc"
	MAX_INNER_SETTING_SYMBOL
};

#undef DEV_SYMBOL

bool_t APP_checkConfigSymbols(const char** msg);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* DEV_SYMBOL_H */

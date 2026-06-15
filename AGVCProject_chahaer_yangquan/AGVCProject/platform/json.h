/**
 * JSON快速解析模块
 */
#ifndef _XH_JSON_H_
#define _XH_JSON_H_

#include "platform.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#if defined(_MSC_VER)
#ifdef SYSTEM_EXPORTS
#define JSON_API __declspec(dllexport)
#else
#define JSON_API __declspec(dllimport)
#endif

#elif defined(__GNUC__)
//GCC -fvisibility=hidden
#ifdef SYSTEM_EXPORTS
#define JSON_API __attribute__((visibility("default")))
#else
#define JSON_API
#endif

#else
#define JSON_API

#endif

/* JSON节点数据类型 */
typedef enum EJsonType {
	JSON_TYPE_UNDEFINED,
	JSON_TYPE_ARRAY,
	JSON_TYPE_OBJECT,
	JSON_TYPE_STRING,
	JSON_TYPE_NUMBER,
	JSON_TYPE_BOOL,
	JSON_TYPE_NULL
} JSON_TYPE;

/* JSON节点身份 */
typedef enum EJsonRole {
	JSON_ROLE_GROUP,
	JSON_ROLE_VALUE,
	JSON_ROLE_KEY
} JSON_ROLE;

/* JSON节点 */
typedef struct json_node {
	int type : 16;
	int role : 16;
	struct json_node* parent;
	struct json_node* nextSibling;
	union UData {
		struct json_group {
			struct json_node* firstChild;
			struct json_node* lastChild;
		} group;
		struct json_value {
			const char* text;
			int size;
		} value;
	} data;
} JSON_NODE;

/* JSON控制块 */
typedef struct json_ctrl {
	int nodeTotal;
	int nodeNum;
	JSON_NODE* nodeList;
	const char* textSrc;
} JSON_CTRL;

/* 使用内存分配函数构建指定数目大小的JSON控制块（在平台中目前暂无销毁函数，此接口请谨慎使用） */
JSON_API JSON_CTRL* JSON_create(int nodeNum);
/* 使用外部内存构建JSON控制块（如果在局部多次临时使用，可使用外部提供内存来构建） */
JSON_API JSON_CTRL* JSON_attach(void* buff, int size);
/* 清空JSON控制块所有数据 */
JSON_API void JSON_clear(JSON_CTRL* ctrl);
/* 从文本解析JSON，传入文本，可指定长度，若是标准C字符串，长度可为0；返回有效节点数目，失败返回-1 */
JSON_API int JSON_parse(JSON_CTRL* ctrl, const char* text, int size);

/* JSON节点数据访问函数 */
JSON_API int JSON_getBool(JSON_NODE* node, int defval);
JSON_API int JSON_getInt(JSON_NODE* node, int defval);
JSON_API unsigned int JSON_getUint(JSON_NODE* node, unsigned int defval);
JSON_API float JSON_getFloat(JSON_NODE* node, float defval);
JSON_API double JSON_getDouble(JSON_NODE* node, double defval);
JSON_API const char* JSON_getText(JSON_NODE* node, int* size);
JSON_API int JSON_copyText(JSON_NODE* node, void* buff, int size);
JSON_API int JSON_compareText(JSON_NODE* node, const char* text);

/* JSON节点访问函数 */
JSON_API JSON_NODE* JSON_getRoot(JSON_CTRL* ctrl);
JSON_API JSON_TYPE JSON_getType(JSON_NODE* node);
JSON_API JSON_ROLE JSON_getRole(JSON_NODE* node);
JSON_API JSON_NODE* JSON_getParent(JSON_NODE* node);
JSON_API JSON_NODE* JSON_getNextSubling(JSON_NODE* node);
JSON_API JSON_NODE* JSON_getArrayFirstChild(JSON_NODE* parent);
JSON_API JSON_NODE* JSON_getObjectFirstChild(JSON_NODE* parent);
JSON_API JSON_NODE* JSON_findObjectChildValue(JSON_NODE* parent, const char* name);

/* 在指定父节点下查询指定节点 */
JSON_API int JSON_getObjectChildBool(JSON_NODE* parent, const char* name, int defval);
JSON_API int JSON_getObjectChildInt(JSON_NODE* parent, const char* name, int defval);
JSON_API unsigned int JSON_getObjectChildUint(JSON_NODE* parent, const char* name, unsigned int defval);
JSON_API float JSON_getObjectChildFloat(JSON_NODE* parent, const char* name, float defval);
JSON_API double JSON_getObjectChildDouble(JSON_NODE* parent, const char* name, double defval);
JSON_API const char* JSON_getObjectChildText(JSON_NODE* parent, const char* name, int* size);
JSON_API int JSON_copyObjectChildText(JSON_NODE* parent, const char* name, void* buff, int size);
JSON_API int JSON_compareObjectChildText(JSON_NODE* parent, const char* name, const char* text);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _XH_JSON_H_ */

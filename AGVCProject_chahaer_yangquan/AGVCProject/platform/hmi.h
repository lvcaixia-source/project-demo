/**
* 系统平台实现了一个简易的基于工业单色屏显示的人机对话服务与GUI封装，这里提供该HMI服务的所有接口
*/
#ifndef _XH_HMI_H_
#define _XH_HMI_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "platform.h"

#if defined(_MSC_VER)
#ifdef SYSTEM_EXPORTS
#define HMI_API __declspec(dllexport)
#else
#define HMI_API __declspec(dllimport)
#endif

#elif defined(__GNUC__)
//GCC -fvisibility=hidden
#ifdef SYSTEM_EXPORTS
#define HMI_API __attribute__((visibility("default")))
#else
#define HMI_API
#endif
	
#else
#define HMI_API
	
#endif

/*
 * HMI人机交互模块主要为嵌入式控制提供一个基础的GUI界面
 * 基础使用步骤：
 * 1）首先使用HMI_create创建一个HMI上下文
 * 2）在此上下文中使用HMI_createMainWidget创建一个主窗体作为主框架，并此主窗体添加菜单与控件对象
 * 3）使用HMI_createWidget创建其它子业务窗体，并在主窗体菜单事件中使用HMI_openWidget打开并显示它们
 * 4）可以为窗体添加控件，包括：组合框、文字、位图、表格
 * 5）使用文字、位图、表格控件展示数据，并在其MODEL回调中提供数据刷新
 * 7）使用窗体与组合框进行布局，推荐使用默认的栅格布局以自适应不同分辨率
 * 6）使用INPUTBOX对话框实现数据输入，使用MESSAGEBOX实现消息提示
 * 7）可以在需要的任意地方使用HMI_setLamp与HMI_setBeep控制灯或蜂鸣器
 * 8）创建一个独立的任务，使用HMI_openWithCom开启HMI服务，并绑定到指定串口上，并在任务中循环运行HMI_runOnce以持续提供服务
 * 使用过程中注意要点：
 * 1）所有HMI对象请在初始化阶段事先创建，即create函数尽量不要在运行过程中去调用。暂时不提供GUI对象销毁功能
 * 2）菜单暂时只在主界面有效，其它窗体中暂不支持创建菜单
 * 3）窗体将独占整个屏幕，请注意安排窗体层叠关系，尽量保持单一调用顺序，不要循环引用，比如在A上打开B，B打开C，C又打开A
 * 4）除了灯与蜂鸣器，其它所有接口请尽量在同一个HMI任务调用
 * 5）HMI对象的所有回调均于HMI_runOnce中发起，所以回调中处理HMI对象是安全的
 * 6）支持汉字，默认GBK编码，每个汉字占两个字节
 */

/* HMI对象定义 */
#define HMI_DEFINE(Name) typedef struct hmi_##Name { int32_t resv_##Name; } HMI_##Name

/* HMI样式：默认左对齐与顶部对齐 */
enum hmi_style {
	/* 对齐控制 */
	HMI_STYLE_ALIGN_TOP = 0,
	HMI_STYLE_ALIGN_LEFT = 0,
	HMI_STYLE_ALIGN_RIGHT = 1,
	HMI_STYLE_ALIGN_CENTER = 2,
	HMI_STYLE_ALIGN_BOTTOM = 4,
	HMI_STYLE_ALIGN_MIDDLE = 8
};
/* HMI按键编码 */
enum hmi_key {
	HMI_KEY_CANCEL 	= 1,
	HMI_KEY_ENTER 	= 2,
	HMI_KEY_ADD 	= 3,
	HMI_KEY_SUB 	= 4,
	HMI_KEY_LEFT 	= 5,
	HMI_KEY_RIGHT 	= 6,
	HMI_KEY_UP 		= 7,
	HMI_KEY_DOWN 	= 8,
	HMI_KEY_RETURN 	= 9
};

/* 基础工具函数 */
HMI_API int32_t HMI_copyText(char* dst, int32_t dstlen, const char* src, int32_t srclen);

/*
 * HMI上下文，代表一个HMI服务
 */
HMI_DEFINE(CONTEXT);
/* 全局按键钩子函数定义，可通过返回FALSE，阻止HMI对按键的响应 */
typedef bool_t(*HMI_GLOABL_KEYHOOK)(HMI_CONTEXT* context, const uint8_t* keys, int32_t size);
/* 创建HMI服务，指定屏幕大小和字体大小（全宽字） */
HMI_API HMI_CONTEXT* HMI_create(int32_t screenW, int32_t screenH, int32_t fontW, int32_t fontH);
/* 获取屏幕宽度 */
HMI_API int32_t HMI_getScreenWidth(HMI_CONTEXT* context);
/* 获取屏幕高度 */
HMI_API int32_t HMI_getScreenHeight(HMI_CONTEXT* context);
/* 获取字体全宽宽度（中文为全宽，英文为半宽） */
HMI_API int32_t HMI_getFontWidth(HMI_CONTEXT* context);
/* 获取字体高度 */
HMI_API int32_t HMI_getFontHeight(HMI_CONTEXT* context);
/* 设置全局按键钩子，返回FALSE表示屏蔽此次按键事件 */
HMI_API bool_t HMI_setGlobalKeyHook(HMI_CONTEXT* context, HMI_GLOABL_KEYHOOK handler);

/*
 * 基本窗体，窗体将独占一个屏幕。在子窗体上按取消键将关闭窗体
 */
HMI_DEFINE(WIDGET);
/* 窗体事件 */
enum hmi_widget_event {
	HMI_WIDGET_EVENT_CLOSE = 0,	//关闭
	HMI_WIDGET_EVENT_BACK,		//切换到显示后台
	HMI_WIDGET_EVENT_SHOW,		//切换到显示前台
	HMI_WIDGET_EVENT_OPEN		//打开并显示
};
/* 窗体事件回调函数定义，code为事件代码 */
typedef void(*HMI_WIDGET_EVENTFUNC)(HMI_WIDGET* widget, int32_t code);
/* 窗体关闭钩子函数定义，在窗体即将关闭时调用，level为关闭等级，0为按键关闭，1为用户显式关闭；可通过返回FALSE，阻止关闭 */
typedef bool_t(*HMI_WIDGET_CLOSEHOOK)(HMI_WIDGET* widget, int32_t level);
/* 窗体按键钩子函数定义，可通过返回FALSE，阻止HMI对按键的响应 */
typedef bool_t(*HMI_WIDGET_KEYHOOK)(HMI_WIDGET* widget, const uint8_t* keys, int32_t size);
/* 窗体定时回调 */
typedef void(*HMI_WIDGET_TIMERFUNC)(HMI_WIDGET* widget);
/* 创建主窗体，一个HMI上下文只能创建一个主窗口，主窗体默认打开，且不支持关闭 */
HMI_API HMI_WIDGET* HMI_createMainWidget(HMI_CONTEXT* context);
/* 创建子窗体 */
HMI_API HMI_WIDGET* HMI_createWidget(HMI_WIDGET* parent);
/* 打开并显示窗体 */
HMI_API bool_t HMI_openWidget(HMI_WIDGET* widget);
/* 重新打开并显示窗体，没有打开会自动打开，已经打开会重新打开并切换到前台，如果窗体显示顺序不变不会触发其它窗体事件 */
HMI_API bool_t HMI_reopenWidget(HMI_WIDGET* widget);
/* 关闭窗体，关闭后的窗体可以根据需要再次打开 */
HMI_API bool_t HMI_closeWidget(HMI_WIDGET* widget);
/* 设置窗体标题 */
HMI_API bool_t HMI_setWidgetTitle(HMI_WIDGET* widget, const char* text);
/* 设置窗体中控件状态（焦点，选择等）是否在打开时自动恢复（即保留上一次退出的状态），默认不恢复 */
HMI_API bool_t HMI_setWidgetAutoRestore(HMI_WIDGET* widget, bool_t restoreWhenOpen);
/*
 * 设置窗体内容采用像素布局
 * 在像素布局中，元素采用绝对坐标进行排列，位置与尺寸单位为像素点
 */
HMI_API bool_t HMI_setWidgetPixelLayout(HMI_WIDGET* widget);
/*
 * 设置窗体内容采用栅格布局（默认布局）
 * 在栅格布局中，各元素采用自动对齐排列，其位置为栅格位置，尺寸属性无效
 * 如果栅格布局未指定大小，默认纵向排列自动填充排列，在高度上平均填充
 * 如果指定栅格高度为0，高度将尽可能最小，默认最小为字高度，可以通过setWidgetGridLayoutHeightMinPixel指定最小像素高度
 * 如果指定栅格宽度为0，该栅格将可能不会被显示；
 * 如果指定了栅格尺寸，栅格将按照指定尺寸比例排布
 */
HMI_API bool_t HMI_setWidgetGridLayout(HMI_WIDGET* widget, int32_t cols, int32_t rows);
/* 指定栅格布局中指定列的宽度比重，width仅表示宽度比重，会自动根据比重缩放，数值最好不要大于100 */
HMI_API bool_t HMI_setWidgetGridLayoutWidth(HMI_WIDGET* widget, int32_t col, int32_t width);
/* 指定栅格布局中指定行的高度比重，height仅表示高度比重，会自动根据比重缩放，数值最好不要大于100 */
HMI_API bool_t HMI_setWidgetGridLayoutHeight(HMI_WIDGET* widget, int32_t row, int32_t height);
/* 指定栅格布局中指定行的最小高度，在高度比重为0时生效，单位是像素 */
HMI_API bool_t HMI_setWidgetGridLayoutHeightMinPixel(HMI_WIDGET* widget, int32_t row, int32_t height);
/* 设置窗体事件回调函数 */
HMI_API bool_t HMI_setWidgetEventHandler(HMI_WIDGET* widget, HMI_WIDGET_EVENTFUNC handler);
/* 设置窗体关闭钩子，用于关闭退出窗体前问询，返回FALSE表示不允许关闭 */
HMI_API bool_t HMI_setWidgetCloseHook(HMI_WIDGET* widget, HMI_WIDGET_CLOSEHOOK handler);
/* 设置窗体按键钩子，返回FALSE表示屏蔽此次按键事件 */
HMI_API bool_t HMI_setWidgetKeyHook(HMI_WIDGET* widget, HMI_WIDGET_KEYHOOK handler);
/* 设置提示框的定时回调（定时精度1秒左右） */
HMI_API bool_t HMI_setWidgetTimer(HMI_WIDGET* widget, HMI_WIDGET_TIMERFUNC handler);
/* 设置窗体用户数据，可用来传递业务数据 */
HMI_API bool_t HMI_setWidgetData(HMI_WIDGET* widget, void* data);
/* 获取之前设置的用户数据 */
HMI_API void* HMI_getWidgetData(HMI_WIDGET* widget);
/* 获取主窗体 */
HMI_API HMI_WIDGET* HMI_getMainWidget(HMI_CONTEXT* context);
/* 获取当前显示窗体 */
HMI_API HMI_WIDGET* HMI_getShowWidget(HMI_CONTEXT* context);

/*
 * 菜单，目前仅支持在主界面上显示菜单，在主界面上按菜单键（如无菜单键则使用取消键），将打开菜单
 */
HMI_DEFINE(MENU);
/* 菜单触发回调函数定义 */
typedef void(*HMI_MENU_FUNC)(HMI_MENU* menu);
/* 创建主菜单 */
HMI_API HMI_MENU* HMI_createMainMenu(HMI_WIDGET* widget, const char* name);
/* 创建子菜单 */
HMI_API HMI_MENU* HMI_createMenu(HMI_MENU* parent, const char* name);
/* 设置菜单显示文字 */
HMI_API bool_t HMI_setMenuName(HMI_MENU* menu, const char* name);
/* 设置菜单触发时处理回调函数 */
HMI_API bool_t HMI_setMenuHanlder(HMI_MENU* menu, HMI_MENU_FUNC func);
/* 设置菜单用户数据，可用来传递业务数据 */
HMI_API bool_t HMI_setMenuData(HMI_MENU* menu, void* data);
/* 获取之前设置的用户数据 */
HMI_API void* HMI_getMenuData(HMI_MENU* menu);
/* 获取当前窗体焦点菜单 */
HMI_API HMI_MENU* HMI_getActiveMenu(HMI_WIDGET* widget);

/*
 * 控件组合框，实现一组控件的管理，在组合框中可对控件进行独立的布局，
 */
HMI_DEFINE(GROUP);
/* 创建组合框 */
HMI_API HMI_GROUP* HMI_createGroup(HMI_WIDGET* parent, int32_t x, int32_t y, int32_t w, int32_t h, int32_t opt);
/* 在组合框中创建组合框，支持嵌套，以实现多种布局 */
HMI_API HMI_GROUP* HMI_createSubGroup(HMI_GROUP* group, int32_t x, int32_t y, int32_t w, int32_t h, int32_t opt);
/* 设置组合框内容采用像素布局，参见窗体的同类型接口 */
HMI_API bool_t HMI_setGroupPixelLayout(HMI_GROUP* group);
/* 设置组合框内容采用栅格布局，参见窗体的同类型接口 */
HMI_API bool_t HMI_setGroupGridLayout(HMI_GROUP* group, int32_t cols, int32_t rows);
/* 指定栅格布局中指定列的宽度比重，参见窗体的同类型接口 */
HMI_API bool_t HMI_setGroupGridLayoutWidth(HMI_GROUP* group, int32_t col, int32_t width);
/* 指定栅格布局中指定行的高度比重，参见窗体的同类型接口 */
HMI_API bool_t HMI_setGroupGridLayoutHeight(HMI_GROUP* group, int32_t row, int32_t height);
/* 指定栅格布局中指定行的最小高度，参见窗体的同类型接口 */
HMI_API bool_t HMI_setGroupGridLayoutHeightMinPixel(HMI_GROUP* group, int32_t row, int32_t height);

/*
 * 文本框，用于实现一行文字的显示与交互
 */
HMI_DEFINE(TEXT);
/* 文本框模型回调函数定义，需要在此回调中为文本框提供文字与样式，返回文字长度 */
typedef int32_t(*HMI_TEXT_MODELFUNC)(HMI_TEXT* ctrl, char* szbuf, int32_t szlen, int32_t* style);
/* 文本框选择触发回调函数定义，当在文本框焦点上按下确定键时，会调用此回调 */
typedef void(*HMI_TEXT_SELECTFUNC)(HMI_TEXT* ctrl);
/* 在窗体中创建文本框 */
HMI_API HMI_TEXT* HMI_createText(HMI_WIDGET* parent, int32_t x, int32_t y, int32_t w, int32_t h, int32_t opt);
/* 在组合框中创建文本框 */
HMI_API HMI_TEXT* HMI_createSubText(HMI_GROUP* group, int32_t x, int32_t y, int32_t w, int32_t h, int32_t opt);
/* 设置文本框模型回调，文本框需要在回调中提供文字显示内容 */
HMI_API bool_t HMI_setTextModel(HMI_TEXT* ctrl, HMI_TEXT_MODELFUNC func);
/* 设置文本框选择触发回调，此回调有效后，文本框将变为可选 */
HMI_API bool_t HMI_setTextSelector(HMI_TEXT* ctrl, HMI_TEXT_SELECTFUNC func);
/* 设置用户自定义数据，用于自定义数据传递 */
HMI_API bool_t HMI_setTextData(HMI_TEXT* ctrl, void* data);
/* 获取之前设置的用户自定义数据 */
HMI_API void* HMI_getTextData(HMI_TEXT* ctrl);
/* 设置文本框为当前窗体的事件焦点 */
HMI_API bool_t HMI_setTextFocus(HMI_TEXT* ctrl);
/* 获取文本框所属的窗体 */
HMI_API HMI_WIDGET* HMI_getTextParent(HMI_TEXT* ctrl);
/* 设置控件ID，可通过此ID进行数据传递或控件查找 */
HMI_API bool_t HMI_setTextId(HMI_TEXT* ctrl, uint32_t id);
/* 获取之前设置的控件ID */
HMI_API uint32_t HMI_getTextId(HMI_TEXT* ctrl);
/* 在窗体上通过控件ID查找指定的控件 */
HMI_API HMI_TEXT* HMI_findTextInWidget(HMI_WIDGET* parent, uint32_t id);

/*
 * 图片框，实现特定位图的显示
 */
HMI_DEFINE(IMAGE);
/* 图片框模型回调函数定义，用于返回要绘制的图形，目前仅支持单色位图，逐行逐点紧密排列，返回位图数据字节长度 */
typedef int32_t(*HMI_IMAGE_MODELFUNC)(HMI_IMAGE* ctrl, int32_t* width, int32_t* height, uint8_t* buf, int32_t buflen, int32_t* style);
/* 图片框选择触发回调函数定义 */
typedef void(*HMI_IMAGE_SELECTFUNC)(HMI_IMAGE* ctrl);
/* 在窗体中创建图片框 */
HMI_API HMI_IMAGE* HMI_createImage(HMI_WIDGET* parent, int32_t x, int32_t y, int32_t w, int32_t h, int32_t opt);
/* 在组合框中创建图片框 */
HMI_API HMI_IMAGE* HMI_createSubImage(HMI_GROUP* group, int32_t x, int32_t y, int32_t w, int32_t h, int32_t opt);
/* 设置图片框模型回调，图片框需要在回调中提供位图显示内容 */
HMI_API bool_t HMI_setImageModel(HMI_IMAGE* ctrl, HMI_IMAGE_MODELFUNC func);
/* 设置图片框选择触发回调，此回调有效后，图片框将变为可选 */
HMI_API bool_t HMI_setImageSelector(HMI_IMAGE* ctrl, HMI_IMAGE_SELECTFUNC func);
/* 设置用户自定义数据，用于自定义数据传递 */
HMI_API bool_t HMI_setImageData(HMI_IMAGE* ctrl, void* data);
/* 获取之前设置的用户自定义数据 */
HMI_API void* HMI_getImageData(HMI_IMAGE* ctrl);
/* 设置图片框为当前窗体的事件焦点 */
HMI_API bool_t HMI_setImageFocus(HMI_IMAGE* ctrl);
/* 获取图片框所属的窗体 */
HMI_API HMI_WIDGET* HMI_getImageParent(HMI_IMAGE* ctrl);
/* 设置控件ID，可通过此ID进行数据传递或控件查找 */
HMI_API bool_t HMI_setImageId(HMI_IMAGE* ctrl, uint32_t id);
/* 获取之前设置的控件ID */
HMI_API uint32_t HMI_getImageId(HMI_IMAGE* ctrl);
/* 在窗体上通过控件ID查找指定的控件 */
HMI_API HMI_IMAGE* HMI_findImageInWidget(HMI_WIDGET* parent, uint32_t id);

/*
* 绘图框，实现自绘位图
*/
HMI_DEFINE(GRAPH);
/* 绘图框模型回调函数定义，用于在此函数中判断尺寸，并返回实际尺寸，如果尺寸不关心，可返回0 */
typedef bool_t(*HMI_GRAPH_MODELFUNC)(HMI_GRAPH* ctrl, int32_t* width, int32_t* height, int32_t* style);
/* 绘图框模型回调函数定义，用于在此函数中调用draw绘图函数进行图形绘制 */
typedef void(*HMI_GRAPH_PAINTFUNC)(HMI_GRAPH* ctrl, int32_t width, int32_t height);
/* 绘图框选择触发回调函数定义 */
typedef void(*HMI_GRAPH_SELECTFUNC)(HMI_GRAPH* ctrl);
/* 在窗体中创建绘图框 */
HMI_API HMI_GRAPH* HMI_createGraph(HMI_WIDGET* parent, int32_t x, int32_t y, int32_t w, int32_t h, int32_t opt);
/* 在组合框中创建绘图框 */
HMI_API HMI_GRAPH* HMI_createSubGraph(HMI_GROUP* group, int32_t x, int32_t y, int32_t w, int32_t h, int32_t opt);
/* 设置绘图框模型回调，绘图框需要在回调中提供绘图尺寸与格式 */
HMI_API bool_t HMI_setGraphModel(HMI_GRAPH* ctrl, HMI_GRAPH_MODELFUNC func);
/* 设置绘图框自绘回调，绘图框需要在此回调中调用绘图函数绘制图形 */
HMI_API bool_t HMI_setGraphPainter(HMI_GRAPH* ctrl, HMI_GRAPH_PAINTFUNC func);
/* 设置绘图框选择触发回调，此回调有效后，绘图框将变为可选 */
HMI_API bool_t HMI_setGraphSelector(HMI_GRAPH* ctrl, HMI_GRAPH_SELECTFUNC func);
/* 设置用户自定义数据，用于自定义数据传递 */
HMI_API bool_t HMI_setGraphData(HMI_GRAPH* ctrl, void* data);
/* 获取之前设置的用户自定义数据 */
HMI_API void* HMI_getGraphData(HMI_GRAPH* ctrl);
/* 设置绘图框为当前窗体的事件焦点 */
HMI_API bool_t HMI_setGraphFocus(HMI_GRAPH* ctrl);
/* 获取绘图框所属的窗体 */
HMI_API HMI_WIDGET* HMI_getGraphParent(HMI_GRAPH* ctrl);
/* 设置控件ID，可通过此ID进行数据传递或控件查找 */
HMI_API bool_t HMI_setGraphId(HMI_GRAPH* ctrl, uint32_t id);
/* 获取之前设置的控件ID */
HMI_API uint32_t HMI_getGraphId(HMI_GRAPH* ctrl);
/* 在窗体上通过控件ID查找指定的控件 */
HMI_API HMI_GRAPH* HMI_findGraphInWidget(HMI_WIDGET* parent, uint32_t id);
/* 绘图框通用绘图样式 */
enum hmi_graph_drawmode {
	HMI_GRAPH_MODE_NORMAL = 0,	/* 正常色 */
	HMI_GRAPH_MODE_REVERSE		/* 反色（前后端颜色交换） */
};
/* 绘图框开始绘图，在所有绘图前调用（绘图函数，只能在绘图回调函数中调用） */
HMI_API bool_t HMI_beginGraphDraw(HMI_GRAPH* ctrl);
/* 绘图框绘制文字（绘图函数，只能在绘图回调函数中调用） */
HMI_API bool_t HMI_drawGraphText(HMI_GRAPH* ctrl, int32_t x, int32_t y, const char* text, int32_t mode);
/* 绘图框绘制线条（绘图函数，只能在绘图回调函数中调用） */
HMI_API bool_t HMI_drawGraphLine(HMI_GRAPH* ctrl, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t mode);
/* 绘图框绘制矩形（绘图函数，只能在绘图回调函数中调用） */
HMI_API bool_t HMI_drawGraphRect(HMI_GRAPH* ctrl, int32_t x, int32_t y, int32_t w, int32_t h, int32_t mode);
/* 绘图框绘制线段起始（绘图函数，只能在绘图回调函数中调用） */
HMI_API bool_t HMI_drawGraphLinesBegin(HMI_GRAPH* ctrl, int32_t x, int32_t y, int32_t mode);
/* 绘图框绘制线段中间坐标（绘图函数，只能在绘图回调函数中调用） */
HMI_API bool_t HMI_drawGraphLinesNext(HMI_GRAPH* ctrl, int32_t x, int32_t y);
/* 绘图框绘制线段末尾（绘图函数，只能在绘图回调函数中调用） */
HMI_API bool_t HMI_drawGraphLinesEnd(HMI_GRAPH* ctrl, int32_t x, int32_t y);
/* 绘图框完成绘图，在所有绘图绘制完成后调用，用于提交（绘图函数，只能在绘图回调函数中调用） */
HMI_API bool_t HMI_finishGraphDraw(HMI_GRAPH* ctrl);
/*
 * 表格控件，实现数据表格呈现，使用左右键翻页，如果可以选择，使用上下键移动选框，使用确定键触发
 */
HMI_DEFINE(TABLE);
/* 表格标题栏回调函数定义，提供标题栏文本与样式，返回文本长度 */
typedef int32_t(*HMI_TABLE_HEADERFUNC)(HMI_TABLE* ctrl, int32_t col, char* szbuf, int32_t szlen, int32_t* style);
/* 表格内容模型回调函数定义，提供单元格文本与样式，返回文本长度 */
typedef int32_t(*HMI_TABLE_MODELFUNC)(HMI_TABLE* ctrl, int32_t row, int32_t col, char* szbuf, int32_t szlen, int32_t* style);
/* 表格单元格图片回调函数定义，提供单元格图片，返回位图字节长度 */
typedef int32_t(*HMI_TABLE_IMAGERFUNC)(HMI_TABLE* ctrl, int32_t row, int32_t col, int32_t* width, int32_t* height, uint8_t* buf, int32_t buflen);
/* 表格选择触发回调函数定义 */
typedef void(*HMI_TABLE_SELECTFUNC)(HMI_TABLE* ctrl, int32_t row);
/* 在窗体中创建表格 */
HMI_API HMI_TABLE* HMI_createTable(HMI_WIDGET* parent, int32_t x, int32_t y, int32_t w, int32_t h, int32_t opt);
/* 在组合框中创建表格 */
HMI_API HMI_TABLE* HMI_createSubTable(HMI_GROUP* group, int32_t x, int32_t y, int32_t w, int32_t h, int32_t opt);
/* 设置表格行数目 */
HMI_API bool_t HMI_setTableRowCount(HMI_TABLE* ctrl, int32_t num);
/* 设置表格列数目 */
HMI_API bool_t HMI_setTableColCount(HMI_TABLE* ctrl, int32_t num);
/* 设置表格行跨度，如果跨度大于1，将多行合并显示 */
HMI_API bool_t HMI_setTableRowSpan(HMI_TABLE* ctrl, int32_t span);
/* 设置表格列宽度，width代表宽度比重 */
HMI_API bool_t HMI_setTableColWidth(HMI_TABLE* ctrl, int32_t col, int32_t width);
/* 清空表格，行列与回调等都清空 */
HMI_API bool_t HMI_clearTableItems(HMI_TABLE* ctrl);
/* 设置表格标题栏回调 */
HMI_API bool_t HMI_setTableHeader(HMI_TABLE* ctrl, HMI_TABLE_HEADERFUNC func);
/* 设置表格内容模型回调 */
HMI_API bool_t HMI_setTableModel(HMI_TABLE* ctrl, HMI_TABLE_MODELFUNC func);
/* 设置表格图片回调 */
HMI_API bool_t HMI_setTableImager(HMI_TABLE* ctrl, HMI_TABLE_IMAGERFUNC func);
/* 设置表格选择触发回调，此回调有效后，表格将变为行可选 */
HMI_API bool_t HMI_setTableSelector(HMI_TABLE* ctrl, HMI_TABLE_SELECTFUNC func);
/* 设置用户自定义数据，用于自定义数据传递 */
HMI_API bool_t HMI_setTableData(HMI_TABLE* ctrl, void* data);
/* 获取之前设置的用户自定义数据 */
HMI_API void* HMI_getTableData(HMI_TABLE* ctrl);
/* 设置表格为当前窗体的事件焦点 */
HMI_API bool_t HMI_setTableFocus(HMI_TABLE* ctrl);
/* 获取表格所属的窗体 */
HMI_API HMI_WIDGET* HMI_getTableParent(HMI_TABLE* ctrl);
/* 设置控件ID，可通过此ID进行数据传递或控件查找 */
HMI_API bool_t HMI_setTableId(HMI_TABLE* ctrl, uint32_t id);
/* 获取之前设置的控件ID */
HMI_API uint32_t HMI_getTableId(HMI_TABLE* ctrl);
/* 在窗体上通过控件ID查找指定的控件 */
HMI_API HMI_TABLE* HMI_findTableInWidget(HMI_WIDGET* parent, uint32_t id);

/*
 * 输入框，用于实现各种输入
 */
HMI_DEFINE(INPUTBOX);
/* 布尔输入框确认回调函数定义 */
typedef void(*HMI_BOOLBOX_OKFUNC)(HMI_INPUTBOX* box, bool_t val);
/* 整数输入框确认回调函数定义 */
typedef void(*HMI_INTBOX_OKFUNC)(HMI_INPUTBOX* box, int32_t val);
typedef void(*HMI_INT64BOX_OKFUNC)(HMI_INPUTBOX* box, int64_t val);
/* 无符号整数输入框确认回调函数定义 */
typedef void(*HMI_UINTBOX_OKFUNC)(HMI_INPUTBOX* box, uint32_t val);
typedef void(*HMI_UINT64BOX_OKFUNC)(HMI_INPUTBOX* box, uint64_t val);
/* 浮点数输入框确认回调函数定义 */
typedef void(*HMI_FLOATBOX_OKFUNC)(HMI_INPUTBOX* box, float val);
typedef void(*HMI_FLOAT64BOX_OKFUNC)(HMI_INPUTBOX* box, double val);
/* 密码输入框确认回调函数定义 */
typedef void(*HMI_PASSWORDBOX_OKFUNC)(HMI_INPUTBOX* box, const char* val);
/* IP地址输入框确认回调函数定义 */
typedef void(*HMI_IPV4BOX_OKFUNC)(HMI_INPUTBOX* box, const uint8_t* ips);
/* 日期时间输入框确认回调函数定义 */
typedef void(*HMI_DATEBOX_OKFUNC)(HMI_INPUTBOX* box, const uint8_t* date);
/* 枚举选择输入框确认回调函数定义 */
typedef void(*HMI_ENUMBOX_OKFUNC)(HMI_INPUTBOX* box, int32_t index);
/* 枚举输入框模型数据回调函数定义 */
typedef int32_t(*HMI_ENUMBOX_MODELFUNC)(HMI_INPUTBOX* box, int32_t index, char* szbuf, int32_t szlen);
/* 输入框的取消输入回调函数 */
typedef void(*HMI_INPUTBOX_CANCELFUNC)(HMI_INPUTBOX* box);
/* 输入框的定时器回调函数 */
typedef void(*HMI_INPUTBOX_TIMERFUNC)(HMI_INPUTBOX* box);
/* 布尔输入框，trueText: 真值描述，falseText：假值描述 */
HMI_API HMI_INPUTBOX* HMI_showBoolBox(HMI_WIDGET* parent, bool_t val, const char* falseText, const char* trueText, HMI_BOOLBOX_OKFUNC func);
/* 显示整数输入框，fmt: 低8位有效整型数目，0无限制 */
HMI_API HMI_INPUTBOX* HMI_showIntBox(HMI_WIDGET* parent, int32_t val, int32_t fmt, HMI_INTBOX_OKFUNC func);
HMI_API HMI_INPUTBOX* HMI_showInt64Box(HMI_WIDGET* parent, int64_t val, int32_t fmt, HMI_INT64BOX_OKFUNC func);
/* 显示无符号整数输入框，fmt: 低8位有效整型数目，0无限制（高8位进制备用，仅支持10/16进制，0默认10进制） */
HMI_API HMI_INPUTBOX* HMI_showUintBox(HMI_WIDGET* parent, uint32_t val, int32_t fmt, HMI_UINTBOX_OKFUNC func);
HMI_API HMI_INPUTBOX* HMI_showUint64Box(HMI_WIDGET* parent, uint64_t val, int32_t fmt, HMI_UINT64BOX_OKFUNC func);
/* 显示浮点数输入框，fmt: 低8位小数数目，高8位整数数目 */
HMI_API HMI_INPUTBOX* HMI_showFloatBox(HMI_WIDGET* parent, float val, int32_t fmt, HMI_FLOATBOX_OKFUNC func);
HMI_API HMI_INPUTBOX* HMI_showFloat64Box(HMI_WIDGET* parent, double val, int32_t fmt, HMI_FLOAT64BOX_OKFUNC func);
/* 显示密码输入框，fmt: 低8位密码有效位数 */
HMI_API HMI_INPUTBOX* HMI_showPasswordBox(HMI_WIDGET* parent, const char* val, int32_t fmt, HMI_PASSWORDBOX_OKFUNC func);
/* 显示IP地址输入框，ips必须为4字节的数组 */
HMI_API HMI_INPUTBOX* HMI_showIpv4Box(HMI_WIDGET* parent, const uint8_t* ips, HMI_IPV4BOX_OKFUNC func);
/* 显示日期时间输入框，date：长度为6的数组（分别为年月日时分秒，其中年需要加上1900），fmt：0默认，1仅时间，2仅日期 */
HMI_API HMI_INPUTBOX* HMI_showDateBox(HMI_WIDGET* parent, const uint8_t* date, int32_t fmt, HMI_DATEBOX_OKFUNC func);
/* 显示枚举选择输入框，num指定选择项数目，model为列表内容模型回调 */
HMI_API HMI_INPUTBOX* HMI_showEnumBox(HMI_WIDGET* parent, int32_t index, int32_t num, HMI_ENUMBOX_MODELFUNC model, HMI_ENUMBOX_OKFUNC func);
/* 关闭输入框，notice：是否通知回调（视为取消操作） */
HMI_API void HMI_closeInputBox(HMI_INPUTBOX* box, bool_t notice);
/* 设置输入框的标题 */
HMI_API bool_t HMI_setInputBoxTitle(HMI_INPUTBOX* box, const char* text);
/* 设置输入框的提示信息 */
HMI_API bool_t HMI_setInputBoxText(HMI_INPUTBOX* box, const char* text);
/* 设置输入框的取消监视回调 */
HMI_API bool_t HMI_setInputBoxCanceler(HMI_INPUTBOX* box, HMI_INPUTBOX_CANCELFUNC func);
/* 设置输入框的定时回调（定时精度1秒左右） */
HMI_API bool_t HMI_setInputBoxTimer(HMI_INPUTBOX* box, HMI_INPUTBOX_TIMERFUNC func);
/* 设置用户自定义数据，用于自定义数据传递 */
HMI_API bool_t HMI_setInputBoxData(HMI_INPUTBOX* box, void* data);
/* 获取之前设置的用户自定义数据 */
HMI_API void* HMI_getInputBoxData(HMI_INPUTBOX* box);
/* 获取输入框所属的窗体 */
HMI_API HMI_WIDGET* HMI_getInputBoxParent(HMI_INPUTBOX* box);

/*
 * 提示框，用于实现消息提示
 */
HMI_DEFINE(MESSAGEBOX);
/* 消息提示框确认回调函数定义 */
typedef void(*HMI_MSGBOX_OKFUNC)(HMI_MESSAGEBOX* box);
/* 问询提示框确认回调函数定义 */
typedef void(*HMI_ASKBOX_OKFUNC)(HMI_MESSAGEBOX* box, bool_t ok);
/* 提示框的定时器回调函数 */
typedef void(*HMI_MESSAGEBOX_TIMERFUNC)(HMI_MESSAGEBOX* box);
/* 显示消息提示框 */
HMI_API HMI_MESSAGEBOX* HMI_showMsgBox(HMI_WIDGET* parent, const char* title, const char* text, HMI_MSGBOX_OKFUNC func);
/* 显示问询提示框 */
HMI_API HMI_MESSAGEBOX* HMI_showAskBox(HMI_WIDGET* parent, const char* title, const char* text, HMI_ASKBOX_OKFUNC func);
/* 关闭提示框，notice：是否通知回调（视为取消操作） */
HMI_API void HMI_closeMessageBox(HMI_MESSAGEBOX* box, bool_t notice);
/* 设置提示框的标题 */
HMI_API bool_t HMI_setMessageBoxTitle(HMI_MESSAGEBOX* box, const char* text);
/* 设置提示框的内容 */
HMI_API bool_t HMI_setMessageBoxText(HMI_MESSAGEBOX* box, const char* text);
/* 设置提示框的按钮文本 */
HMI_API bool_t HMI_setMessageBoxButton(HMI_MESSAGEBOX* box, uint32_t pos, const char* text);
/* 设置提示框的定时回调（定时精度1秒左右） */
HMI_API bool_t HMI_setMessageBoxTimer(HMI_MESSAGEBOX* box, HMI_MESSAGEBOX_TIMERFUNC func);
/* 设置用户自定义数据，用于自定义数据传递 */
HMI_API bool_t HMI_setMessageBoxData(HMI_MESSAGEBOX* box, void* data);
/* 获取之前设置的用户自定义数据 */
HMI_API void* HMI_getMessageBoxData(HMI_MESSAGEBOX* box);
/* 获取提示框所属的窗体 */
HMI_API HMI_WIDGET* HMI_getMessageBoxParent(HMI_MESSAGEBOX* box);

/* 设置面板灯 */
HMI_API bool_t HMI_setLamp(HMI_CONTEXT* context, int32_t index, bool_t value);
/* 驱动蜂鸣器，mode：驱动模式，目前只支持直驱：0。level：0关闭，>0鸣叫时长单位ms，-1一直鸣叫 */
HMI_API bool_t HMI_setBeep(HMI_CONTEXT* context, int32_t mode, int32_t level);
/* 设置背光，level：0息屏，1亮屏 */
HMI_API bool_t HMI_setBacklight(HMI_CONTEXT* context, int32_t level);
/* 设置超时退回主界面时间，sesc：单位秒，0表示不超时（默认） */
HMI_API bool_t HMI_setReturnTime(HMI_CONTEXT* context, uint32_t secs);
/* 手动请求返回主界面 */
HMI_API bool_t HMI_returnHome(HMI_CONTEXT* context);

/* HMI状态信息 */
typedef struct hmi_status {
	uint32_t status;
	uint32_t crc;
	uint32_t version;
	char desc[16];
} HMI_STATUS;
/* 
 * 获取状态信息，出错或参数无效返回-1，HMI超时未响应返回0，HMI正常且状态信息有效返回1或2（其中2表示最新状态，1表示状态较旧）
 * state：用于接收详细状态的数据缓存，如果不关心，为NULL
 */
HMI_API int32_t HMI_readStatus(HMI_CONTEXT* context, HMI_STATUS* state);

/* 
 * 在指定串口上启用HMI服务，可重复调用，以切换串口
 * 请所有界面元素构造完成后再调用此函数
 */
HMI_API bool_t HMI_openWithCom(HMI_CONTEXT* context, uint32_t com, int32_t level);

/*
* 在指定网络上启用HMI服务，可重复调用，以切换IP
* 请所有界面元素构造完成后再调用此函数
*/
HMI_API bool_t HMI_openWithNet(HMI_CONTEXT* context, const char* host, int32_t level);
/*
 * 运行一次HMI事件循环，调用者应当在HMI任务中循环调用此函数
 * delay：运行事件时是否进行延时等待（否则必须外部添加等待）
 */
HMI_API bool_t HMI_runOnce(HMI_CONTEXT* context, bool_t delay);

/* 获取默认HMI服务句柄 */
HMI_API HMI_CONTEXT* HMI_getDefaultContext(void);
/* 设置面板灯，使用默认的HMI服务，用于全局访问 */
HMI_API bool_t HMI_setDefaultLamp(int32_t index, bool_t value);
/* 驱动蜂鸣器，使用默认的HMI服务，用于全局访问，参数参见HMI_setBeep */
HMI_API bool_t HMI_setDefaultBeep(int32_t mode, int32_t level);
/* 驱动背光，使用默认的HMI服务，用于全局访问，参数参见HMI_setBacklight */
HMI_API bool_t HMI_setDefaultBacklight(int32_t level);
/* 设置超时返回主界面时间，使用默认的HMI服务，用于全局访问 */
HMI_API bool_t HMI_setDefaultReturnTime(uint32_t secs);
/* 手动请求返回主界面，使用默认的HMI服务，用于全局访问 */
HMI_API bool_t HMI_returnDefaultHome(void);
/* 获取HMI状态，使用默认的HMI服务，用于全局访问，参数参见HMI_readStatus */
HMI_API int32_t HMI_readDefaultStatus(HMI_STATUS* state);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _XH_HMI_H_ */

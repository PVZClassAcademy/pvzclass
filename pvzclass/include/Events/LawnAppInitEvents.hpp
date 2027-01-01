#pragma once
#include "DLLEvent.h"

namespace PVZEvent
{
	/// @brief 初始化开始事件
	/// @note 该事件是所有事件中触发时机最早的。
	/// @note 此时启动选项的解析尚未开始。
	/// @param 触发事件的 PVZApp
	class LawnAppInitStartEvent : public DLLEventTemplate<0x451880, 6, REG_ECX>
	{
	public:
		LawnAppInitStartEvent(int address) : DLLEventTemplate() { Init(address); };
		LawnAppInitStartEvent(const char* name) : DLLEventTemplate() { Init(name); };
		LawnAppInitStartEvent() : LawnAppInitStartEvent("onLawnAppInitStart") {};
	};
	/// @brief 初始化完成事件
	/// @param 触发事件的 PVZApp
	class LawnAppInitAfterEvent : public DLLEventTemplate<0x452292, 6, REG_EBP>
	{
	public:
		LawnAppInitAfterEvent(int address) : DLLEventTemplate() { Init(address); };
		LawnAppInitAfterEvent(const char* name) : DLLEventTemplate() { Init(name); };
		LawnAppInitAfterEvent() : LawnAppInitAfterEvent("onLawnAppInitAfter") {};
	};

	/// @brief 解析命令参数事件
	/// @note 每条命令参数都会单独触发一次该事件。
	/// @note 若只有命令参数名（如 -crash），则命令参数值会是空串
	/// @param 触发事件的 PVZApp，命令参数名（PVZString 形式），命令参数值（PVZString 形式）
	/// @return 是否执行原版的命令参数处理流程
	class HandleCmdLineEvent : public BoolDLLEventTemplate<0x4522E0, 5, 0x45230B, MEM_ESP_ADD(0x28), MEM_ESP_ADD(0x28), REG_ECX>
	{
	public:
		HandleCmdLineEvent(int address) : BoolDLLEventTemplate() { Init(address); };
		HandleCmdLineEvent(const char* name) : BoolDLLEventTemplate() { Init(name); };
		HandleCmdLineEvent() : HandleCmdLineEvent("onHandleCmdLine") {};
	};
}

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
}

#pragma once
#include "DLLEvent.h"

/// @brief IZ 中，获得脑子积分的事件
/// @param 触发事件的 IZBrain
class IZScoreBrainEvent : public DLLEventTemplate<0x42B8B3, 6, REG_EBX>
{
public:
	IZScoreBrainEvent(const char* str) : DLLEventTemplate() { Init(str); };
	IZScoreBrainEvent(int address) : DLLEventTemplate() { Init(address); };
	IZScoreBrainEvent() : DLLEventTemplate() { Init("onIZScoreBrain"); };
};

namespace PVZEvent
{
	/// @brief IZ 中，僵尸吃完脑子的事件
	/// @note 僵尸碾压脑子不会触发该事件
	/// @param 触发事件的 IZBrain，吃完脑子的 Zombie 
	class IZBrainEatenEvent : public DLLEventTemplate<0x42B9A0, 5, REG_EDI, REG_ESI>
	{
	public:
		IZBrainEatenEvent(const char* str) : DLLEventTemplate() { Init(str); };
		IZBrainEatenEvent(int address) : DLLEventTemplate() { Init(address); };
		IZBrainEatenEvent() : DLLEventTemplate() { Init("onIZBrainEaten"); };
	};
}
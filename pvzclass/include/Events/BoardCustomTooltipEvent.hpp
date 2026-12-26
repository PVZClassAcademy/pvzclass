#pragma once
#include "DLLEvent.h"

namespace PVZEvent
{
	/// @brief Board 更新描述事件
	/// @param 触发事件的 Board
	/// @return 是否使用原版的描述文本
	class BoardCustomTooltipEvent : public BoolDLLEventTemplate<0x40F25D, 5, 0x40EFBD, REG_ESI>
	{
	public:
		BoardCustomTooltipEvent(int address) : BoolDLLEventTemplate() { Init(address); };
		BoardCustomTooltipEvent(const char* name) : BoolDLLEventTemplate() { Init(name); };
		BoardCustomTooltipEvent() : BoardCustomTooltipEvent("onBoardCustomTooltip") {};
	};

	/// @brief Board 获取鼠标指针所在的物件后，更新悬浮提示事件
	/// @note 时机上落后于 BoardCustomTooltipEvent。若其对应的函数返回 false，则此事件不会被触发。
	/// @note 使用该事件设置悬浮提示时，你需要自行设置悬浮提示尺寸、可见度等属性。
	/// @param 触发事件的 Board，鼠标指针所在的物件（由 HitResult 表示）
	/// @return 是否使用原版的描述文本
	class BoardHitResultTooltipEvent : public DLLEvent
	{
	public:
		BoardHitResultTooltipEvent() : BoardHitResultTooltipEvent("GetSeedPacketDrawOffset") {};
		BoardHitResultTooltipEvent(const char* str) : BoardHitResultTooltipEvent(PVZ::Memory::GetProcAddress(str)) {};
		BoardHitResultTooltipEvent(int address)
		{
			hookAddress = 0x40F351;
			rawlen = 7;
			BYTE code[] =
			{
				PUSH_ESP,
				CALC_PTR_ESP_V(CALC_ADD, 0x34),
				PUSH_EBP,
				INVOKE(address),
				ADD_ESP(8),

				POPAD,
				TEST_AL_AL,
				JE(7),
				MOV_ECX(0x40EFBD),
				JMP_REG32(REG_ECX)
			};
			start(STRING(code));
		}
	};
}

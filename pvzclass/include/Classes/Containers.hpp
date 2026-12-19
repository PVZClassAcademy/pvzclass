#pragma once
#include "../../PVZ.h"
#include "TodAllocator.hpp"

namespace PVZ
{
	/// @brief int 链表的节点
	/// @see IntList
	class IntListNode : public BaseClass
	{
	public:
		IntListNode(uint32_t address) : BaseClass(address) {};
		/// @brief 当前节点存储的值
		INT_SIMPLE_PROPERTY(Value, 0);
		/// @brief 当前节点存储的值（视为无符号整数）
		T_SIMPLE_PROPERTY(uint32_t, UValue, 0);
		/// @brief 下一个节点
		T_SIMPLE_PROPERTY(IntListNode, Next, 4);
		/// @brief 上一个节点
		T_SIMPLE_PROPERTY(IntListNode, Prev, 8);
	};

	/// @brief int 链表
	class IntList : public BaseClass
	{
	public:
		IntList(uint32_t address) : BaseClass(address) {};
		/// @brief 头节点
		T_SIMPLE_PROPERTY(IntListNode, Head, 0);
		/// @brief 尾节点
		T_SIMPLE_PROPERTY(IntListNode, Tail, 4);
		/// @brief 节点数量
		INT_SIMPLE_PROPERTY(Size, 8);
		/// @brief 链表的内存空间分配器
		T_SIMPLE_PROPERTY(TodAllocator, Allocator, 12);
		/// @brief 在链表头添加元素
		/// @param val 元素
		void AddHead(int val);
		/// @brief 在链表尾添加元素
		/// @param val 元素
		void AddTail(int val);
		/// @brief 移除所有元素
		void RemoveAll();
	};

	/// @brief PVZ 内部每个元素占四字节的 vector。
	/// @tparam T int32_t、uint32_t 或可由地址构造的 BaseClass 指针包装类。
	/// @note 包装类只存储对象地址，容器不负责销毁所指对象。
	template<typename T>
	class PVZVector : public BaseClass
	{
		static_assert(std::is_same_v<T, int32_t> || std::is_same_v<T, uint32_t> ||
			(std::is_base_of_v<BaseClass, T> && std::is_constructible_v<T, uint32_t>),
			"PVZVector requires int32_t, uint32_t or a PVZ pointer wrapper");

	public:
		PVZVector(uint32_t address) : BaseClass(address) {}
		T_READONLY_PROPERTY(uint32_t, First, __get_First, 4);
		T_READONLY_PROPERTY(uint32_t, Last, __get_Last, 8);

		/// @brief 在 PVZ 中创建一个空的 vector。
		static PVZVector Make()
		{
			constexpr uint32_t pointers[3]{};
			const uint32_t address = Memory::AllocMemoryUnsafe(0, 16);
			Memory::WriteArrayUnsafe(address + 4, pointers, sizeof(pointers));
			return PVZVector(address);
		}

		/// @brief 释放容器在 PVZ 占用的内存空间。
		/// @attention 只有通过 Make 创建的 PVZVector 才应该使用该函数销毁。
		void Free()
		{
			Memory::Execute(AsmBuilder()
				.mov_reg_imm(REG_ESI, BaseAddress)
				.invoke(0x541590)
				.ret()
			);
			Memory::FreeMemory(BaseAddress);
		}

		/// @brief 判断该 vector 是否为空
		/// @return 该 vector 是否为空
		bool is_empty() { return size() == 0; }

		/// @brief 获取元素数量
		size_t size()
		{
			const uint32_t first = First;
			return first ? (Last - first) / sizeof(uint32_t) : 0;
		}
		
		/// @brief 在末尾添加一个元素
		/// @param val 添加的元素
		void push_back(T val)
		{
			if constexpr (std::is_base_of_v<BaseClass, T>)
				Memory::WriteMemoryUnsafe<uint32_t>(Memory::Variable, val.GetBaseAddress());
			else
				Memory::WriteMemoryUnsafe<T>(Memory::Variable, val);

			Memory::Execute(AsmBuilder()
				.mov_reg_imm(REG_EBX, Memory::Variable)
				.mov_reg_imm(REG_ESI, BaseAddress)
				.invoke(0x5415C0)
				.ret()
			);
		}

		void pop_back()
		{
			const uint32_t first = First, last = Last;
			if (first && last > first)
				Memory::WriteMemoryUnsafe<uint32_t>(BaseAddress + 8, last - 4);
		}

		/// @brief 直接读取指定元素，不检查上下界。
		T get(int index)
		{
			return T(Memory::ReadMemory<uint32_t>(First + index * sizeof(uint32_t)));
		}

		/// @brief 获取指定下标的值
		/// @param 下标
		/// @note 与重载的 [] 不同，该函数的读取不会检查上下界
		/// @return 对应的值
		T operator[](int index)
		{
			const uint32_t value = Memory::Execute(AsmBuilder()
				.mov_reg_imm(REG_EBX, Memory::Variable)
				.mov_reg_imm(REG_EDI, index)
				.mov_reg_imm(REG_ESI, BaseAddress)
				.invoke(0x541960)
				.mov_mem_reg(Memory::Variable, REG_EAX)
				.ret()
			);
			return T(value);
		}

		/// @brief 调整容量，使其包含指定数量的元素
		/// @param count 元素数
		void resize(int count)
		{
			Memory::Execute(AsmBuilder()
				.push_imm32(count)
				.mov_reg_imm(REG_EAX, BaseAddress)
				.invoke(0x59C2C0)
				.ret()
			);
		}
	};

	using IntVector = PVZVector<int32_t>;

	/// @brief 键类型与值类型均为字符串的 map。
	/// @see PVZString
	class StringStringMap : public BaseClass
	{
	public:
		StringStringMap() = default;
		explicit StringStringMap(uint32_t address) : BaseClass(address) {};

		/// @brief 在 PVZ 主程序中创建一个字符串到字符串的 map
		/// @note 以此法创建的 map 需要使用 Free() 销毁，否则会造成内存泄露。
		/// @return 创建的 map
		static StringStringMap Make();
		/// @brief 释放该 map 在 PVZ 占用的内存空间
		void Free();
		/// @brief 向 map 插入一个键值对
		/// @param key 键
		/// @param value 值
		/// @return 是否成功插入。若 map 中的键已有对应的值，则插入失败。
		bool Insert(PVZString key, PVZString value);
	};

	/// @brief 将给定字符串中所有用一对百分号包裹的部分作为键，并用键值对 map 中对应的值取代。
	/// @param def_map 存放键值对的 map
	/// @note 若没有对应的键，则会直接清除
	/// @return 转换后的字符串
	PVZString Evaluate(PVZString str, StringStringMap def_map);
}

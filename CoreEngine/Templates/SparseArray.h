#pragma once
#include <Core/includes/Base.h>
#include <Templates/BitArray.h>

template <typename T, typename Alloc = std::allocator<T>> class SparseArray
{
public:

	SparseArray() = default;

	void Add(const T& Value)
	{
		int64 IndexZeroBit = MaskFillCells.FirstZeroBit();
		if (IndexZeroBit == -1)
		{
			Data.push_back(Value);
			MaskFillCells.Add(true);
			return;
		}

		Data[IndexZeroBit] = Value;
		MaskFillCells[IndexZeroBit] = true;
	}

	void RemoveBack()
	{
		Data.pop_back();
		MaskFillCells.RemoveBack();
	}

	void RemoveAt(const uint64 Index)
	{
		if (Index >= Data.size())
		{
			return;
		}

		MaskFillCells[Index] = false;
	}

	bool Compact()
	{
		if (!MaskFillCells.ContainZeroBit())
		{
			return false;
		}

		while (MaskFillCells.ContainZeroBit())
		{
			int64 IndexZeroBit = MaskFillCells.FirstZeroBit();
			int64 IndexOneBit = MaskFillCells.FirstOneBit(IndexZeroBit);

			if (IndexOneBit == -1) break;

			if constexpr (std::is_move_assignable_v<T>)
			{
				Data[IndexZeroBit] = std::move(Data[IndexOneBit]);
			}
			else
			{
				Data[IndexZeroBit] = Data[IndexOneBit];
				Data[IndexOneBit] = T();
			}

			MaskFillCells[IndexZeroBit] = true;
			MaskFillCells[IndexOneBit] = false;
		}

		const uint64 NewSize = MaskFillCells.FirstZeroBit();

		Data.resize(NewSize);
		MaskFillCells.Resize(NewSize);
	}

	T& operator[](const uint64 Index) const
	{
		return Data[Index];
	}

	T& At(const uint64 Index) const
	{
		CORE_UNASSERT(Index >= Data.size(), "SparseArray index out of range");
		return Data[Index];
	}

	bool IsValidIndex(const uint64 Index) const
	{
		return MaskFillCells[Index];
	}

private:

	DArray<T, Alloc> Data;
	BitArray MaskFillCells;
};

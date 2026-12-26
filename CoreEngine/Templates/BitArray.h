#pragma once
#include <Core/includes/Base.h>
#include <Math/includes/Math.h>

using ByteCluster = uint64;
class BitArrayIterator;
class ConstBitArrayIterator;

struct BitReference
{
public:

	BitReference(ByteCluster& data, ByteCluster mask) : Data(data), Mask(mask)
	{
	}

	operator bool() const
	{
		return (Data & Mask) != 0;
	}

	BitReference& operator=(const bool Value)
	{
		if (Value)
		{
			Data |= Mask;
		}
		else
		{
			Data &= ~Mask;
		}
		return *this;
	}

	BitReference& operator=(const BitReference& other)
	{
		return *this = static_cast<bool>(other);
	}

private:

	ByteCluster& Data;
	ByteCluster Mask;
};

struct ConstBitReference
{
public:

	ConstBitReference(const ByteCluster& data, ByteCluster mask) : Data(data), Mask(mask)
	{
	}

	operator bool() const
	{
		return (Data & Mask) != 0;
	}

private:

	const ByteCluster& Data;
	ByteCluster Mask;
};

class BitArray
{
public:

	BitArray() = default;
	virtual ~BitArray() = default;
	BitArray(const uint64 Size)
	{
		Resize(Size);
	}

	BitArray(const uint64 Size, const bool Value)
	{
		Resize(Size);

		if (Value)
		{
			for (uint64 i = 0; i < Words.size(); ++i)
			{
				if ((i + 1) * SizeClusterBit() <= Size)
				{
					Words[i] = ~static_cast<ByteCluster>(0);
				}
				else
				{
					const uint32 Shift = SizeClusterBit() - (Size % SizeClusterBit());
					Words[i] = SafeShiftRight((~static_cast<ByteCluster>(0)), Shift);
				}
			}
		}
	}

public:

	void Add(const bool Value)
	{
		if ((Words.size() * SizeClusterBit()) <= SizeBits)
		{
			Words.push_back(0);
		}

		if (Value)
		{
			Words[Words.size() - 1] |= SafeShiftLeft(static_cast<ByteCluster>(1), SizeBits % SizeClusterBit());
		}
		else
		{
			Words[Words.size() - 1] &= ~SafeShiftLeft(static_cast<ByteCluster>(1), SizeBits % SizeClusterBit());
		}
		++SizeBits;
	}

	void RemoveBack()
	{
		if (SizeBits == 0)
		{
			return;
		}

		--SizeBits;

		if (SizeBits % SizeClusterBit() == 0)
		{
			Words.pop_back();
		}
	}

	void Resize(const uint64 Size)
	{
		if (Size > SizeBits && SizeBits % SizeClusterBit() != 0)
		{
			Words.back() &= SafeShiftRight(~static_cast<ByteCluster>(0), SizeClusterBit() - SizeBits % SizeClusterBit());
		}

		Words.resize((Size / SizeClusterBit()) + (Size % SizeClusterBit() != 0), 0);
		SizeBits = Size;
	}

	BitReference operator[](const int64 Index)
	{
		CORE_UNASSERT(Index < 0 || Index >= SizeBits, "BitArray index out of range");

		return BitReference(Words[Index / SizeClusterBit()], SafeShiftLeft(static_cast<ByteCluster>(1), Index % SizeClusterBit()));
	}

	ConstBitReference operator[](const int64 Index) const
	{
		CORE_UNASSERT(Index < 0 || Index >= SizeBits, "BitArray index out of range");

		return ConstBitReference(Words[Index / SizeClusterBit()], SafeShiftLeft(static_cast<ByteCluster>(1), Index % SizeClusterBit()));
	}

	int64 FirstZeroBit(const uint64 BeginFindIndex = 0) const
	{
		if (Words.empty()) return -1;

		uint64 Offset = BeginFindIndex % SizeClusterBit();
		for (uint64 i = BeginFindIndex / SizeClusterBit(); i < Words.size(); ++i)
		{
			/*if ((i + 1) * SizeClusterBit() >= SizeBits)
			{
				if ((i)*SizeClusterBit() >= SizeBits)
				{
					return -1;
				}
			}*/
			ByteCluster Word = Words[i];

			if (Offset != 0)
			{
				Word = SafeShiftRight(~static_cast<ByteCluster>(0), SizeClusterBit() - Offset % SizeClusterBit()) | Word;
				Offset = static_cast<ByteCluster>(0);
			}

			if (Word != (~static_cast<ByteCluster>(0)))
			{
				const int64 ByteCluster = (i != 0) ? i * SizeClusterBit() : 0;
				const int64 IndexZeroBit = ByteCluster + Math::FirstZeroBit(Word);
				if (IndexZeroBit > SizeBits - 1) break;

				return IndexZeroBit;
			}
		}
		return -1;
	}

	int64 FirstOneBit(const uint64 BeginFindIndex = 0) const
	{
		if (Words.empty()) return -1;

		uint64 Offset = BeginFindIndex % SizeClusterBit();

		for (uint64 i = BeginFindIndex / SizeClusterBit(); i < Words.size(); ++i)
		{
			/*if ((i + 1) * SizeClusterBit() >= SizeBits)
			{
				if ((i)*SizeClusterBit() >= SizeBits)
				{
					return -1;
				}
			}*/
			ByteCluster Word = Words[i];

			if (Offset != 0)
			{
				Word = SafeShiftLeft(~static_cast<ByteCluster>(0), Offset % SizeClusterBit()) & Word;
				Offset = static_cast<ByteCluster>(0);
			}

			if (Word != static_cast<ByteCluster>(0))
			{
				const int64 ByteCluster = (i != 0) ? i * SizeClusterBit() : 0;
				const int64 IndexZeroBit = ByteCluster + Math::FirstZeroBit(~Word);
				if (IndexZeroBit > SizeBits - 1) break;

				return IndexZeroBit;
			}
		}
		return -1;
	}

	bool ContainZeroBit() const
	{
		for (uint64 i = 0; i < Words.size(); ++i)
		{
			if ((i + 1) * SizeClusterBit() <= SizeBits)
			{
				if (Words[i] != (~static_cast<ByteCluster>(0)))
				{
					return true;
				}
			}
			else
			{
				const uint64 Mask = SafeShiftRight(~static_cast<ByteCluster>(0), SizeClusterBit() - SizeBits % SizeClusterBit());
				if ((Mask & Words[i]) != Mask)
				{
					return true;
				}
			}
		}
		return false;
	}

	void SetAll(const bool Value)
	{
		for (uint64 i = 0; i < Words.size(); i++)
		{
			if ((i + 1) * SizeClusterBit() <= SizeBits)
			{
				Words[i] = Value ? ~static_cast<ByteCluster>(0) : 0;
			}
			else
			{
				Words[i] = Value ? SafeShiftRight(~static_cast<ByteCluster>(0), SizeClusterBit() - (SizeBits % SizeClusterBit())) : 0;
			}
		}
	}

	BitArrayIterator begin();
	BitArrayIterator end();
	ConstBitArrayIterator begin() const;
	ConstBitArrayIterator end() const;
	ConstBitArrayIterator cbegin() const;
	ConstBitArrayIterator cend() const;

	uint64 Size() const
	{
		return SizeBits;
	}

	bool IsEmpty() const
	{
		return SizeBits == 0;
	}

	bool IsValidIndex(const uint64 Index) const
	{
		return Index < SizeBits;
	}

	void Reset()
	{
		Words.clear();
		SizeBits = 0;
	}

	void Empty()
	{
		Reset();
		Words.shrink_to_fit();
	}

	bool operator==(const BitArray& other) const
	{
		if (SizeBits != other.SizeBits)
		{
			return false;
		}
		for (uint64 i = 0; i < Words.size(); ++i)
		{
			if ((i + 1) * SizeClusterBit() > SizeBits)
			{
				ByteCluster Mask = SafeShiftRight(~static_cast<ByteCluster>(0), SizeClusterBit() - (SizeBits % SizeClusterBit()));
				if ((Words[i] & Mask) != (other.Words[i] & Mask))
				{
					return false;
				}
			}
			else if (Words[i] != other.Words[i])
			{
				return false;
			}
		}
		return true;
	}

	bool operator!=(const BitArray& other) const
	{
		return !(*this == other);
	}

private:

	uint64 SizeClusterBit() const
	{
		return SizeOfCluster() * 8;
	}

	uint64 SizeOfCluster() const
	{
		return sizeof(ByteCluster);
	}

	ByteCluster SafeShiftRight(const ByteCluster Value, const uint32 Shift) const
	{
		if (Shift >= SizeClusterBit())
		{
			return 0;
		}
		return Value >> Shift;
	}

	ByteCluster SafeShiftLeft(const ByteCluster Value, const uint32 Shift) const
	{
		if (Shift >= SizeClusterBit())
		{
			return 0;
		}
		return Value << Shift;
	}

private:

	DArray<ByteCluster> Words;
	uint64 SizeBits = 0;
};

class BitArrayIterator
{
public:

	BitArrayIterator(BitArray& arr, const uint64 Index) : Arr(arr), Index(Index)
	{
	}
	BitArrayIterator& operator++()
	{
		++Index;
		return *this;
	}

	bool operator!=(const BitArrayIterator& other) const
	{
		return !this->operator==(other);
	}

	bool operator==(const BitArrayIterator& other) const
	{
		return Index == other.Index && &Arr == &other.Arr;
	}

	BitReference operator*() const
	{
		return Arr[Index];
	}

private:

	BitArray& Arr;
	uint64 Index;
};

class ConstBitArrayIterator
{
public:

	ConstBitArrayIterator(const BitArray& arr, const uint64 Index) : Arr(arr), Index(Index)
	{
	}
	ConstBitArrayIterator& operator++()
	{
		++Index;
		return *this;
	}

	bool operator!=(const ConstBitArrayIterator& other) const
	{
		return !this->operator==(other);
	}

	bool operator==(const ConstBitArrayIterator& other) const
	{
		return Index == other.Index && &Arr == &other.Arr;
	}

	ConstBitReference operator*() const
	{
		return Arr[Index];
	}

private:

	const BitArray& Arr;
	uint64 Index;
};

inline BitArrayIterator BitArray::begin()
{
	return BitArrayIterator(*this, 0);
}

inline BitArrayIterator BitArray::end()
{
	return BitArrayIterator(*this, SizeBits);
}

inline ConstBitArrayIterator BitArray::begin() const
{
	return ConstBitArrayIterator(*this, 0);
}

inline ConstBitArrayIterator BitArray::end() const
{
	return ConstBitArrayIterator(*this, SizeBits);
}

inline ConstBitArrayIterator BitArray::cbegin() const
{
	return begin();
}

inline ConstBitArrayIterator BitArray::cend() const
{
	return end();
}

#pragma once
#include <glm/glm.hpp>
#include <Math/includes/Vector.h>

#define NEAR_TO_ZERO_FLOAT 1e-6f
#define NEAR_TO_ZERO_DOUBLE 1e-9

namespace Math
{
	template <class T1, class T2 = T1, class T3 = T1> static inline T1 Clamp(T1 current, T2 min, T3 max)
	{
		return current < min ? min : current > max ? max : current;
	}

	template <class T1, class T2 = T1, class T3 = T1> static inline bool InRange(T1 current, T2 min, T3 max, bool inclusive = true)
	{
		if (inclusive)
		{
			return min <= current && current <= max;
		}

		return min < current && current < max;
	}

	template <class T1, class T2 = T1> static inline T1& Select(bool isA, const T1& A, const T2& B)
	{
		return isA ? A : B;
	}

	static inline float ToRadian(float degrees)
	{
		return glm::radians(degrees);
	}

	static inline double ToRadian(double degrees)
	{
		return glm::radians(degrees);
	}

	static inline FVector ToRadianVector(const FVector& degrees)
	{
		return FVector(ToRadian(degrees.GetX()), ToRadian(degrees.GetY()), ToRadian(degrees.GetZ()));
	}

	static inline float ToDegrees(float radian)
	{
		return glm::degrees(radian);
	}

	static inline FVector ToDegreesVector(const FVector& radian)
	{
		return FVector(ToDegrees(radian.GetX()), ToDegrees(radian.GetY()), ToDegrees(radian.GetZ()));
	}

	static inline double ToDegrees(double radian)
	{
		return glm::degrees(radian);
	}

	static bool LikelyRadians(const FVector& v)
	{
		// Если компоненты ? 2? (?6.283), скорее всего радианы

		const float TWO_PI = 2.0f * 3.14159265358979323846f;
		return (fabs(v.GetX()) <= TWO_PI) && (fabs(v.GetY()) <= TWO_PI) && (fabs(v.GetZ()) <= TWO_PI);
	}

	template <class T> static inline const T& Min(const T& Left, const T& Right)
	{
		return std::min(Left, Right);
	}
	template <class T> static inline T& Min(T& Left, T&& Right)
	{
		return std::min(Left, Right);
	}

	template <class T> static inline const T& Max(const T& Left, const T& Right)
	{
		return std::max(Left, Right);
	}
	template <class T> static inline T Max(T& Left, T&& Right)
	{
		return std::max(Left, Right);
	}

	static float NearFloatZero()
	{
		return NEAR_TO_ZERO_FLOAT;
	}

	static float NearDoubleZero()
	{
		return NEAR_TO_ZERO_DOUBLE;
	}

	static uint32 FirstZeroBit(const uint32 Value)
	{
		uint32 Mask = ~Value;

#ifdef _MSC_VER
		unsigned long index = 0;
		_BitScanForward(&index, Mask);
		return static_cast<uint32>(index);
#elif defined(__GNUC__) || defined(__clang__)
		return __builtin_ctz(Mask);
#else
		uint32 index = 0;

		while ((mask & 1u) == 0)
		{
			mask >>= 1;
			++index;
		}

		return index;
#endif
	}

#ifdef _WIN64

	static uint64 FirstZeroBit(const uint64 Value)
	{
		uint64 Mask = ~Value;

#ifdef _MSC_VER
		unsigned long index = 0;
		_BitScanForward64(&index, Mask);
		return static_cast<uint64>(index);
#elif defined(__GNUC__) || defined(__clang__)
		return __builtin_ctzll(Mask);
#else
		uint64 index = 0;

		while ((mask & 1u) == 0)
		{
			mask >>= 1;
			++index;
		}

		return index;
#endif
	}
#endif
}; // namespace Math

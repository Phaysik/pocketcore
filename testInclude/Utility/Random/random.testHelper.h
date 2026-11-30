/*! @file random.testHelper.h
	@brief Header file for running tests for Randomness.
	@date 11/30/2026
	@since 0.12.51
	@version 0.12.57
	@author Matthew Moore
*/

#ifndef TEST_INCLUDE_UTILITY_RANDOM_TEST_HELPER_H
#define TEST_INCLUDE_UTILITY_RANDOM_TEST_HELPER_H

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <vector>

#include "Core/attributeMacros.h"

namespace PocketCore::Testing
{
	template <typename TypeValue>
	struct FixedRandom
	{
		public:
			ATTR_NODISCARD TypeValue operator()(TypeValue /* min */, TypeValue /* min */) const noexcept
			{
				return mValue;
			}

		public:
			// NOLINTBEGIN(misc-non-private-member-variables-in-classes,cppcoreguidelines-non-private-member-variables-in-classes)
			TypeValue mValue;
			// NOLINTEND(misc-non-private-member-variables-in-classes,cppcoreguidelines-non-private-member-variables-in-classes)
	};

	template <typename TypeValue>
	struct SequenceRandom
	{
		public:
			SequenceRandom(std::initializer_list<TypeValue> init) : mValues(init) {}

			TypeValue operator()(TypeValue /*min*/, TypeValue /*max*/)
			{
				if (mCalls >= mValues.size())
				{
					throw std::out_of_range("SequenceRandom exhausted");
				}

				return mValues[mCalls++];
			}

			ATTR_NODISCARD std::size_t calls() const noexcept
			{
				return mCalls;
			}

		public:
			// NOLINTBEGIN(misc-non-private-member-variables-in-classes,cppcoreguidelines-non-private-member-variables-in-classes)
			std::vector<TypeValue> mValues;
			std::size_t mCalls{0};
			// NOLINTEND(misc-non-private-member-variables-in-classes,cppcoreguidelines-non-private-member-variables-in-classes)
	};
} // namespace PocketCore::Testing

#endif

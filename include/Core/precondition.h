/*! @file precondition.h
	@brief Contains utilities for enforcing function preconditions
	@date 11/29/2026
	@since 0.12.57
	@version 0.12.57
	@author Matthew Moore
*/

#ifndef INCLUDE_CORE_PRECONDITION_H
#define INCLUDE_CORE_PRECONDITION_H

#include <cstdlib>
#include <print>
#include <source_location>

#include "Core/attributeMacros.h"

namespace PocketCore::Core
{
	/*! @brief Reports a failed precondition and terminates the program
		@param[in] expression The string representation of the failed precondition
		@param[in] location The source location where the precondition was evaluated
		@note This function is intended to be called by @ref precondition when a precondition fails.
		@since 0.12.57
		@version 0.12.57
	*/
	ATTR_NORETURN ATTR_COLD ATTR_NOINLINE inline void preconditionFailure(const char *const expression,
																		  const std::source_location location) noexcept
	{
		std::println(stderr,
					 "Precondition failed: {}\n"
					 "  Function: {}\n"
					 "  File: {}\n"
					 "  Line: {}",
					 expression, location.function_name(), location.file_name(), location.line());
		std::abort();
	}

	/*! @brief Enforces a precondition, terminating the program if the condition is not satisfied
		@param[in] condition The condition that must be satisfied
		@param[in] expression The string representation of the condition
		@param[in] location The source location where the precondition is evaluated
		@note A failed precondition during constant evaluation prevents the expression from being a constant expression.
		@since 0.12.57
		@version 0.12.57
	*/
	constexpr void precondition(const bool condition, const char *const expression,
								const std::source_location location = std::source_location::current()) noexcept
	{
		if (!condition)
		{
			ATTR_UNLIKELY
			{
				preconditionFailure(expression, location);
			}
		}
	}
} // namespace PocketCore::Core

#if ATTR_ONLY_CLANG
	#pragma clang diagnostic push
	#pragma clang diagnostic ignored "-Wunused-macros"
#endif

/*! @brief Evaluates a precondition and reports the failed expression and source location
	@param[in] ... The condition that must be satisfied
	@since 0.12.57
	@version 0.12.57
*/
#define PC_PRECONDITION(...) ::PocketCore::Core::precondition((__VA_ARGS__), #__VA_ARGS__)

#if ATTR_ONLY_CLANG
	#pragma clang diagnostic pop
#endif

#endif

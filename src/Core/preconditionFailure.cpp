/*! @file preconditionFailure.cpp
	@brief Contains the implementation of the precondition failure reporting function
	@date 12/04/2026
	@since 0.12.61
	@version 0.12.61
	@author Matthew Moore
*/

#include <cstdlib>
#include <print>

#include "Core/precondition.h"

namespace PocketCore::Core
{
	void preconditionFailure(const char *const expression, const std::source_location location) noexcept
	{
		std::println(stderr,
					 "Precondition failed: {}\n"
					 "  Function: {}\n"
					 "  File: {}\n"
					 "  Line: {}",
					 expression, location.function_name(), location.file_name(), location.line());
		std::abort();
	}
} // namespace PocketCore::Core
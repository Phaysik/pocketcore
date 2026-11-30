/*! @file builtinStatusID.h
	@brief Defines identifiers for statuses compiled into PocketCore.
	@date 11/30/2026
	@since 0.7.0
	@version 0.12.58
	@author Matthew Moore
*/

#ifndef INCLUDE_STATUS_BUILTIN_STATUS_ID_H
#define INCLUDE_STATUS_BUILTIN_STATUS_ID_H

#include <utility>

#include "Core/attributeMacros.h"
#include "Core/typedefs.h"

#include "statusID.h"

namespace PocketCore::Status
{
	using PocketCore::Core::ub;

	/*! @enum BuiltinStatusID
		@showenumvalues
		@brief Names the statuses provided by PocketCore itself.
		@details This closed enum is only a catalog of built-in statuses. Runtime state and user-facing APIs use the open @ref StatusID
	   type.
		@note All enum values must be handled exhaustively when registering built-in metadata.
		@date 09/28/2026
		@since 0.7.0
		@version 0.12.45
		@author Matthew Moore
	*/
	enum class BuiltinStatusID : ub
	{
		None,
		Paralysis,
		Burn,
		Sleep,
		Freeze,
		Poison,
		Toxic,
		Autotomize,
		AquaRing,
		FinalStatus,
	};

	/*! @brief Converts a built-in catalog value to its stable registry identifier.
		@param[in] builtinStatusID The built-in status to convert.
		@return The corresponding open status identifier.
		@since 0.7.0
		@version 0.12.51
	*/
	ATTR_NODISCARD constexpr StatusID toStatusID(const BuiltinStatusID builtinStatusID) noexcept
	{
		return StatusID{std::to_underlying(builtinStatusID)};
	}

	/*! @brief The stable identifier representing no status. */
	inline constexpr StatusID EMPTY_STATUS_ID{toStatusID(BuiltinStatusID::None)};
} // namespace PocketCore::Status

#endif

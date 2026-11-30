/*! @file builtInTypeID.h
	@brief Declares the canonical enumeration of Pokemon elemental types.
	@date 11/30/2026
	@since 0.9.2
	@version 0.12.58
	@author Matthew Moore
*/

#ifndef INCLUDE_TYPES_TYPES_H
#define INCLUDE_TYPES_TYPES_H

#include <utility>

#include "Configuration/constants.h"
#include "Core/attributeMacros.h"
#include "Core/typedefs.h"

#include "typeID.h"

namespace PocketCore::Type
{
	using PocketCore::Configuration::MAX_TYPES_PER_POKEMON;
	using PocketCore::Core::ub;

	/*! @enum Types
		@showenumvalues
		@brief Enumerates all supported elemental type categories.
		@details Values map to compact, stable identifiers used by type metadata, move metadata, and type-effectiveness calculations.
		@note The underlying type is @ref PocketCore::Core::ub to minimize storage overhead.
		@date 09/10/2026
		@since 0.4.0
		@version 0.12.20
		@author Matthew Moore
	*/
	enum class BuiltinTypeID : ub
	{
		None,
		Normal,
		Fire,
		Water,
		Electric,
		Grass,
		Ice,
		Fighting,
		Poison,
		Ground,
		Flying,
		Psychic,
		Bug,
		Rock,
		Ghost,
		Dragon,
		Dark,
		Steel,
		Fairy,
		Stellar,
		FinalType,
	};

	static_assert(MAX_TYPES_PER_POKEMON < std::to_underlying(BuiltinTypeID::FinalType));

	/*! @brief Converts a built-in type catalog value to its stable registry identifier.
		@param[in] builtinType The built-in type to convert.
		@return The corresponding open type identifier.
		@since 0.4.0
		@version 0.12.51
	*/
	ATTR_NODISCARD constexpr TypeID toTypeID(const BuiltinTypeID builtinType) noexcept
	{
		return TypeID{std::to_underlying(builtinType)};
	}

	/*! @brief The identifier used for an unassigned Pokemon type slot. */
	inline constexpr TypeID EMPTY_TYPE_ID{toTypeID(BuiltinTypeID::None)};
} // namespace PocketCore::Type

#endif

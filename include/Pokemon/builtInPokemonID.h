/*! @file builtinPokemonID.h
	@brief Defines identifiers for pokemons compiled into PocketCore.
	@date 11/30/2026
	@since 0.11.6
	@version 0.12.58
	@author Matthew Moore
*/

#ifndef INCLUDE_POKEMON_BUILTIN_POKEMON_ID_H
#define INCLUDE_POKEMON_BUILTIN_POKEMON_ID_H

#include <utility>

#include "Core/attributeMacros.h"
#include "Core/typedefs.h"

#include "pokemonID.h"

namespace PocketCore::Pokemon
{
	using PocketCore::Core::ub;

	/*! @enum BuiltinPokemonID
		@showenumvalues
		@brief Names the pokemons provided by PocketCore itself.
		@details This closed enum is only a catalog of built-in pokemons. Runtime state and user-facing APIs use the open @ref PokemonID
	   type.
		@note All enum values must be handled exhaustively when registering built-in metadata.
		@date 11/16/2026
		@since 0.11.6
		@version 0.12.56
		@author Matthew Moore
	*/
	enum class BuiltinPokemonID : ub
	{
		None,
		Bulbasaur,
		Ivysaur,
		Venusaur,
		Charmander,
		Charmeleon,
		Charizard,
		Squirtle,
		Wartortle,
		Blastoise,

		Ditto,	  // 132
		Garchomp, // 447

		FinalPokemon,
	};

	/*! @brief Converts a built-in catalog value to its stable registry identifier.
		@param[in] builtinPokemonID The built-in pokemon to convert.
		@return The corresponding open pokemon identifier.
		@since 0.11.6
		@version 0.12.51
	*/
	ATTR_NODISCARD constexpr PokemonID toPokemonID(const BuiltinPokemonID builtinPokemonID) noexcept
	{
		return PokemonID{std::to_underlying(builtinPokemonID)};
	}

	/*! @brief The stable identifier representing no pokemon. */
	inline constexpr PokemonID EMPTY_POKEMON_ID{toPokemonID(BuiltinPokemonID::None)};
} // namespace PocketCore::Pokemon

#endif

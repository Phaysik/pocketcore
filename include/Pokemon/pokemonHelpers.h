/*! @file pokemonHelpers.h
	@brief Houses free functions that aide in handling pokemon.
	@date 11/30/2026
	@since 0.12.28
	@version 0.12.58
	@author Matthew Moore
*/

#ifndef INCLUDE_POKEMON_POKEMON_HELPERS_H
#define INCLUDE_POKEMON_POKEMON_HELPERS_H

#include <algorithm>
#include <array>
#include <concepts>
#include <expected>
#include <span>
#include <unordered_set>

#include "Ability/abilityID.h"
#include "Battle/battleRandomSources.h"
#include "Configuration/constants.h"
#include "Core/attributeMacros.h"
#include "Item/itemID.h"
#include "Learnset/learnsetMeta.h"
#include "Move/builtInMoveID.h"
#include "Move/moveID.h"
#include "Nature/natureID.h"
#include "Pokemon/pokemonEncounter.h"
#include "Pokemon/pokemonMeta.h"
#include "Registry/abilityRegistry.h"
#include "Registry/itemRegistry.h"
#include "Registry/moveRegistry.h"
#include "Registry/natureRegistry.h"
#include "Registry/registryProvider.h"
#include "Validation/Ability/abilityError.h"
#include "Validation/Item/itemError.h"
#include "Validation/Move/moveError.h"
#include "Validation/Nature/natureError.h"
#include "Validation/Pokemon/pokemonError.h"

#include "pokemon.h"
#include "pokemonInstantiationContext.h"
#include "pokemonMeta.h"
#include "pokemonStats.h"

namespace PocketCore::Pokemon
{
	using PocketCore::Ability::AbilityID;
	using PocketCore::Ability::EMPTY_ABILITY_ID;
	using PocketCore::Battle::BattleRandomSources;
	using PocketCore::Configuration::MAX_ABILITIES_PER_POKEMON;
	using PocketCore::Configuration::MAX_ITEMS_PER_POKEMON;
	using PocketCore::Configuration::MAX_MOVES_PER_POKEMON;
	using PocketCore::Configuration::MAX_NATURES_PER_POKEMON;
	using PocketCore::Item::EMPTY_ITEM_ID;
	using PocketCore::Item::ItemID;
	using PocketCore::Learnset::LearnsetMeta;
	using PocketCore::Move::EMPTY_MOVE_ID;
	using PocketCore::Move::MoveID;
	using PocketCore::Nature::EMPTY_NATURE_ID;
	using PocketCore::Nature::NatureID;
	using PocketCore::Registry::Ability::AbilityRegistry;
	using PocketCore::Registry::Item::ItemRegistry;
	using PocketCore::Registry::Move::MoveRegistry;
	using PocketCore::Registry::Nature::NatureRegistry;
	using PocketCore::Registry::RegistryProvider;
	using PocketCore::Validation::Ability::AbilityError;
	using PocketCore::Validation::Item::ItemError;
	using PocketCore::Validation::Move::MoveError;
	using PocketCore::Validation::Nature::NatureError;
	using PocketCore::Validation::Pokemon::PokemonError;

	inline constexpr PokemonAbilityEntry DEFAULT_ABILITY_REPLACEMENT_VALUE{.mAbilityID = EMPTY_ABILITY_ID};

	/*! @brief Writes a Pokemon with stable identifier names resolved from runtime registries.
		@details Ability, item, type, status, and move identifiers are printed with their registered names. Missing registry entries are
		   printed as `<unregistered>`.
		@param[in,out] outStream The stream receiving the formatted Pokemon state.
		@param[in] pokemon The Pokemon whose state is printed.
		@param[in] registryProvider The registries used to resolve stable identifier names. Its registry pointers may be nullptr.
		@return The supplied stream after writing the complete representation.
		@since 0.11.2
		@version 0.12.53
	*/
	std::ostream &printPokemonWithNames(std::ostream &outStream, const Pokemon &pokemon, const RegistryProvider &registryProvider);

	/*! @brief Removes duplicate non-sentinel IDs and moves empty slots to the end of the array.
		@details Preserves the first occurrence of each non-sentinel ID, replaces later duplicates with @p noID, and compacts
		the retained IDs to the front, filling the remaining slots with @p noID. Retained IDs keep their original relative order, but their
	   positions may change. Existing sentinel entries also move to the end. Does not validate IDs against a registry.
		@tparam ID One of @ref PocketCore::Item::ItemID, @ref PocketCore::Ability::AbilityID, @ref PocketCore::Move::MoveID, or
		@ref PocketCore::Nature::NatureID.
		@tparam N The number of slots in the array; zero is supported.
		@param[in] noID The sentinel representing an empty slot for the selected ID type.
		@param[in,out] validIDs The caller-owned array modified in place to contain unique non-sentinel IDs followed by sentinel entries;
		no reference to it is retained after the call.
		@since 0.12.51
		@version 0.12.51
	*/
	template <typename ID, std::size_t N>
		requires std::same_as<ID, ItemID> || std::same_as<ID, AbilityID> || std::same_as<ID, MoveID> || std::same_as<ID, NatureID>
	void replaceDuplicatesWithNoID(const ID noID, std::array<ID, N> &validIDs)
	{
		// Remove duplicate entries
		std::unordered_set<ID> seenIDs;

		std::ranges::replace_if(
			validIDs, [&seenIDs, &noID](const ID elemID) { return elemID != noID && !seenIDs.insert(elemID).second; }, noID);

		const auto emptySlots{std::ranges::remove(validIDs, noID)};
		std::ranges::fill(emptySlots, noID);
	}

	/*! @brief Validates supplied nature IDs and removes duplicates from the destination slots.
		@details Nonempty input is validated against @p natureRegistry before being copied to the destination prefix. Remaining slots
		 retain their previous contents before @ref replaceDuplicatesWithNoID removes duplicates and compacts empty slots. Empty input
		 fills every destination slot with a distinct registered ID other than @ref PocketCore::Nature::EMPTY_NATURE_ID using
		 @ref PocketCore::Nature::getRandomNatureIDFromConfiguration, excluding IDs selected for earlier slots.
		@pre natureIDs.size() <= MAX_NATURES_PER_POKEMON; the caller enforces this bound.
		@param[in] natureIDs Read-only, non-owning span borrowed for this call; no reference is retained.
		@param[in,out] validNatureIDs Caller-owned destination array; unused slots should initially contain
		 @ref PocketCore::Nature::EMPTY_NATURE_ID. No reference is retained.
		@param[in] natureRegistry Registry borrowed for metadata validation; no reference is retained.
		@param[in] randomSources The random sources used for battle-related numeric types.
		@param[in] encounterData Encounter origin borrowed only for generation; egg encounters permit egg moves. No reference is retained.
		@param[in] duplicateEntryNatureReplacer Registered ID used as the duplicate-replacement and compaction sentinel for supplied
	   natures;
		@return Success after validation or random selection; otherwise, the metadata-validation error,
		 @ref NatureError::NO_REGISTERED_NATURES, or @ref NatureError::NOT_ENOUGH_REGISTERED_NATURES.
		 Validation and candidate-count failures leave the array unchanged.
		@since 0.12.51
		@version 0.12.58
	*/
	ATTR_NODISCARD std::expected<void, NatureError> getValidPokemonNatures(const std::span<const NatureID> natureIDs,
																		   std::array<NatureID, MAX_NATURES_PER_POKEMON> &validNatureIDs,
																		   const NatureRegistry &natureRegistry,
																		   const BattleRandomSources &randomSources,
																		   const PokemonEncounter &encounterData,
																		   const NatureID duplicateEntryNatureReplacer = EMPTY_NATURE_ID);

	/*! @brief Validates supplied ability entries or generates abilities from an encounter, ability pool, and breeding context.
		@details Ability entries are resolved from the first available source:
		 1. Nonempty @p abilityEntries are validated against @p abilityRegistry and copied to the destination prefix.
		 2. Otherwise, @ref PokemonEncounter::mAbilityEntries, when present, is validated and copied the same way.
		 3. Otherwise, abilities are randomly drawn from @p abilityPool with @ref getAbilitiesFromAbilityPool. For egg encounters,
		 @ref getEggAbilities then lets the parents in @p breedingContext pass on their abilities.
		 For supplied or encounter entries, the replacement entry must have registered metadata even when no duplicates occur. Every slot
		 whose ID matches @p duplicateEntryAbilityReplacer or repeats an earlier ID is removed, the retained entries are compacted to the
		 front in their original relative order, and the remaining slots are filled with @p duplicateEntryAbilityReplacer. Duplicates are
		 detected by @ref PokemonAbilityEntry::mAbilityID only; classifications are not compared.
		@pre abilityEntries.size() <= MAX_ABILITIES_PER_POKEMON; larger spans are rejected with @ref AbilityError::TOO_MANY_ABILITIES.
		@param[in] abilityEntries Read-only, non-owning span of supplied entries; an empty span requests the encounter or generated
		 abilities. Borrowed only for this call.
		@param[in,out] validAbilityEntries Caller-owned destination. Supplied entries overwrite its prefix; remaining slots retain their
		 prior contents before duplicate compaction. Unused slots should initially contain @p duplicateEntryAbilityReplacer. Generation
		 overwrites only the slots it selects. No reference is retained.
		@param[in] abilityPool Read-only, non-owning span of candidate entries used only for generation; borrowed for this call.
		@param[in] abilityRegistry Registry borrowed to validate supplied, encounter, pool, and replacement IDs; no reference is retained.
		@param[in] randomSources Random sources used for pool selection and egg-ability inheritance rolls; unused for supplied entries.
		@param[in] breedingContext Parents used only when generating abilities for egg encounters; no reference is retained.
		@param[in] encounterData Encounter supplying fallback ability entries and the origin that enables egg-ability inheritance.
		@param[in] duplicateEntryAbilityReplacer Registered entry used as the duplicate-replacement and compaction sentinel for supplied or
		 encounter entries; defaults to @ref DEFAULT_ABILITY_REPLACEMENT_VALUE and is ignored for generation.
		@return Success when validation or generation succeeds; otherwise,
		 @ref AbilityError::TOO_MANY_ABILITIES or @ref AbilityError::MISSING_ABILITY_METADATA for invalid supplied or encounter entries,
		 @ref AbilityError::DUPLICATE_REPLACEMENT_MISSING_METADATA for an unregistered replacement entry,
		 @ref AbilityError::NOT_ENOUGH_REGISTERED_ABILITIES when fewer than @ref MAX_ABILITIES_PER_POKEMON non-empty abilities are
		 registered, or any error returned by @ref getAbilitiesFromAbilityPool or @ref getEggAbilities.
		@note Invalid supplied or encounter metadata leaves the destination unchanged. A missing replacement entry is reported after the
		 supplied prefix has been copied. Generation failures may leave pool-selected entries in the destination.
		@note Allocates a temporary ID vector and hash set when validating supplied or encounter entries. Not thread-safe when
		 @p validAbilityEntries is shared.
		@since 0.12.51
		@version 0.12.58
	*/
	ATTR_NODISCARD std::expected<void, AbilityError> getValidPokemonAbilities(
		const std::span<const PokemonAbilityEntry> abilityEntries,
		std::array<PokemonAbilityEntry, MAX_ABILITIES_PER_POKEMON> &validAbilityEntries,
		const std::span<const PokemonAbilityEntry> abilityPool, const AbilityRegistry &abilityRegistry,
		const BattleRandomSources &randomSources, const PokemonBreedingContext &breedingContext, const PokemonEncounter &encounterData,
		const PokemonAbilityEntry duplicateEntryAbilityReplacer = DEFAULT_ABILITY_REPLACEMENT_VALUE);

	/*! @brief Validates supplied item IDs or generates held items from an encounter and item pool.
		@details Item IDs are resolved from the first available source:
		 1. Nonempty @p itemIDs are validated against @p itemRegistry and copied to the destination prefix.
		 2. Otherwise, @ref PokemonEncounter::mItemIDs, when present, is validated and copied the same way.
		 3. Otherwise, items are drawn from @p itemPool with @ref getItemsFromItemPool, which may select no item.
		 For supplied or encounter IDs, the replacement ID must have registered metadata even when no duplicates occur.
		 @ref replaceDuplicatesWithNoID then preserves the first occurrence of each ID other than @p duplicateEntryItemReplacer, replaces
		 later duplicates with that ID, and moves replacement entries to the end while preserving the relative order of retained items.
		@pre itemIDs.size() <= MAX_ITEMS_PER_POKEMON; larger spans are rejected with @ref ItemError::TOO_MANY_ITEMS.
		@param[in] itemIDs Read-only, non-owning span of supplied IDs; an empty span requests the encounter or generated items. Borrowed
		 only for this call.
		@param[in,out] validItemIDs Caller-owned destination. Supplied IDs overwrite its prefix; remaining slots retain their prior contents
		 before duplicate compaction. Unused slots should initially contain @p duplicateEntryItemReplacer. Generation overwrites only the
		 slots it selects. No reference is retained.
		@param[in] itemPool Read-only, non-owning span of weighted candidate items used only for generation; borrowed for this call.
		@param[in] itemRegistry Registry borrowed to validate supplied, encounter, pool, and replacement IDs; no reference is retained.
		@param[in] randomSources Random sources used for pool chance rolls and selection; unused for supplied or encounter IDs.
		@param[in] encounterData Encounter supplying fallback item IDs; no reference is retained.
		@param[in] duplicateEntryItemReplacer Registered ID used as the duplicate-replacement and compaction sentinel for supplied or
		 encounter items; defaults to @ref PocketCore::Item::EMPTY_ITEM_ID and is ignored for generation.
		@return Success when validation or generation succeeds; otherwise,
		 @ref ItemError::TOO_MANY_ITEMS or @ref ItemError::MISSING_ITEM_METADATA for invalid supplied, encounter, or pool items,
		 @ref ItemError::DUPLICATE_REPLACEMENT_MISSING_METADATA for an unregistered replacement ID, or
		 @ref ItemError::NOT_ENOUGH_REGISTERED_ITEMS when fewer than @ref MAX_ITEMS_PER_POKEMON items other than
		 @ref PocketCore::Item::EMPTY_ITEM_ID are registered.
		@note Invalid supplied or encounter metadata leaves the destination unchanged. A missing replacement ID is reported after the
		 supplied prefix has been copied. Not thread-safe when @p validItemIDs is shared.
		@since 0.12.51
		@version 0.12.58
	*/
	ATTR_NODISCARD std::expected<void, ItemError> getValidPokemonItems(
		const std::span<const ItemID> itemIDs, std::array<ItemID, MAX_ITEMS_PER_POKEMON> &validItemIDs,
		const std::span<const PokemonItemEntry> itemPool, const ItemRegistry &itemRegistry, const BattleRandomSources &randomSources,
		const PokemonEncounter &encounterData, const ItemID duplicateEntryItemReplacer = EMPTY_ITEM_ID);

	/*! @brief Validates supplied move IDs or generates moves from a learnset and encounter.
		@details Nonempty input is validated against @p moveRegistry and copied to the destination prefix without checking learnset
		 eligibility. @ref replaceDuplicatesWithNoID then preserves the first occurrence of each ID other than
		 @p duplicateEntryMoveReplacer, replaces later duplicates with that ID, and moves replacement entries to the end while preserving
		 the relative order of retained moves. The replacement ID must have registered metadata even when no duplicates occur.
		 Empty input delegates to @ref fillWithValidMoves, selecting eligible level-up moves and, for egg encounters, eligible egg moves.
		 The replacement ID is neither checked nor used when generating moves.
		@pre moveIDs.size() <= MAX_MOVES_PER_POKEMON; the caller enforces this bound.
		@param[in] moveIDs Read-only, non-owning span of supplied IDs; an empty span requests generation. Borrowed only for this call.
		@param[in,out] validMoveIDs Caller-owned destination. Supplied IDs overwrite its prefix; remaining slots retain their prior
		 contents before duplicate compaction. Unused slots should initially contain @p duplicateEntryMoveReplacer. Generation overwrites
		 the entire array and fills unused slots with @ref PocketCore::Move::EMPTY_MOVE_ID. No reference is retained.
		@param[in] moveRegistry Registry borrowed to validate supplied or generated IDs and the replacement ID; no reference is retained.
		@param[in] learnsetMeta Learnset borrowed only for generation; no reference is retained.
		@param[in] encounterData Encounter origin borrowed only for generation; egg encounters permit egg moves. No reference is retained.
		@param[in] pokemonEncounterLevel Encounter-level cap applied to generated level-up and egg moves; ignored for supplied IDs.
		@param[in] duplicateEntryMoveReplacer Registered ID used as the duplicate-replacement and compaction sentinel for supplied moves;
		 defaults to @ref PocketCore::Move::EMPTY_MOVE_ID and is ignored for generation.
		@return Success when validation or generation succeeds; otherwise,
		 @ref PocketCore::Validation::Move::MoveError::MISSING_MOVE_METADATA for an unregistered supplied or generated move, or
		 @ref PocketCore::Validation::Move::MoveError::DUPLICATE_REPLACEMENT_MISSING_METADATA for an unregistered replacement ID.
		@note Invalid supplied metadata leaves the destination unchanged. A missing replacement ID is reported after the supplied prefix
		 has been copied. Failed generation clears the entire destination to @ref PocketCore::Move::EMPTY_MOVE_ID.
		@since 0.12.51
		@version 0.12.58
	*/
	ATTR_NODISCARD std::expected<void, MoveError> getValidPokemonMoves(const std::span<const MoveID> moveIDs,
																	   std::array<MoveID, MAX_MOVES_PER_POKEMON> &validMoveIDs,
																	   const MoveRegistry &moveRegistry, const LearnsetMeta &learnsetMeta,
																	   const PokemonEncounter &encounterData,
																	   const us pokemonEncounterLevel,
																	   const MoveID duplicateEntryMoveReplacer = EMPTY_MOVE_ID);

	/*! @brief Validates supplied individual values or generates them from an encounter or random rolls.
		@details IVs are resolved from the first available source:
		 1. Nonempty @p ivs are validated and copied to @p validIVs.
		 2. Otherwise, @ref PokemonEncounter::mIVs, when present, is validated and copied the same way.
		 3. Otherwise, each stat receives an independent value drawn uniformly from [@ref MIN_IV_STAT_VALUE, @ref MAX_IV_STAT_VALUE].
		@pre A nonempty @p ivs contains exactly @ref POKEMON_STAT_COUNT values; other sizes are rejected.
		@param[in] ivs Read-only, non-owning span of supplied IVs ordered by @ref PokemonStat; an empty span requests the encounter or
		 generated values. Borrowed only for this call.
		@param[out] validIVs Caller-owned destination overwritten in full on success. No reference is retained.
		@param[in] randomSources Random sources whose index generator rolls each IV; unused for supplied or encounter values.
		@param[in] encounterData Encounter supplying fallback IVs; no reference is retained.
		@return Success when validation or generation succeeds; otherwise, @ref PokemonError::INVALID_IV_ARRAY when the supplied or
		 encounter array has the wrong size or contains a value outside the configured IV range.
		@note Validation failures leave @p validIVs unchanged.
		@since 0.12.51
		@version 0.12.58
	*/
	ATTR_NODISCARD std::expected<void, PokemonError> getValidPokemonIVs(const std::span<const us> ivs,
																		std::array<us, POKEMON_STAT_COUNT> &validIVs,
																		const BattleRandomSources &randomSources,
																		const PokemonEncounter &encounterData);

	/*! @brief Validates supplied effort values or zero-initializes them.
		@details Nonempty @p evs are validated against the per-stat and total EV limits and copied to @p validEVs. An empty span fills
		 every stat with zero; encounter data is not consulted.
		@pre A nonempty @p evs contains exactly @ref POKEMON_STAT_COUNT values; other sizes are rejected.
		@param[in] evs Read-only, non-owning span of supplied EVs ordered by @ref PokemonStat; an empty span requests zeroed EVs. Borrowed
		 only for this call.
		@param[out] validEVs Caller-owned destination overwritten in full on success. No reference is retained.
		@return Success when the EVs are valid or zero-filled; otherwise, @ref PokemonError::INVALID_EV_ARRAY when the supplied array has
		 the wrong size, contains a value outside the per-stat range, or exceeds the total EV limit.
		@note Validation failures leave @p validEVs unchanged.
		@since 0.12.51
		@version 0.12.58
	*/
	ATTR_NODISCARD std::expected<void, PokemonError> getValidPokemonEVs(const std::span<const us> evs,
																		std::array<us, POKEMON_STAT_COUNT> &validEVs);

	/*! @brief Randomly selects distinct abilities from an ability pool.
		@details Entries whose ID is @ref PocketCore::Ability::EMPTY_ABILITY_ID are ignored, and only the first entry for each ability ID
		 is kept as a candidate. A selection count is drawn uniformly from [@ref MIN_ABILITIES_FROM_POOL_PER_POKEMON_ROLL, k], where k is
		 the smaller of the candidate count and @ref MAX_ABILITIES_PER_POKEMON. That many candidates are then drawn uniformly without
		 replacement and written, with their classifications, to the destination prefix.
		@param[in,out] validAbilityEntries Caller-owned destination; the selected prefix is overwritten and remaining slots retain their
		 prior contents. No reference is retained.
		@param[in] abilityPool Read-only, non-owning span of candidate entries borrowed for this call.
		@param[in] abilityRegistry Registry borrowed to verify that every non-empty pool entry has metadata; no reference is retained.
		@param[in] randomSources Random sources whose index generator chooses the selection count and candidates.
		@return Success after selection; otherwise, @ref AbilityError::MISSING_ABILITY_METADATA when a non-empty pool entry is unregistered,
		 or @ref AbilityError::EMPTY_ABILITY_POOL when the pool has no non-empty entries.
		@note Failures leave @p validAbilityEntries unchanged. For @p n pool entries, candidate collection takes O(n^2) time in the worst
		 case and O(n) auxiliary space.
		@since 0.12.53
		@version 0.12.58
	*/
	ATTR_NODISCARD std::expected<void, AbilityError> getAbilitiesFromAbilityPool(
		std::array<PokemonAbilityEntry, MAX_ABILITIES_PER_POKEMON> &validAbilityEntries,
		const std::span<const PokemonAbilityEntry> abilityPool, const AbilityRegistry &abilityRegistry,
		const BattleRandomSources &randomSources);

	/*! @brief Applies abilities inherited from a breeding parent to an egg's ability entries.
		@details Both parents must be present, must not share a male or female gender, and must pass
		 @ref PocketCore::Validation::Ability::hasValidEggGroup. The second
		 parent passes on its abilities when it is female or the first parent is in the Ditto egg group; otherwise, the first parent does.
		 Empty destination slots are first moved to the front. Each non-empty ability of the selected parent is inherited when a roll in
		 [@ref BREEDING_ABILITY_MINIMUM, @ref BREEDING_ABILITY_MAXIMUM] does not exceed @ref HIDDEN_ABILITY_CHANCE for hidden abilities or
		 @ref REGULAR_ABILITY_CHANCE for standard abilities, and the ability ID is not already present. Inherited entries are written from
		 the front, filling empty slots before overwriting existing entries, and non-empty entries are then moved back to the front in
		 their relative order.
		@param[in,out] validAbilityEntries Caller-owned ability entries, typically pre-populated by @ref getAbilitiesFromAbilityPool. No
		 reference is retained.
		@param[in] breedingContext Context whose parent pointers may be nullptr; non-null parents are borrowed for this call only.
		@param[in] randomSources Random sources whose unsigned generator rolls each inheritance chance.
		@return Success after inheritance; otherwise, @ref AbilityError::INVALID_BREEDING_CONTEXT when either parent is nullptr,
		 @ref AbilityError::SAME_SEX_PARENTS_CANT_REPRODUCE for same-sex parents, or an error from
		 @ref PocketCore::Validation::Ability::hasValidEggGroup.
		@note Validation failures leave @p validAbilityEntries unchanged.
		@since 0.12.53
		@version 0.12.58
	*/
	ATTR_NODISCARD std::expected<void, AbilityError> getEggAbilities(
		std::array<PokemonAbilityEntry, MAX_ABILITIES_PER_POKEMON> &validAbilityEntries, const PokemonBreedingContext &breedingContext,
		const BattleRandomSources &randomSources);

	/*! @brief Randomly selects held items from a weighted item pool.
		@details Entries whose ID is @ref PocketCore::Item::EMPTY_ITEM_ID are ignored, and only the first entry for each item ID is kept as
	   a candidate. Each candidate then survives independently when a roll drawn uniformly from [0, 1) is below its
		 @ref PokemonItemEntry::mChance, so a chance of 1.0 always survives and 0.0 never does. The number of selected items is the larger
		 of @ref MIN_ITEMS_FROM_POOL_PER_POKEMON_ROLL and the smaller of the surviving candidate count and @ref MAX_ITEMS_PER_POKEMON.
		 Surviving candidates are drawn uniformly without replacement and written to the destination prefix.
		@param[in,out] validItemEntries Caller-owned destination; the selected prefix is overwritten and remaining slots retain their prior
		 contents. No reference is retained.
		@param[in] itemPool Read-only, non-owning span of weighted candidate entries borrowed for this call.
		@param[in] itemRegistry Registry borrowed to verify that every non-empty pool entry has metadata; no reference is retained.
		@param[in] randomSources Random sources whose real generator rolls each item chance and whose index generator orders the selection.
		@return Success after selection, including when the pool has no non-empty entries or every chance roll fails; otherwise,
		 @ref ItemError::MISSING_ITEM_METADATA when a non-empty pool entry is unregistered.
		@note Failures, empty pools, and fully failed chance rolls leave @p validItemEntries unchanged. For @p n pool entries, candidate
		 collection takes O(n^2) time in the worst case and O(n) auxiliary space.
		@since 0.12.53
		@version 0.12.58
	*/
	ATTR_NODISCARD std::expected<void, ItemError> getItemsFromItemPool(std::array<ItemID, MAX_ITEMS_PER_POKEMON> &validItemEntries,
																	   const std::span<const PokemonItemEntry> itemPool,
																	   const ItemRegistry &itemRegistry,
																	   const BattleRandomSources &randomSources);

	/*! @brief Generates the moves available to a Pokemon from its learnset and encounter.
		@details Selects level-up moves whose requirements do not exceed @p pokemonEncounterLevel. For egg encounters, eligible egg moves
		are also selected and take precedence over level-up entries with the same ID. Duplicate entries are ignored, selected moves are
		placed at the start of @p moveIDs, and unused slots are filled with @ref PocketCore::Move::EMPTY_MOVE_ID. Every resulting ID is
		validated against @p moveRegistry.
		@param[out] moveIDs The fixed-size array receiving generated moves and empty-slot sentinels.
		@param[in] moveRegistry The registry used to verify generated move metadata.
		@param[in] learnsetMeta The learnset entries from which eligible moves are selected.
		@param[in] encounterData The encounter origin, which determines whether egg moves are eligible.
		@param[in] pokemonEncounterLevel The Pokemon's encounter level; moves requiring a higher level are excluded.
		@return Success when all generated move IDs have registered metadata; otherwise, @ref
	   PocketCore::Validation::Move::MoveError::MISSING_MOVE_METADATA.
		@note For @p n learnset entries, selection takes O(n log n) time and O(n) auxiliary space.
		@since 0.12.51
		@version 0.12.58
	*/
	ATTR_NODISCARD std::expected<void, MoveError> fillWithValidMoves(std::array<MoveID, MAX_MOVES_PER_POKEMON> &moveIDs,
																	 const MoveRegistry &moveRegistry, const LearnsetMeta &learnsetMeta,
																	 const PokemonEncounter &encounterData, const us pokemonEncounterLevel);

	/*! @brief Selects a gender from a gender pool, weighted by each entry's chance.
		@details Entries whose @ref PokemonGenderEntry::mChance is non-finite or not positive are ignored. Chances are relative weights
		 and need not sum to 1 or 100. A value is drawn uniformly from [0, total) using @p randomSources and the entry whose cumulative
		 weight range contains it is returned. If rounding leaves the drawn value at or above the final cumulative weight, the last valid
		 entry is returned.
		@param[in] genderPool Read-only, non-owning span of weighted gender entries borrowed for this call; no reference is retained.
		@param[in] randomSources The random sources whose real-number generator draws the weighted selection.
		@return The selected gender on success. Returns @ref PocketCore::Validation::Pokemon::PokemonError::NO_VALID_GENDER_ENTRY_WEIGHTS
		 when the pool has no positive finite entry weights.
		@since 0.12.56
		@version 0.12.56
	*/
	ATTR_NODISCARD std::expected<PokemonGender, PokemonError> selectRandomGender(std::span<const PokemonGenderEntry> genderPool,
																				 const BattleRandomSources &randomSources);

	/*! @brief Validates an explicit Pokemon level or selects one from the encounter policy.
		@details When @p pokemonLevel contains a value, that level takes precedence over the encounter data. Otherwise, a fixed-level
		 encounter uses its configured level, while a variable-level encounter selects a level using @p randomSources. The selected level
		 must be within the supported Pokemon level range.
		@param[in] pokemonLevel Optional explicit level; an absent value requests selection from @p encounterData.
		@param[in] encounterData Encounter level policy used when @p pokemonLevel is absent.
		@param[in] randomSources Random sources used to select a level for variable-level encounters; not used for an explicit or fixed
	   level.
		@return The validated or selected level on success; otherwise, @ref PokemonError::INVALID_LEVEL.
		@since 0.12.57
		@version 0.12.57
	*/
	ATTR_NODISCARD std::expected<us, PokemonError> getPokemonLevel(const std::optional<us> &pokemonLevel,
																   const PokemonEncounter &encounterData,
																   const BattleRandomSources &randomSources);
} // namespace PocketCore::Pokemon

#endif

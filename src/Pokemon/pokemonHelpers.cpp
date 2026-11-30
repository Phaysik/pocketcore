/*! @file pokemonHelpers.cpp
	@brief Contains the function definitions for creating a Pokemon
	@date 11/30/2026
	@since 0.12.28
	@version 0.12.58
	@author Matthew Moore
*/

#include "Pokemon/pokemonHelpers.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <expected>
#include <functional>
#include <optional>
#include <ostream>
#include <ranges>
#include <span>
#include <string_view>
#include <unordered_set>
#include <variant>
#include <vector>

#include "Ability/abilityMeta.h"
#include "Ability/builtInAbilityID.h"
#include "Ability/constants.h"
#include "Battle/battleRandomSources.h"
#include "Configuration/constants.h"
#include "Core/attributeMacros.h"
#include "Core/typedefs.h"
#include "EggGroup/builtInEggGroupID.h"
#include "EggGroup/eggGroupID.h"
#include "Item/builtInItemID.h"
#include "Item/itemMeta.h"
#include "Learnset/learnsetMeta.h"
#include "Move/builtInMoveID.h"
#include "Nature/natureHelpers.h"
#include "Nature/natureID.h"
#include "Nature/natureMeta.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/pokemonEncounter.h"
#include "Pokemon/pokemonInstantiationContext.h"
#include "Pokemon/pokemonMeta.h"
#include "Pokemon/pokemonMetaEntries.h"
#include "Pokemon/pokemonStats.h"
#include "Registry/moveRegistry.h"
#include "Registry/natureRegistry.h"
#include "Registry/registryProvider.h"
#include "Validation/Ability/abilityError.h"
#include "Validation/Ability/abilityValidation.h"
#include "Validation/Item/itemError.h"
#include "Validation/Item/itemValidation.h"
#include "Validation/Move/moveError.h"
#include "Validation/Move/moveValidation.h"
#include "Validation/Nature/natureError.h"
#include "Validation/Nature/natureValidation.h"
#include "Validation/Pokemon/pokemonError.h"
#include "Validation/Pokemon/pokemonValidation.h"

namespace PocketCore::Pokemon
{
	using PocketCore::Ability::ABILITY_CLASSIFICATION_HIDDEN;
	using PocketCore::Ability::ABILITY_CLASSIFICATION_STANDARD;
	using PocketCore::Ability::AbilityMeta;
	using PocketCore::Ability::EMPTY_ABILITY_ID;
	using PocketCore::Battle::BattleRandomSources;
	using PocketCore::Configuration::BREEDING_ABILITY_MAXIMUM;
	using PocketCore::Configuration::BREEDING_ABILITY_MINIMUM;
	using PocketCore::Configuration::HIDDEN_ABILITY_CHANCE;
	using PocketCore::Configuration::MAX_ABILITIES_PER_POKEMON;
	using PocketCore::Configuration::MAX_ITEMS_PER_POKEMON;
	using PocketCore::Configuration::MAX_IV_STAT_VALUE;
	using PocketCore::Configuration::MAX_MOVES_PER_POKEMON;
	using PocketCore::Configuration::MAX_NATURES_PER_POKEMON;
	using PocketCore::Configuration::MAX_POKEMON_LEVEL;
	using PocketCore::Configuration::MIN_ABILITIES_FROM_POOL_PER_POKEMON_ROLL;
	using PocketCore::Configuration::MIN_ITEMS_FROM_POOL_PER_POKEMON_ROLL;
	using PocketCore::Configuration::MIN_IV_STAT_VALUE;
	using PocketCore::Configuration::MIN_NATURES_PER_POKEMON_ROLL;
	using PocketCore::Configuration::MIN_POKEMON_LEVEL;
	using PocketCore::Configuration::REGULAR_ABILITY_CHANCE;
	using PocketCore::Core::ub;
	using PocketCore::Core::us;
	using PocketCore::EggGroup::BuiltinEggGroupID;
	using PocketCore::EggGroup::EggGroupID;
	using PocketCore::EggGroup::toEggGroupID;
	using PocketCore::Item::EMPTY_ITEM_ID;
	using PocketCore::Item::ItemMeta;
	using PocketCore::Learnset::AcquisitionMethod;
	using PocketCore::Learnset::LearnsetMeta;
	using PocketCore::Learnset::MoveLearnEntry;
	using PocketCore::Move::EMPTY_MOVE_ID;
	using PocketCore::Nature::EMPTY_NATURE_ID;
	using PocketCore::Nature::getRandomNatureIDFromConfiguration;
	using PocketCore::Nature::NatureID;
	using PocketCore::Nature::NatureMeta;
	using PocketCore::Registry::Nature::NatureRegistry;
	using PocketCore::Registry::RegistryProvider;
	using PocketCore::Validation::Ability::AbilityError;
	using PocketCore::Validation::Ability::hasTwoFemaleParents;
	using PocketCore::Validation::Ability::hasTwoMaleParents;
	using PocketCore::Validation::Ability::hasValidEggGroup;
	using PocketCore::Validation::Ability::validateAbilityMetadata;
	using PocketCore::Validation::Item::ItemError;
	using PocketCore::Validation::Item::validateItemMetadata;
	using PocketCore::Validation::Move::MoveError;
	using PocketCore::Validation::Move::validateMoveMetadata;
	using PocketCore::Validation::Nature::NatureError;
	using PocketCore::Validation::Nature::validateNatureMetadata;
	using PocketCore::Validation::Pokemon::PokemonError;
	using Validation::Pokemon::isValidPokemonEVArray;
	using Validation::Pokemon::isValidPokemonIVArray;

#if ATTR_ONLY_GCC
	// GCC suggests returns_nonnull for references even though the attribute accepts only pointer returns.
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wsuggest-attribute=returns_nonnull"
#endif

	std::ostream &printPokemonWithNames(std::ostream &outStream, const Pokemon &pokemon, const RegistryProvider &registryProvider)
	{
		constexpr std::string_view indentation{"      "};
		constexpr std::string_view unregisteredName{"<unregistered>"};

		const auto printIDAndName = [&outStream, indentation, unregisteredName]<typename StableID, typename NameLookup>(
										const StableID stableID, const NameLookup &nameLookup) {
			const std::optional<std::string_view> name{nameLookup(stableID)};

			outStream << indentation << "ID: " << stableID.getValue() << '\n' << indentation << "Name: " << name.value_or(unregisteredName);
		};

		outStream << "Pokemon {\n"
				  << "  Name: " << pokemon.getName() << '\n'
				  << "  Level: " << pokemon.getLevel() << '\n'
				  << "  Level Damage Factor: " << pokemon.getLevelDamageFactor() << '\n'
				  << "  Health: " << pokemon.getHealth() << '/' << pokemon.getMaximumHealth() << '\n'
				  << "    IV: " << pokemon.getPokemonIV(toIndex(PokemonStat::Health)) << '\n'
				  << "    EV: " << pokemon.getPokemonEV(toIndex(PokemonStat::Health)) << '\n'
				  << "  Attack: " << pokemon.getAttack() << '\n'
				  << "    IV: " << pokemon.getPokemonIV(toIndex(PokemonStat::Attack)) << '\n'
				  << "    EV: " << pokemon.getPokemonEV(toIndex(PokemonStat::Attack)) << '\n'
				  << "  Defense: " << pokemon.getDefense() << '\n'
				  << "    IV: " << pokemon.getPokemonIV(toIndex(PokemonStat::Defense)) << '\n'
				  << "    EV: " << pokemon.getPokemonEV(toIndex(PokemonStat::Defense)) << '\n'
				  << "  Special Attack: " << pokemon.getSpAttack() << '\n'
				  << "    IV: " << pokemon.getPokemonIV(toIndex(PokemonStat::SpecialAttack)) << '\n'
				  << "    EV: " << pokemon.getPokemonEV(toIndex(PokemonStat::SpecialAttack)) << '\n'
				  << "  Special Defense: " << pokemon.getSpDefense() << '\n'
				  << "    IV: " << pokemon.getPokemonIV(toIndex(PokemonStat::SpecialDefense)) << '\n'
				  << "    EV: " << pokemon.getPokemonEV(toIndex(PokemonStat::SpecialDefense)) << '\n'
				  << "  Speed: " << pokemon.getSpeed() << '\n'
				  << "    IV: " << pokemon.getPokemonIV(toIndex(PokemonStat::Speed)) << '\n'
				  << "    EV: " << pokemon.getPokemonEV(toIndex(PokemonStat::Speed)) << '\n';

		outStream << "  Types:\n";

		for (const std::size_t index : std::views::iota(std::size_t{0}, pokemon.getTypeIDsArray().size()))
		{
			const TypeID typeID{pokemon.getTypeID(static_cast<ub>(index))};
			outStream << "    [" << index << "]:\n";

			printIDAndName(typeID, [&registryProvider](const TypeID identifier) {
				return registryProvider.mTypeRegistry != nullptr ? registryProvider.mTypeRegistry->getTypeName(identifier) : std::nullopt;
			});

			outStream << '\n';
		}

		outStream << "  Natures:\n";

		for (const std::size_t index : std::views::iota(std::size_t{0}, pokemon.getNatureIDsArray().size()))
		{
			const NatureID natureID{pokemon.getNatureID(static_cast<ub>(index))};
			outStream << "    [" << index << "]:\n";

			printIDAndName(natureID, [&registryProvider](const NatureID identifier) {
				return registryProvider.mNatureRegistry != nullptr ? registryProvider.mNatureRegistry->getNatureName(identifier)
																   : std::nullopt;
			});

			outStream << '\n';
		}

		outStream << "  Abilities:\n";

		for (const std::size_t index : std::views::iota(std::size_t{0}, pokemon.getAbilityEntriesArray().size()))
		{
			const PokemonAbilityEntry abilityEntry{pokemon.getAbilityEntry(static_cast<ub>(index))};
			outStream << "    [" << index << "]:\n";

			const std::optional<std::string_view> name{
				registryProvider.mAbilityRegistry != nullptr ? registryProvider.mAbilityRegistry->getAbilityName(abilityEntry.mAbilityID)
															 : std::nullopt,
			};

			const std::string_view classification{abilityEntry.mClassification == AbilityClassification::Standard
													  ? ABILITY_CLASSIFICATION_STANDARD
													  : ABILITY_CLASSIFICATION_HIDDEN};

			outStream << indentation << "ID: " << abilityEntry.mAbilityID.getValue() << '\n'
					  << indentation << "Name: " << name.value_or(unregisteredName) << '\n'
					  << indentation << "Classification: " << classification;

			outStream << '\n';
		}

		outStream << "  Items:\n";

		for (const std::size_t index : std::views::iota(std::size_t{0}, pokemon.getItemsIDsArray().size()))
		{
			const ItemID itemID{pokemon.getItemID(static_cast<ub>(index))};
			outStream << "    [" << index << "]:\n";

			printIDAndName(itemID, [&registryProvider](const ItemID identifier) {
				return registryProvider.mItemRegistry != nullptr ? registryProvider.mItemRegistry->getItemName(identifier) : std::nullopt;
			});

			outStream << '\n';
		}

		outStream << "  Non-Volatile Statuses:\n";

		for (const std::size_t index : std::views::iota(std::size_t{0}, pokemon.getStatusIDsArray().size()))
		{
			const StatusID statusID{pokemon.getStatusID(static_cast<us>(index))};
			outStream << "    [" << index << "]:\n";

			printIDAndName(statusID, [&registryProvider](const StatusID identifier) {
				return registryProvider.mStatusRegistry != nullptr ? registryProvider.mStatusRegistry->getStatusName(identifier)
																   : std::nullopt;
			});

			outStream << '\n';
		}

		outStream << "  Moves:\n";

		for (const std::size_t index : std::views::iota(std::size_t{0}, pokemon.getMoveIDsArray().size()))
		{
			const auto moveSlotIndex{static_cast<ub>(index)};
			const MoveID moveID{pokemon.getMoveID(moveSlotIndex)};
			outStream << "    [" << index << "]:\n";

			printIDAndName(moveID, [&registryProvider](const MoveID identifier) {
				return registryProvider.mMoveRegistry != nullptr ? registryProvider.mMoveRegistry->getMoveName(identifier) : std::nullopt;
			});

			outStream << "\n      PP: " << static_cast<unsigned int>(pokemon.getCurrentPP(moveSlotIndex)) << '/'
					  << static_cast<unsigned int>(pokemon.getMaxPP(moveSlotIndex)) << '\n';
		}

		outStream << '}';

		return outStream;
	}

#if ATTR_ONLY_GCC
	#pragma GCC diagnostic pop
#endif

	ATTR_NODISCARD std::expected<void, NatureError> getValidPokemonNatures(const std::span<const NatureID> natureIDs,
																		   std::array<NatureID, MAX_NATURES_PER_POKEMON> &validNatureIDs,
																		   const NatureRegistry &natureRegistry,
																		   const BattleRandomSources &randomSources,
																		   const PokemonEncounter &encounterData,
																		   const NatureID duplicateEntryNatureReplacer)
	{
		const auto handleNatureValidationAndTransformation{
			[&validNatureIDs, &natureRegistry,
			 duplicateEntryNatureReplacer](const std::span<const NatureID> passedInNatureIDs) -> std::expected<void, NatureError> {
				if (const std::expected<void, NatureError> error{validateNatureMetadata(passedInNatureIDs, natureRegistry)};
					!error.has_value())
				{
					return std::unexpected{error.error()};
				}

				std::ranges::transform(passedInNatureIDs, validNatureIDs.begin(), [](const NatureID natureID) { return natureID; });

				// Remove duplicate entries
				if (natureRegistry.getNatureMetadata(duplicateEntryNatureReplacer) == nullptr)
				{
					return std::unexpected{NatureError::DUPLICATE_REPLACEMENT_MISSING_METADATA};
				}

				// Remove duplicate entries
				replaceDuplicatesWithNoID(duplicateEntryNatureReplacer, validNatureIDs);

				return {};
			},
		};

		if (!natureIDs.empty())
		{
			if (const std::expected<void, NatureError> error{handleNatureValidationAndTransformation(natureIDs)}; !error.has_value())
			{
				return std::unexpected{error.error()};
			}
		}
		else if (encounterData.mNatureIDs.has_value())
		{
			const std::array<NatureID, MAX_NATURES_PER_POKEMON> encounterNatureIDs{encounterData.mNatureIDs.value()};

			if (const std::expected<void, NatureError> error{handleNatureValidationAndTransformation(encounterNatureIDs)};
				!error.has_value())
			{
				return std::unexpected{error.error()};
			}
		}
		else
		{
			const auto eligibleNatureCount{
				static_cast<std::size_t>(
					std::ranges::count_if(natureRegistry.getRegisteredNatures(),
										  [](const NatureMeta &meta) noexcept { return meta.mNatureID != EMPTY_NATURE_ID; })),
			};

			if (eligibleNatureCount < MAX_NATURES_PER_POKEMON)
			{
				return std::unexpected{NatureError::NOT_ENOUGH_REGISTERED_NATURES};
			}

			const auto randomNatureValue
				= [&randomSources](us minimum, us maximum) -> us { return static_cast<us>(randomSources.mIndex.get()(minimum, maximum)); };

			for (const std::size_t index :
				 std::views::iota(std::size_t{0}, randomSources.mIndex.get()(MIN_NATURES_PER_POKEMON_ROLL, MAX_NATURES_PER_POKEMON)))
			{
				validNatureIDs.at(index) = getRandomNatureIDFromConfiguration(natureRegistry, randomNatureValue,
																			  std::span<const NatureID>{validNatureIDs}.first(index));
			}
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, AbilityError> getValidPokemonAbilities(
		const std::span<const PokemonAbilityEntry> abilityEntries,
		std::array<PokemonAbilityEntry, MAX_ABILITIES_PER_POKEMON> &validAbilityEntries,
		const std::span<const PokemonAbilityEntry> abilityPool, const AbilityRegistry &abilityRegistry,
		const BattleRandomSources &randomSources, const PokemonBreedingContext &breedingContext, const PokemonEncounter &encounterData,
		const PokemonAbilityEntry duplicateEntryAbilityReplacer)
	{
		const auto handleAbilityValidationAndTransformation{
			[&validAbilityEntries, &abilityRegistry, duplicateEntryAbilityReplacer](
				const std::span<const PokemonAbilityEntry> passedInAbilityEntries) -> std::expected<void, AbilityError> {
				if (const std::expected<void, AbilityError> error{
						validateAbilityMetadata(
							std::ranges::to<std::vector<AbilityID>>(
								passedInAbilityEntries | std::views::transform([](const PokemonAbilityEntry &abilityEntry) noexcept {
									return abilityEntry.mAbilityID;
								})),
							abilityRegistry),
					};
					!error.has_value())
				{
					return std::unexpected{error.error()};
				}

				std::ranges::transform(passedInAbilityEntries, validAbilityEntries.begin(),
									   [](const PokemonAbilityEntry &abilityEntry) { return abilityEntry; });

				if (abilityRegistry.getAbilityMetadata(duplicateEntryAbilityReplacer.mAbilityID) == nullptr)
				{
					return std::unexpected{AbilityError::DUPLICATE_REPLACEMENT_MISSING_METADATA};
				}

				// Remove duplicate entries
				std::unordered_set<AbilityID> seenAbilityIDs;
				const auto emptySlots{
					std::ranges::remove_if(validAbilityEntries,
										   [&seenAbilityIDs, duplicateEntryAbilityReplacer](const PokemonAbilityEntry &entry) {
											   return entry.mAbilityID == duplicateEntryAbilityReplacer.mAbilityID
												   || !seenAbilityIDs.insert(entry.mAbilityID)
														   .second; // LCOV_EXCL_BR - Unreachable while MAX_ABILITIES_PER_POKEMON == 1
										   }),
				};
				std::ranges::fill(emptySlots, duplicateEntryAbilityReplacer);

				return {};
			},
		};

		if (!abilityEntries.empty())
		{
			if (const std::expected<void, AbilityError> error{handleAbilityValidationAndTransformation(abilityEntries)}; !error.has_value())
			{
				return std::unexpected{error.error()};
			}
		}
		else if (encounterData.mAbilityEntries.has_value())
		{
			const std::array<PokemonAbilityEntry, MAX_ABILITIES_PER_POKEMON> encounterAbilityEntries{encounterData.mAbilityEntries.value()};

			if (const std::expected<void, AbilityError> error{handleAbilityValidationAndTransformation(encounterAbilityEntries)};
				!error.has_value())
			{
				return std::unexpected{error.error()};
			}
		}
		else
		{
			const auto eligibleAbilityCount{
				static_cast<std::size_t>(
					std::ranges::count_if(abilityRegistry.getRegisteredAbilities(),
										  [](const AbilityMeta &meta) noexcept { return meta.mAbilityID != EMPTY_ABILITY_ID; })),
			};

			if (eligibleAbilityCount < MAX_ABILITIES_PER_POKEMON)
			{
				return std::unexpected{AbilityError::NOT_ENOUGH_REGISTERED_ABILITIES};
			}

			const std::expected<void, AbilityError> abilityPoolResult{
				getAbilitiesFromAbilityPool(validAbilityEntries, abilityPool, abilityRegistry, randomSources),
			};

			if (!abilityPoolResult.has_value())
			{
				return std::unexpected{abilityPoolResult.error()};
			}

			if (encounterData.mOrigin == PokemonOrigin::Egg)
			{
				const std::expected<void, AbilityError> eggAbilitiesResult{
					getEggAbilities(validAbilityEntries, breedingContext, randomSources),
				};

				if (!eggAbilitiesResult.has_value())
				{
					return std::unexpected{eggAbilitiesResult.error()};
				}
			}
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, ItemError> getValidPokemonItems(
		const std::span<const ItemID> itemIDs, std::array<ItemID, MAX_ITEMS_PER_POKEMON> &validItemIDs,
		const std::span<const PokemonItemEntry> itemPool, const ItemRegistry &itemRegistry, const BattleRandomSources &randomSources,
		const PokemonEncounter &encounterData, const ItemID duplicateEntryItemReplacer)
	{
		const auto handleItemValidationAndTransformation{
			[&validItemIDs, &itemRegistry,
			 duplicateEntryItemReplacer](const std::span<const ItemID> passedInItemIDs) -> std::expected<void, ItemError> {
				if (const std::expected<void, ItemError> error{validateItemMetadata(passedInItemIDs, itemRegistry)}; !error.has_value())
				{
					return std::unexpected{error.error()};
				}

				std::ranges::transform(passedInItemIDs, validItemIDs.begin(), [](const ItemID itemID) { return itemID; });

				// Remove duplicate entries
				if (itemRegistry.getItemMetadata(duplicateEntryItemReplacer) == nullptr)
				{
					return std::unexpected{ItemError::DUPLICATE_REPLACEMENT_MISSING_METADATA};
				}

				// Remove duplicate entries
				replaceDuplicatesWithNoID(duplicateEntryItemReplacer, validItemIDs);

				return {};
			},
		};

		if (!itemIDs.empty())
		{
			if (const std::expected<void, ItemError> error{handleItemValidationAndTransformation(itemIDs)}; !error.has_value())
			{
				return std::unexpected{error.error()};
			}
		}
		else if (encounterData.mItemIDs.has_value())
		{
			const std::array<ItemID, MAX_ITEMS_PER_POKEMON> encounterItemIDs{encounterData.mItemIDs.value()};

			if (const std::expected<void, ItemError> error{handleItemValidationAndTransformation(encounterItemIDs)}; !error.has_value())
			{
				return std::unexpected{error.error()};
			}
		}
		else
		{
			const auto eligibleItemCount{
				static_cast<std::size_t>(std::ranges::count_if(
					itemRegistry.getRegisteredItems(), [](const ItemMeta &meta) noexcept { return meta.mItemID != EMPTY_ITEM_ID; })),
			};

			if (eligibleItemCount < MAX_ITEMS_PER_POKEMON)
			{
				return std::unexpected{ItemError::NOT_ENOUGH_REGISTERED_ITEMS};
			}

			const std::expected<void, ItemError> itemPoolResult{
				getItemsFromItemPool(validItemIDs, itemPool, itemRegistry, randomSources),
			};

			if (!itemPoolResult.has_value())
			{
				return std::unexpected{itemPoolResult.error()};
			}
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, MoveError> getValidPokemonMoves(const std::span<const MoveID> moveIDs,
																	   std::array<MoveID, MAX_MOVES_PER_POKEMON> &validMoveIDs,
																	   const MoveRegistry &moveRegistry, const LearnsetMeta &learnsetMeta,
																	   const PokemonEncounter &encounterData,
																	   const us pokemonEncounterLevel,
																	   const MoveID duplicateEntryMoveReplacer)
	{
		const auto handleMoveValidationAndTransformation{
			[&validMoveIDs, &moveRegistry,
			 duplicateEntryMoveReplacer](const std::span<const MoveID> passedInMoveIDs) -> std::expected<void, MoveError> {
				if (const std::expected<void, MoveError> error{validateMoveMetadata(passedInMoveIDs, moveRegistry)}; !error.has_value())
				{
					return std::unexpected{error.error()};
				}

				std::ranges::transform(passedInMoveIDs, validMoveIDs.begin(), [](const MoveID moveID) { return moveID; });

				if (moveRegistry.getMoveMetadata(duplicateEntryMoveReplacer) == nullptr)
				{
					return std::unexpected{MoveError::DUPLICATE_REPLACEMENT_MISSING_METADATA};
				}

				// Remove duplicate entries
				replaceDuplicatesWithNoID(duplicateEntryMoveReplacer, validMoveIDs);

				return {};
			},
		};

		if (!moveIDs.empty())
		{
			if (const std::expected<void, MoveError> error{handleMoveValidationAndTransformation(moveIDs)}; !error.has_value())
			{
				return std::unexpected{error.error()};
			}
		}
		else if (encounterData.mMoveIDs.has_value())
		{
			const std::array<MoveID, MAX_MOVES_PER_POKEMON> encounterMoveIDs{encounterData.mMoveIDs.value()};

			if (const std::expected<void, MoveError> error{handleMoveValidationAndTransformation(encounterMoveIDs)}; !error.has_value())
			{
				return std::unexpected{error.error()};
			}
		}
		else if (const std::expected<void, MoveError> error{
					 fillWithValidMoves(validMoveIDs, moveRegistry, learnsetMeta, encounterData, pokemonEncounterLevel),
				 };
				 !error.has_value())
		{
			return std::unexpected{error.error()};
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, PokemonError> getValidPokemonIVs(const std::span<const us> ivs,
																		std::array<us, POKEMON_STAT_COUNT> &validIVs,
																		const BattleRandomSources &randomSources,
																		const PokemonEncounter &encounterData)
	{
		const auto handleIVValidationAndTransformation{
			[&validIVs](const std::span<const us> passedInIVs) -> std::expected<void, PokemonError> {
				if (const std::expected<void, PokemonError> error{isValidPokemonIVArray(passedInIVs)}; !error.has_value())
				{
					return std::unexpected{error.error()};
				}

				std::ranges::transform(passedInIVs, validIVs.begin(), [](const us pokemonIV) { return pokemonIV; });

				return {};
			},
		};

		if (!ivs.empty())
		{
			if (const std::expected<void, PokemonError> error{handleIVValidationAndTransformation(ivs)}; !error.has_value())
			{
				return std::unexpected{error.error()};
			}
		}
		else if (encounterData.mIVs.has_value())
		{
			const std::array<us, POKEMON_STAT_COUNT> encounterIVs{encounterData.mIVs.value()};

			if (const std::expected<void, PokemonError> error{handleIVValidationAndTransformation(encounterIVs)}; !error.has_value())
			{
				return std::unexpected{error.error()};
			}
		}
		else
		{
			const auto randomIVValue
				= [&randomSources](us minimum, us maximum) -> us { return static_cast<us>(randomSources.mIndex.get()(minimum, maximum)); };

			for (const std::size_t index : std::views::iota(std::size_t{0}, POKEMON_STAT_COUNT))
			{
				validIVs.at(index) = randomIVValue(MIN_IV_STAT_VALUE, MAX_IV_STAT_VALUE);
			}
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, PokemonError> getValidPokemonEVs(const std::span<const us> evs,
																		std::array<us, POKEMON_STAT_COUNT> &validEVs)
	{
		if (!evs.empty())
		{
			if (const std::expected<void, PokemonError> error{isValidPokemonEVArray(evs)}; !error.has_value())
			{
				return std::unexpected{error.error()};
			}

			std::ranges::transform(evs, validEVs.begin(), [](const us pokemonEV) { return pokemonEV; });
		}
		else
		{
			validEVs.fill(0);
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, AbilityError> getAbilitiesFromAbilityPool(
		std::array<PokemonAbilityEntry, MAX_ABILITIES_PER_POKEMON> &validAbilityEntries,
		const std::span<const PokemonAbilityEntry> abilityPool, const AbilityRegistry &abilityRegistry,
		const BattleRandomSources &randomSources)
	{
		std::vector<PokemonAbilityEntry> candidates;

		for (const PokemonAbilityEntry &entry : abilityPool)
		{
			if (entry.mAbilityID == EMPTY_ABILITY_ID)
			{
				continue;
			}

			if (abilityRegistry.getAbilityMetadata(entry.mAbilityID) == nullptr)
			{
				return std::unexpected{AbilityError::MISSING_ABILITY_METADATA};
			}

			if (!std::ranges::contains(candidates, entry.mAbilityID, &PokemonAbilityEntry::mAbilityID))
			{
				candidates.emplace_back(entry);
			}
		}

		const std::size_t maxSelectableCount{std::min(candidates.size(), validAbilityEntries.size())};

		if (maxSelectableCount == 0)
		{
			return std::unexpected{AbilityError::EMPTY_ABILITY_POOL};
		}

		const std::size_t selectedCount{randomSources.mIndex.get()(MIN_ABILITIES_FROM_POOL_PER_POKEMON_ROLL, maxSelectableCount)};

		for (const std::size_t index : std::views::iota(std::size_t{0}, selectedCount))
		{
			const std::size_t candidateIndex{
				randomSources.mIndex.get()(0, candidates.size() - 1),
			};

			validAbilityEntries.at(index) = candidates.at(candidateIndex);
			candidates.at(candidateIndex) = candidates.back();
			candidates.pop_back();
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, AbilityError> getEggAbilities(
		std::array<PokemonAbilityEntry, MAX_ABILITIES_PER_POKEMON> &validAbilityEntries, const PokemonBreedingContext &breedingContext,
		const BattleRandomSources &randomSources)
	{
		const Pokemon *firstParent{breedingContext.mFirstParent};
		const Pokemon *secondParent{breedingContext.mSecondParent};

		if (firstParent == nullptr || secondParent == nullptr)
		{
			return std::unexpected{AbilityError::INVALID_BREEDING_CONTEXT};
		}

		if (const std::expected<void, AbilityError> error{
				hasTwoMaleParents(*firstParent, *secondParent),
			};
			!error.has_value())
		{
			return std::unexpected{error.error()};
		}

		if (const std::expected<void, AbilityError> error{
				hasTwoFemaleParents(*firstParent, *secondParent),
			};
			!error.has_value())
		{
			return std::unexpected{error.error()};
		}

		if (const std::expected<void, AbilityError> error{
				hasValidEggGroup(*firstParent, *secondParent),
			};
			!error.has_value())
		{
			return std::unexpected{error.error()};
		}

		const bool useSecondParent{
			secondParent->getGender() == PokemonGender::Female
				|| std::ranges::contains(firstParent->getEggGroupIDsArray(), toEggGroupID(BuiltinEggGroupID::Ditto)),
		};

		const Pokemon *abilityPassOnPokemon{
			useSecondParent ? secondParent : firstParent,
		};

		const std::span<const PokemonAbilityEntry> abilityEntries{abilityPassOnPokemon->getAbilityEntriesArray()};

		const auto hasAbilityEntry{
			[&validAbilityEntries](const PokemonAbilityEntry &abilityEntry) {
				return std::ranges::contains(validAbilityEntries, abilityEntry.mAbilityID, &PokemonAbilityEntry::mAbilityID);
			},
		};

		std::ranges::stable_partition(validAbilityEntries,
									  [](const PokemonAbilityEntry &abilityEntry) { return abilityEntry.mAbilityID == EMPTY_ABILITY_ID; });

		std::size_t destinationIndex{0};

		for (const PokemonAbilityEntry &abilityEntry :
			 abilityEntries | std::views::filter([](const PokemonAbilityEntry &abilityEntry) noexcept {
				 return abilityEntry.mAbilityID != EMPTY_ABILITY_ID;
			 }))
		{
			const ub inheritanceChance{
				abilityEntry.mClassification == AbilityClassification::Hidden ? HIDDEN_ABILITY_CHANCE : REGULAR_ABILITY_CHANCE,
			};

			if (randomSources.mUnsigned.get()(BREEDING_ABILITY_MINIMUM, BREEDING_ABILITY_MAXIMUM) > inheritanceChance
				|| hasAbilityEntry(abilityEntry))
			{
				continue;
			}

			validAbilityEntries.at(destinationIndex++) = abilityEntry;
		}

		std::ranges::stable_partition(validAbilityEntries,
									  [](const PokemonAbilityEntry &abilityEntry) { return abilityEntry.mAbilityID != EMPTY_ABILITY_ID; });

		return {};
	}

	ATTR_NODISCARD std::expected<void, ItemError> getItemsFromItemPool(std::array<ItemID, MAX_ITEMS_PER_POKEMON> &validItemEntries,
																	   const std::span<const PokemonItemEntry> itemPool,
																	   const ItemRegistry &itemRegistry,
																	   const BattleRandomSources &randomSources)
	{
		std::vector<PokemonItemEntry> candidates;

		for (const PokemonItemEntry &entry : itemPool)
		{
			if (entry.mItemID == EMPTY_ITEM_ID)
			{
				continue;
			}

			if (itemRegistry.getItemMetadata(entry.mItemID) == nullptr)
			{
				return std::unexpected{ItemError::MISSING_ITEM_METADATA};
			}

			if (!std::ranges::contains(candidates, entry.mItemID, &PokemonItemEntry::mItemID))
			{
				candidates.emplace_back(entry);
			}
		}

		// If there is no valid items in the pool, just return
		if (candidates.empty())
		{
			return {};
		}

		// Chances are probabilities in [0, 1]; the real source yields [0, 1), so 1.0 always passes and 0.0 never does.
		std::erase_if(candidates,
					  [&randomSources](const PokemonItemEntry &entry) { return randomSources.mReal.get()(0.0, 1.0) >= entry.mChance; });

		// Every chance roll failed, so the Pokemon holds no item.
		if (candidates.empty())
		{
			return {};
		}

		const std::size_t maxSelectableCount{std::min(candidates.size(), validItemEntries.size())};

		const std::size_t selectedCount{std::max(maxSelectableCount, static_cast<std::size_t>(MIN_ITEMS_FROM_POOL_PER_POKEMON_ROLL))};

		for (const std::size_t index : std::views::iota(std::size_t{0}, selectedCount))
		{
			const std::size_t candidateIndex{
				randomSources.mIndex.get()(0, candidates.size() - 1),
			};

			validItemEntries.at(index) = candidates.at(candidateIndex).mItemID;
			candidates.at(candidateIndex) = candidates.back();
			candidates.pop_back();
		}

		return {};
	}

	ATTR_NODISCARD std::expected<void, MoveError> fillWithValidMoves(std::array<MoveID, MAX_MOVES_PER_POKEMON> &moveIDs,
																	 const MoveRegistry &moveRegistry, const LearnsetMeta &learnsetMeta,
																	 const PokemonEncounter &encounterData, const us pokemonEncounterLevel)
	{
		const auto getEntriesThatMeetLevelCapByAcquisition
			= [pokemonEncounterLevel, &learnsetMeta](const AcquisitionMethod method) -> std::vector<MoveLearnEntry> {
			std::vector<MoveLearnEntry> entriesThatMeetLevelCapFilteredByMethod{
				std::ranges::to<std::vector<MoveLearnEntry>>(
					learnsetMeta.mEntries | std::views::filter([pokemonEncounterLevel, method](const MoveLearnEntry &entry) {
						return entry.mLevelRequirement <= pokemonEncounterLevel && entry.mAcquisitionMethod == method;
					})),
			};

			// Sort to have highest level moves at the front
			std::ranges::sort(entriesThatMeetLevelCapFilteredByMethod, std::ranges::greater{}, &MoveLearnEntry::mLevelRequirement);

			// Remove duplicate entries
			std::unordered_set<MoveID> seenMoveIDs;

			std::erase_if(entriesThatMeetLevelCapFilteredByMethod,
						  [&seenMoveIDs](const MoveLearnEntry &entry) { return !seenMoveIDs.insert(entry.mMoveID).second; });

			return entriesThatMeetLevelCapFilteredByMethod;
		};

		const std::vector<MoveLearnEntry> levelUpEntriesThatMeetLevelCap{
			getEntriesThatMeetLevelCapByAcquisition(AcquisitionMethod::LevelUp),
		};

		moveIDs.fill(EMPTY_MOVE_ID);

		// Last entry goes into index 0, and so on
		std::ranges::transform(levelUpEntriesThatMeetLevelCap | std::views::take(MAX_MOVES_PER_POKEMON) | std::views::reverse,
							   moveIDs.begin(), [](const MoveLearnEntry &moveLearnEntry) { return moveLearnEntry.mMoveID; });

		if (encounterData.mOrigin == PokemonOrigin::Egg)
		{
			std::vector<MoveLearnEntry> eggMoveEntriesThatMeetLevelCap{getEntriesThatMeetLevelCapByAcquisition(AcquisitionMethod::Egg)};

			const std::vector<MoveLearnEntry> selectedEggEntries{
				std::ranges::to<std::vector<MoveLearnEntry>>(eggMoveEntriesThatMeetLevelCap | std::views::take(MAX_MOVES_PER_POKEMON)
															 | std::views::reverse),
			};

			std::ranges::replace_if(
				moveIDs,
				[&selectedEggEntries](const MoveID &moveID) {
					return std::ranges::contains(selectedEggEntries, moveID, &MoveLearnEntry::mMoveID);
				},
				EMPTY_MOVE_ID);

			std::ranges::stable_partition(moveIDs, [](const MoveID moveID) { return moveID == EMPTY_MOVE_ID; });
			std::ranges::transform(selectedEggEntries, moveIDs.begin(),
								   [](const MoveLearnEntry &moveLearnEntry) { return moveLearnEntry.mMoveID; });
		}

		std::ranges::stable_partition(moveIDs, [](const MoveID moveID) { return moveID != EMPTY_MOVE_ID; });

		if (const std::expected<void, MoveError> error{validateMoveMetadata(moveIDs, moveRegistry)}; !error.has_value())
		{
			moveIDs.fill(EMPTY_MOVE_ID);
			return std::unexpected{error.error()};
		}

		return {};
	}

	ATTR_NODISCARD std::expected<PokemonGender, PokemonError> selectRandomGender(std::span<const PokemonGenderEntry> genderPool,
																				 const BattleRandomSources &randomSources)
	{
		const auto isValidChance{[](const PokemonGenderEntry &entry) { return std::isfinite(entry.mChance) && entry.mChance > 0.0; }};

		double totalChance{0.0};

		for (const PokemonGenderEntry &entry : genderPool)
		{
			if (isValidChance(entry))
			{
				totalChance += entry.mChance;
			}
		}

		// No weighted entries (unfilled pool) means the species has no defined gender
		if (!std::isfinite(totalChance) || totalChance <= 0.0)
		{
			return std::unexpected{PokemonError::NO_VALID_GENDER_ENTRY_WEIGHTS};
		}

		const double selectedChance{randomSources.mReal.get()(0.0, totalChance)};
		double cumulativeChance{0.0};
		PokemonGender result{PokemonGender::Genderless};

		for (const PokemonGenderEntry &entry : genderPool)
		{
			if (!isValidChance(entry))
			{
				continue;
			}

			cumulativeChance += entry.mChance;
			result = entry.mGender; // Falls back to the last valid entry if rounding leaves selectedChance >= total

			if (selectedChance < cumulativeChance)
			{
				break;
			}
		}

		return result;
	}

	ATTR_NODISCARD std::expected<us, PokemonError> getPokemonLevel(const std::optional<us> &pokemonLevel,
																   const PokemonEncounter &encounterData,
																   const BattleRandomSources &randomSources)
	{
		const auto isInvalidLevel{[](const us level) { return level < MIN_POKEMON_LEVEL || level > MAX_POKEMON_LEVEL; }};

		if (pokemonLevel.has_value())
		{
			if (isInvalidLevel(pokemonLevel.value()))
			{
				return std::unexpected{PokemonError::INVALID_LEVEL};
			}

			return pokemonLevel.value();
		}

		const std::expected<us, PokemonError> encounterLevel{
			std::visit(
				[&randomSources](const auto &policy) {
					using Policy = std::decay_t<decltype(policy)>;
					using LevelResult = std::expected<us, PokemonError>;

					if constexpr (std::is_same_v<Policy, SetLevelEncounter>)
					{
						return LevelResult{policy.mLevel};
					}
					else
					{
						if (policy.mMinLevel > policy.mMaxLevel)
						{
							return LevelResult{std::unexpected{PokemonError::INVALID_LEVEL}};
						}

						return LevelResult{static_cast<us>(randomSources.mIndex.get()(policy.mMinLevel, policy.mMaxLevel))};
					}
				},
				encounterData.mLevel),
		};

		if (!encounterLevel.has_value())
		{
			return std::unexpected{encounterLevel.error()};
		}

		if (isInvalidLevel(encounterLevel.value()))
		{
			return std::unexpected{PokemonError::INVALID_LEVEL};
		}

		return encounterLevel.value();
	}
} // namespace PocketCore::Pokemon

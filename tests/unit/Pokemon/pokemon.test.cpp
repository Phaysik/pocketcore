/*! @file pokemon.test.cpp
	@brief C++ file for running tests for the PokemonRegistry.
	@date 11/30/2026
	@since 0.4.0
	@version 0.12.58
	@author Matthew Moore
*/

#include "Pokemon/pokemon.h"

#include <algorithm>
#include <array>
#include <expected>
#include <sstream>
#include <string_view>

#include "Ability/abilityID.h"
#include "Ability/builtInAbilityID.h"
#include "Configuration/constants.h"
#include "Configuration/statusRegistryConfiguration.h"
#include "Core/typedefs.h"
#include "EggGroup/builtInEggGroupID.h"
#include "EggGroup/eggGroupID.h"
#include "Interaction/interaction.h"
#include "Interaction/interactionApplicationError.h"
#include "Item/builtInItemID.h"
#include "Item/itemID.h"
#include "Learnset/builtInLearnsetID.h"
#include "Move/builtInMoveID.h"
#include "Move/moveID.h"
#include "Move/moveMeta.h"
#include "Nature/builtInNatureID.h"
#include "Nature/natureID.h"
#include "Pokemon/builtInPokemonID.h"
#include "Pokemon/pokemon.testHelper.h"
#include "Pokemon/pokemonMeta.h"
#include "Pokemon/pokemonStats.h"
#include "Registry/natureRegistry.h"
#include "Registry/registryProvider.h"
#include "Registry/registryProvider.testHelper.h"
#include "Registry/statusRegistry.h"
#include "Ruleset/rulesetPolicy.h"
#include "Status/builtInStatusID.h"
#include "Status/statusID.h"
#include "Status/statusMeta.h"
#include "Type/builtInTypeID.h"
#include "Type/typeID.h"
#include "Validation/Pokemon/pokemonError.h"
#include "Validation/Registry/registryError.h"

#include <catch2/catch_test_macros.hpp>

using PocketCore::Ability::AbilityID;
using PocketCore::Ability::BuiltinAbilityID;
using PocketCore::Ability::toAbilityID;
using PocketCore::Configuration::MAX_ABILITIES_PER_POKEMON;
using PocketCore::Configuration::MAX_EGG_GROUPS_PER_POKEMON;
using PocketCore::Configuration::MAX_ITEMS_PER_POKEMON;
using PocketCore::Configuration::MAX_MOVES_PER_POKEMON;
using PocketCore::Configuration::MAX_NATURES_PER_POKEMON;
using PocketCore::Configuration::MAX_NON_VOLATILE_STATUSES_PER_POKEMON;
using PocketCore::Configuration::MAX_TYPES_PER_POKEMON;
using PocketCore::Configuration::StatusRegistryConfiguration;
using PocketCore::Core::ub;
using PocketCore::Core::us;
using PocketCore::EggGroup::BuiltinEggGroupID;
using PocketCore::EggGroup::EggGroupID;
using PocketCore::EggGroup::toEggGroupID;
using PocketCore::Interaction::InteractionAction;
using PocketCore::Interaction::InteractionApplicationError;
using PocketCore::Item::BuiltinItemID;
using PocketCore::Item::ItemID;
using PocketCore::Item::NO_ITEM_ID;
using PocketCore::Item::toItemID;
using PocketCore::Learnset::BuiltinLearnsetID;
using PocketCore::Learnset::toLearnsetID;
using PocketCore::Move::BuiltinMoveID;
using PocketCore::Move::EMPTY_MOVE_ID;
using PocketCore::Move::MoveID;
using PocketCore::Move::MoveMeta;
using PocketCore::Move::toMoveID;
using PocketCore::Nature::BuiltinNatureID;
using PocketCore::Nature::NatureID;
using PocketCore::Nature::NO_NATURE_ID;
using PocketCore::Nature::toNatureID;
using PocketCore::Pokemon::BuiltinPokemonID;
using PocketCore::Pokemon::Pokemon;
using PocketCore::Pokemon::POKEMON_STAT_COUNT;
using PocketCore::Pokemon::PokemonAbilityEntry;
using PocketCore::Pokemon::PokemonGender;
using PocketCore::Pokemon::PokemonMeta;
using PocketCore::Pokemon::PokemonStats;
using PocketCore::Pokemon::toPokemonID;
using PocketCore::Registry::Nature::NatureRegistry;
using PocketCore::Registry::RegistryProvider;
using PocketCore::Registry::Status::StatusRegistry;
using PocketCore::Ruleset::RulesetPolicy;
using PocketCore::Status::BuiltinStatusID;
using PocketCore::Status::NO_STATUS_ID;
using PocketCore::Status::StatusClassification;
using PocketCore::Status::StatusID;
using PocketCore::Status::toStatusID;
using PocketCore::Testing::checkStats;
using PocketCore::Testing::getDefaultInitializedRegistryProvider;
using PocketCore::Testing::makePokemon;
using PocketCore::Type::BuiltinTypeID;
using PocketCore::Type::toTypeID;
using PocketCore::Type::TypeID;
using PocketCore::Validation::Pokemon::PokemonError;
using PocketCore::Validation::Registry::RegistryError;

// NOLINTBEGIN(misc-const-correctness,cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers,readability-function-cognitive-complexity)

SCENARIO("Pokemon")
{
	RegistryProvider provider{getDefaultInitializedRegistryProvider()};
	const NatureRegistry natureRegistry{*provider.mNatureRegistry};

	GIVEN("constructors")
	{
		WHEN("creating a Pokemon with empty move slots and zero move PP")
		{
			Pokemon pokemon{
    			{
    				.mName = "TestMon",
    				.mBaseStats = {
    					.mMaxHealth = 100,
    					.mAttack = 100,
    					.mDefense = 100,
    					.mSpAttack = 100,
    					.mSpDefense = 100,
    					.mSpeed = 100,
    				},
    				.mTypeIDs = {toTypeID(BuiltinTypeID::Dark)},
    				.mPokemonID = toPokemonID(BuiltinPokemonID::None),
    				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::None),
    			},
				100,
				{{{.mAbilityID = toAbilityID(BuiltinAbilityID::CloudNine)}}},
				{toItemID(BuiltinItemID::ChestoBerry)},
				{toNatureID(BuiltinNatureID::Hardy)},
				natureRegistry,
				{},
				{},
				PokemonGender::Male,
			};

			THEN("the fields are properly defaulted")
			{
				CHECK((std::ranges::all_of(pokemon.getMoveIDsArray(), [](const MoveID &moveID) { return moveID == EMPTY_MOVE_ID; })));
				CHECK((std::ranges::all_of(pokemon.getMaxPPArray(), [](const ub maxPP) { return maxPP == 0; })));
				CHECK((std::ranges::all_of(pokemon.getCurrentPPArray(), [](const ub currentPP) { return currentPP == 0; })));
				CHECK((pokemon.getLevelDamageFactor() == 42));
			}
		}

		WHEN("creating a Pokemon with move slots and move PP")
		{
			Pokemon pokemon{
				{
					.mName = "TestMon",
					.mBaseStats = {
						.mMaxHealth = 100,
						.mAttack = 100,
						.mDefense = 100,
						.mSpAttack = 100,
						.mSpDefense = 100,
						.mSpeed = 100,
					},
					.mTypeIDs = {toTypeID(BuiltinTypeID::Dark)},
					.mPokemonID = toPokemonID(BuiltinPokemonID::None),
					.mLearnsetID = toLearnsetID(BuiltinLearnsetID::None),
				},
				{
				    {
						{
    						.mMoveID = toMoveID(BuiltinMoveID::Facade),
    						.mPPMaxAmount = 10,
    						.mPPDefaultAmount = 10,
						},
						{
    						.mMoveID = toMoveID(BuiltinMoveID::Facade),
    						.mPPMaxAmount = 10,
    						.mPPDefaultAmount = 10,
						},
						{
    						.mMoveID = toMoveID(BuiltinMoveID::Facade),
    						.mPPMaxAmount = 10,
    						.mPPDefaultAmount = 10,
						},
						{
    						.mMoveID = toMoveID(BuiltinMoveID::Facade),
    						.mPPMaxAmount = 10,
    						.mPPDefaultAmount = 10,
						},
					},
				},
				100,
				{{{.mAbilityID = toAbilityID(BuiltinAbilityID::CloudNine)}}},
				{toItemID(BuiltinItemID::ChestoBerry)},
				{toNatureID(BuiltinNatureID::Hardy)},
				natureRegistry,
				{},
				{},
				PokemonGender::Male,
			};

			THEN("the fields are properly defaulted")
			{
				CHECK((std::ranges::all_of(pokemon.getMoveIDsArray(),
										   [](const MoveID &moveID) { return moveID == toMoveID(BuiltinMoveID::Facade); })));
				CHECK((std::ranges::all_of(pokemon.getMaxPPArray(), [](const ub maxPP) { return maxPP == 10; })));
				CHECK((std::ranges::all_of(pokemon.getCurrentPPArray(), [](const ub currentPP) { return currentPP == 10; })));
				CHECK((pokemon.getLevelDamageFactor() == 42));
			}
		}

		GIVEN("species metadata with base stats outside the allowed bounds")
		{
			PokemonMeta meta{
				.mName = "TestMon",
				.mBaseStats = {.mMaxHealth = 0, .mAttack = 256, .mDefense = 0, .mSpAttack = 256, .mSpDefense = 0, .mSpeed = 256},
				.mPokemonID = toPokemonID(BuiltinPokemonID::None),
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::None),
			};

			WHEN("creating a Pokemon with empty move slots")
			{
				Pokemon pokemon{
					meta, 100, {}, {}, {toNatureID(BuiltinNatureID::Hardy)}, natureRegistry, {}, {}, PokemonGender::Male,
				};

				THEN("the base stats are clamped to 1 and 255")
				{
					CHECK(checkStats(pokemon, 112, 112, 515, 7, 515, 7, 515));
				}
			}

			WHEN("creating a Pokemon with move slots")
			{
				Pokemon pokemon{
					meta, {}, 100, {}, {}, {toNatureID(BuiltinNatureID::Hardy)}, natureRegistry, {}, {}, PokemonGender::Male,
				};

				THEN("the base stats are clamped to 1 and 255")
				{
					CHECK(checkStats(pokemon, 112, 112, 515, 7, 515, 7, 515));
				}
			}
		}
	}

	GIVEN("move metadata used to construct a Pokemon")
	{
		const PokemonMeta pokemonMeta{.mName = "SnapshotMon"};
		std::array<MoveMeta, MAX_MOVES_PER_POKEMON> moveMetas{
			{
				{
					.mMoveID = toMoveID(BuiltinMoveID::Facade),
					.mPPMaxAmount = 24,
					.mPPDefaultAmount = 15,
				},
				{
					.mMoveID = toMoveID(BuiltinMoveID::Pound),
					.mPPMaxAmount = 56,
					.mPPDefaultAmount = 35,
				},
			},
		};
		const std::array<ub, MAX_MOVES_PER_POKEMON> expectedMaxPP{15, 35};
		const Pokemon pokemon{pokemonMeta, moveMetas, 100, {}, {}, {}, natureRegistry, {}, {}, PokemonGender::Male};

		REQUIRE(std::ranges::equal(pokemon.getMaxPPArray(), expectedMaxPP));

		WHEN("the source move metadata's maximum PP changes after construction")
		{
			for (MoveMeta &moveMeta : moveMetas)
			{
				moveMeta.mPPMaxAmount = 1;
			}

			THEN("the Pokemon retains its original maximum PP snapshots for every slot")
			{
				CHECK(std::ranges::equal(pokemon.getMaxPPArray(), expectedMaxPP));
			}
		}
	}

	GIVEN("get/set name")
	{
		Pokemon pokemon{makePokemon({.mMetadata = {.mName = "Name"}})};

		WHEN("calling getName")
		{
			THEN("the name matches")
			{
				CHECK(("Name" == pokemon.getName()));
			}
		}

		WHEN("calling setName")
		{
			pokemon.setName("ChangedName");

			THEN("the pokemon's name is properly updated")
			{
				CHECK(("ChangedName" == pokemon.getName()));
			}
		}
	}

	GIVEN("get/set arrays")
	{
		GIVEN("status array")
		{
			Pokemon pokemon{makePokemon({.mNonVolatileStatusIDs = {toStatusID(BuiltinStatusID::Freeze)}})};

			WHEN("calling getStatusIDsArray")
			{
				THEN("the statuses match")
				{
					CHECK(
						std::ranges::equal(std::array<StatusID, MAX_NON_VOLATILE_STATUSES_PER_POKEMON>{toStatusID(BuiltinStatusID::Freeze)},
										   pokemon.getStatusIDsArray()));
				}
			}

			WHEN("calling setNonVolatileStatusIDsArray")
			{
				pokemon.setNonVolatileStatusIDsArray({toStatusID(BuiltinStatusID::Burn)});

				THEN("the pokemon's statuses are properly updated")
				{
					CHECK(std::ranges::equal(std::array<StatusID, MAX_NON_VOLATILE_STATUSES_PER_POKEMON>{toStatusID(BuiltinStatusID::Burn)},
											 pokemon.getStatusIDsArray()));
				}
			}
		}

		GIVEN("move array")
		{
			Pokemon pokemon{makePokemon({.mMoveMetas = {{{.mMoveID = toMoveID(BuiltinMoveID::HydroSteam)}}}})};

			WHEN("calling getMoveIDsArray")
			{
				THEN("the moves match")
				{
					CHECK(std::ranges::equal(std::array<MoveID, MAX_MOVES_PER_POKEMON>{toMoveID(BuiltinMoveID::HydroSteam)},
											 pokemon.getMoveIDsArray()));
				}
			}

			WHEN("calling setMovesArrays")
			{
				MoveMeta meta{.mMoveID = toMoveID(BuiltinMoveID::Facade), .mPPMaxAmount = 5, .mPPDefaultAmount = 2};
				pokemon.setMovesArrays({meta});

				THEN("the pokemon's move IDs, and PP amounts are properly updated")
				{
					CHECK((pokemon.getMoveID(0) == toMoveID(BuiltinMoveID::Facade)));
					CHECK((pokemon.getMaxPP(0) == 2));
					CHECK((pokemon.getCurrentPP(0) == 2));
				}
			}
		}

		GIVEN("max pp array")
		{
			Pokemon pokemon{
				makePokemon(
					{.mMoveMetas = {{{.mMoveID = toMoveID(BuiltinMoveID::Pound), .mPPMaxAmount = 32, .mPPDefaultAmount = 20}, {}}}}),
			};

			WHEN("calling getMaxPPArray")
			{
				THEN("the max pps match")
				{
					CHECK(std::ranges::equal(std::array<ub, MAX_MOVES_PER_POKEMON>{20, 0, 0, 0}, pokemon.getMaxPPArray()));
				}
			}

			GIVEN("setMaxPPArray")
			{
				WHEN("calling with a maximum PP of 0 for an occupied slot")
				{
					std::expected<void, PokemonError> result{pokemon.setMaxPPArray({0, 0, 0, 0})};

					THEN("it returns INVALID_MAX_PP and the PP is unchanged")
					{
						REQUIRE_FALSE(result.has_value());
						CHECK((result.error() == PokemonError::INVALID_MAX_PP));
						CHECK((pokemon.getMaxPP(0) == 20));
						CHECK((pokemon.getCurrentPP(0) == 20));
					}
				}

				WHEN("calling with a non-zero maximum PP for an empty slot")
				{
					std::expected<void, PokemonError> result{pokemon.setMaxPPArray({24, 5, 0, 0})};

					THEN("it returns INVALID_MAX_PP and no slot is changed")
					{
						REQUIRE_FALSE(result.has_value());
						CHECK((result.error() == PokemonError::INVALID_MAX_PP));
						CHECK((pokemon.getMaxPP(0) == 20));
						CHECK((pokemon.getMaxPP(1) == 0));
					}
				}

				WHEN("raising the maximum PP")
				{
					std::expected<void, PokemonError> result{pokemon.setMaxPPArray({24, 0, 0, 0})};

					THEN("the maximum PP is updated and the current PP is unchanged")
					{
						REQUIRE(result.has_value());
						CHECK((pokemon.getMaxPP(0) == 24));
						CHECK((pokemon.getCurrentPP(0) == 20));
					}
				}

				WHEN("lowering the maximum PP below the current PP")
				{
					std::expected<void, PokemonError> result{pokemon.setMaxPPArray({10, 0, 0, 0})};

					THEN("the current PP is lowered to the new maximum")
					{
						REQUIRE(result.has_value());
						CHECK((pokemon.getMaxPP(0) == 10));
						CHECK((pokemon.getCurrentPP(0) == 10));
					}
				}
			}
		}

		GIVEN("current pp array")
		{
			Pokemon pokemon{
				makePokemon({.mMoveMetas = {{{.mMoveID = toMoveID(BuiltinMoveID::Pound), .mPPMaxAmount = 5, .mPPDefaultAmount = 5}, {}}}}),
			};

			WHEN("calling getCurrentPPArray")
			{
				THEN("the current pps match")
				{
					CHECK(std::ranges::equal(std::array<ub, MAX_MOVES_PER_POKEMON>{5, 0, 0, 0}, pokemon.getCurrentPPArray()));
				}
			}

			GIVEN("setCurrentPPArray")
			{
				WHEN("calling with a current PP amount on an empty slot")
				{
					pokemon.setCurrentPPArray({1, 1});

					THEN("the pokemon's current pp is updated for the non-empty slot and left unchanged for the empty slot")
					{
						CHECK((pokemon.getCurrentPP(0) == 1));
						CHECK((pokemon.getCurrentPP(1) == 0));
					}
				}

				WHEN("calling with a current PP amount lower than the max PP amount")
				{
					pokemon.setCurrentPPArray({1});

					THEN("the pokemon's current pps are properly updated")
					{
						CHECK(std::ranges::equal(std::array<ub, MAX_MOVES_PER_POKEMON>{1}, pokemon.getCurrentPPArray()));
					}
				}

				WHEN("calling with a current PP amount greater than the max PP amount")
				{
					pokemon.setCurrentPPArray({6});

					THEN("the pokemon's current pps are clamped to their maximum")
					{
						CHECK(std::ranges::equal(std::array<ub, MAX_MOVES_PER_POKEMON>{5}, pokemon.getCurrentPPArray()));
					}
				}
			}
		}

		GIVEN("type array")
		{
			Pokemon pokemon{makePokemon({.mMetadata = {.mTypeIDs = {toTypeID(BuiltinTypeID::Bug)}}})};

			WHEN("calling getTypesIDsArray")
			{
				THEN("the types match")
				{
					CHECK(std::ranges::equal(std::array<TypeID, MAX_TYPES_PER_POKEMON>{toTypeID(BuiltinTypeID::Bug)},
											 pokemon.getTypeIDsArray()));
				}
			}

			WHEN("calling setTypeIDsArray")
			{
				pokemon.setTypeIDsArray({toTypeID(BuiltinTypeID::Fire)});

				THEN("the pokemon's types are properly updated")
				{
					CHECK(std::ranges::equal(std::array<TypeID, MAX_TYPES_PER_POKEMON>{toTypeID(BuiltinTypeID::Fire)},
											 pokemon.getTypeIDsArray()));
				}
			}
		}

		GIVEN("ability array")
		{
			Pokemon pokemon{
				makePokemon({
					.mAbilityEntries = {{{.mAbilityID = toAbilityID(BuiltinAbilityID::AirLock)}}},
				}),
			};

			WHEN("calling getAbilityEntriesArray")
			{
				THEN("the abilities match")
				{
					CHECK(std::ranges::equal(std::array<PokemonAbilityEntry, MAX_ABILITIES_PER_POKEMON>{{{.mAbilityID = toAbilityID(
																											  BuiltinAbilityID::AirLock)}}},
											 pokemon.getAbilityEntriesArray()));
				}
			}

			WHEN("calling setAbilityIDsArray")
			{
				pokemon.setAbilityEntriesArray({{{.mAbilityID = toAbilityID(BuiltinAbilityID::CloudNine)}}});

				THEN("the pokemon's abilities are properly updated")
				{
					CHECK(std::ranges::equal(
						std::array<PokemonAbilityEntry, MAX_ABILITIES_PER_POKEMON>{
							{{.mAbilityID = toAbilityID(BuiltinAbilityID::CloudNine)}}},
						pokemon.getAbilityEntriesArray()));
				}
			}
		}

		GIVEN("item array")
		{
			Pokemon pokemon{makePokemon({.mItemIDs = {toItemID(BuiltinItemID::CheriBerry)}})};

			WHEN("calling getItemsIDsArray")
			{
				THEN("the items match")
				{
					CHECK(std::ranges::equal(std::array<ItemID, MAX_ITEMS_PER_POKEMON>{toItemID(BuiltinItemID::CheriBerry)},
											 pokemon.getItemsIDsArray()));
				}
			}

			WHEN("calling setItemIDsArray")
			{
				pokemon.setItemIDsArray({toItemID(BuiltinItemID::ChestoBerry)});

				THEN("the pokemon's items are properly updated")
				{
					CHECK(std::ranges::equal(std::array<ItemID, MAX_ITEMS_PER_POKEMON>{toItemID(BuiltinItemID::ChestoBerry)},
											 pokemon.getItemsIDsArray()));
				}
			}
		}

		GIVEN("nature array")
		{
			Pokemon pokemon{
				makePokemon({
					.mMetadata = {
					    .mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
					},
					.mPokemonIVs = {0, 15, 30, 20, 2, 5},
					.mPokemonEVs = {30, 52, 85, 47, 241, 50},
					.mNatureIDs = {toNatureID(BuiltinNatureID::Hasty)},
					.mHealth = 100,
					.mLevel = 20,
				}),
			};

			WHEN("calling getNatureIDsArray")
			{
				THEN("the natures match")
				{
					CHECK(std::ranges::equal(std::array<NatureID, MAX_NATURES_PER_POKEMON>{toNatureID(BuiltinNatureID::Hasty)},
											 pokemon.getNatureIDsArray()));

					CHECK(checkStats(pokemon, 71, 71, 50, 49, 51, 57, 52));
				}
			}

			WHEN("calling setNatureIDsArray")
			{
				GIVEN("valid metadata")
				{
					pokemon.setNatureIDsArray({toNatureID(BuiltinNatureID::Lonely)}, natureRegistry);

					THEN("the pokemon's natures are properly updated")
					{
						CHECK(std::ranges::equal(std::array<NatureID, MAX_NATURES_PER_POKEMON>{toNatureID(BuiltinNatureID::Lonely)},
												 pokemon.getNatureIDsArray()));

						CHECK(checkStats(pokemon, 71, 71, 55, 49, 51, 57, 48));
					}
				}

				GIVEN("invalid metadata")
				{
					pokemon.setNatureIDsArray({NatureID{200}}, natureRegistry);

					THEN("the pokemon's natures are not updated")
					{
						CHECK(std::ranges::equal(std::array<NatureID, MAX_NATURES_PER_POKEMON>{toNatureID(BuiltinNatureID::Hasty)},
												 pokemon.getNatureIDsArray()));

						CHECK(checkStats(pokemon, 71, 71, 50, 49, 51, 57, 52));
					}
				}
			}
		}

		GIVEN("IV array")
		{
			Pokemon pokemon{
				makePokemon({
					.mMetadata = {
					    .mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
					},
					.mPokemonIVs = {0, 15, 30, 20, 2, 5},
					.mHealth = 100,
					.mLevel = 10,
				}),
			};

			WHEN("calling getPokemonIVsArray")
			{
				std::array<us, POKEMON_STAT_COUNT> expected{0, 15, 30, 20, 2, 5};

				THEN("the IV array matches")
				{
					CHECK(std::ranges::equal(pokemon.getPokemonIVsArray(), expected));

					CHECK(checkStats(pokemon, 40, 40, 26, 28, 27, 25, 25));
				}
			}

			WHEN("calling setPokemonIVsArray")
			{
				GIVEN("a valid set of IVs")
				{
					pokemon.setPokemonIVsArray({0, 3, 8, 9, 31, 22});
					std::array<us, POKEMON_STAT_COUNT> expected{0, 3, 8, 9, 31, 22};

					THEN("the IV array is properly set")
					{
						CHECK(std::ranges::equal(pokemon.getPokemonIVsArray(), expected));

						CHECK(checkStats(pokemon, 40, 40, 25, 25, 25, 28, 27));
					}
				}

				GIVEN("an array with an IV of 32")
				{
					pokemon.setPokemonIVsArray({0, 3, 8, 9, 32, 22});
					std::array<us, POKEMON_STAT_COUNT> expected{0, 15, 30, 20, 2, 5};

					THEN("the IV array is unchanged")
					{
						CHECK(std::ranges::equal(pokemon.getPokemonIVsArray(), expected));

						CHECK(checkStats(pokemon, 40, 40, 26, 28, 27, 25, 25));
					}
				}

				GIVEN("an array with all IVs of 0")
				{
					pokemon.setPokemonIVsArray({0, 0, 0, 0, 0, 0});
					std::array<us, POKEMON_STAT_COUNT> expected{0, 0, 0, 0, 0, 0};

					THEN("the IV array is unchanged")
					{
						CHECK(std::ranges::equal(pokemon.getPokemonIVsArray(), expected));

						CHECK(checkStats(pokemon, 40, 40, 25, 25, 25, 25, 25));
					}
				}

				GIVEN("an array with all IVs of 31")
				{
					pokemon.setPokemonIVsArray({31, 31, 31, 31, 31, 31});
					std::array<us, POKEMON_STAT_COUNT> expected{31, 31, 31, 31, 31, 31};

					THEN("the IV array is unchanged")
					{
						CHECK(std::ranges::equal(pokemon.getPokemonIVsArray(), expected));

						CHECK(checkStats(pokemon, 43, 43, 28, 28, 28, 28, 28));
					}
				}
			}
		}

		GIVEN("EV array")
		{
			Pokemon pokemon{
				makePokemon({
					.mMetadata = {
					    .mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
					},
					.mPokemonEVs = {30, 52, 85, 47, 241, 50},
					.mHealth = 100,
					.mLevel = 10,
				}),
			};

			WHEN("calling getPokemonEV")
			{
				std::array<us, POKEMON_STAT_COUNT> expected{30, 52, 85, 47, 241, 50};

				THEN("the EV array matches")
				{
					CHECK(std::ranges::equal(pokemon.getPokemonEVsArray(), expected));

					CHECK(checkStats(pokemon, 40, 40, 26, 27, 26, 31, 26));
				}
			}

			WHEN("calling setPokemonEVsArray")
			{
				GIVEN("a valid set of EVs")
				{
					pokemon.setPokemonEVsArray({0, 3, 8, 9, 31, 22});
					std::array<us, POKEMON_STAT_COUNT> expected{0, 3, 8, 9, 31, 22};

					THEN("the EV array is properly set")
					{
						CHECK(std::ranges::equal(pokemon.getPokemonEVsArray(), expected));
						CHECK(checkStats(pokemon, 40, 40, 25, 25, 25, 25, 25));
					}
				}

				GIVEN("an array with an EV of 253")
				{
					pokemon.setPokemonEVsArray({0, 3, 253, 9, 32, 22});
					std::array<us, POKEMON_STAT_COUNT> expected{30, 52, 85, 47, 241, 50};

					THEN("the EV array is unchanged")
					{
						CHECK(std::ranges::equal(pokemon.getPokemonEVsArray(), expected));
						CHECK(checkStats(pokemon, 40, 40, 26, 27, 26, 31, 26));
					}
				}

				GIVEN("an array with a sum EV total more than 510")
				{
					pokemon.setPokemonEVsArray({10, 40, 250, 90, 54, 70});
					std::array<us, POKEMON_STAT_COUNT> expected{30, 52, 85, 47, 241, 50};

					THEN("the EV array is unchanged")
					{
						CHECK(std::ranges::equal(pokemon.getPokemonEVsArray(), expected));
						CHECK(checkStats(pokemon, 40, 40, 26, 27, 26, 31, 26));
					}
				}

				GIVEN("an array with all EVs at 0")
				{
					pokemon.setPokemonEVsArray({0, 0, 0, 0, 0, 0});
					std::array<us, POKEMON_STAT_COUNT> expected{0, 0, 0, 0, 0, 0};

					THEN("the EV array is unchanged")
					{
						CHECK(std::ranges::equal(pokemon.getPokemonEVsArray(), expected));
						CHECK(checkStats(pokemon, 40, 40, 25, 25, 25, 25, 25));
					}
				}

				GIVEN("an array with one EV at max value (252)")
				{
					pokemon.setPokemonEVsArray({0, 0, 252, 0, 0, 0});
					std::array<us, POKEMON_STAT_COUNT> expected{0, 0, 252, 0, 0, 0};

					THEN("the EV array is unchanged")
					{
						CHECK(std::ranges::equal(pokemon.getPokemonEVsArray(), expected));
						CHECK(checkStats(pokemon, 40, 40, 25, 31, 25, 25, 25));
					}
				}

				GIVEN("an array with EVs at stat total cap (510)")
				{
					pokemon.setPokemonEVsArray({0, 252, 252, 6, 0, 0});
					std::array<us, POKEMON_STAT_COUNT> expected{0, 252, 252, 6, 0, 0};

					THEN("the EV array is unchanged")
					{
						CHECK(std::ranges::equal(pokemon.getPokemonEVsArray(), expected));
						CHECK(checkStats(pokemon, 40, 40, 31, 31, 25, 25, 25));
					}
				}
			}
		}
	}

	GIVEN("get/set array index")
	{
		GIVEN("status array index")
		{
			Pokemon pokemon{makePokemon({.mNonVolatileStatusIDs = {toStatusID(BuiltinStatusID::Freeze)}})};

			WHEN("calling getStatusID")
			{
				THEN("the status matches")
				{
					CHECK((toStatusID(BuiltinStatusID::Freeze) == pokemon.getStatusID(0)));
				}
			}

			WHEN("calling setNonVolatileStatusID")
			{
				pokemon.setNonVolatileStatusID(0, toStatusID(BuiltinStatusID::Burn));

				THEN("the pokemon's status is properly updated")
				{
					CHECK((toStatusID(BuiltinStatusID::Burn) == pokemon.getStatusID(0)));
				}
			}
		}

		GIVEN("move array index")
		{
			Pokemon pokemon{makePokemon({.mMoveMetas = {{{.mMoveID = toMoveID(BuiltinMoveID::HydroSteam)}}}})};

			WHEN("calling getMoveID")
			{
				THEN("the move matches")
				{
					CHECK((toMoveID(BuiltinMoveID::HydroSteam) == pokemon.getMoveID(0)));
				}
			}

			GIVEN("setMove")
			{
				WHEN("calling with EMPTY_MOVE_ID")
				{
					MoveMeta meta{.mMoveID = EMPTY_MOVE_ID, .mPPMaxAmount = 5, .mPPDefaultAmount = 2};
					pokemon.setMove(0, meta);

					THEN("the pokemon's move ID is set and the PP amounts are set to 0")
					{
						CHECK((pokemon.getMoveID(0) == EMPTY_MOVE_ID));
						CHECK((pokemon.getMaxPP(0) == 0));
						CHECK((pokemon.getCurrentPP(0) == 0));
					}
				}

				WHEN("calling with a current PP amount lower than the max PP amount")
				{
					MoveMeta meta{.mMoveID = toMoveID(BuiltinMoveID::Facade), .mPPMaxAmount = 5, .mPPDefaultAmount = 2};
					pokemon.setMove(0, meta);

					THEN("the pokemon's move is properly updated")
					{
						CHECK((pokemon.getMoveID(0) == toMoveID(BuiltinMoveID::Facade)));
						CHECK((pokemon.getMaxPP(0) == 2));
						CHECK((pokemon.getCurrentPP(0) == 2));
					}
				}

				WHEN("calling with a current PP amount greater than the max PP amount")
				{
					MoveMeta meta{.mMoveID = toMoveID(BuiltinMoveID::Facade), .mPPMaxAmount = 5, .mPPDefaultAmount = 10};
					pokemon.setMove(0, meta);

					THEN("the pokemon's move is properly updated with the current PP clamped to the max PP")
					{
						CHECK((pokemon.getMoveID(0) == toMoveID(BuiltinMoveID::Facade)));
						CHECK((pokemon.getMaxPP(0) == 5));
						CHECK((pokemon.getCurrentPP(0) == 5));
					}
				}
			}
		}

		GIVEN("max pp array index")
		{
			Pokemon pokemon{
				makePokemon({.mMoveMetas = {{{.mMoveID = toMoveID(BuiltinMoveID::Pound), .mPPMaxAmount = 5, .mPPDefaultAmount = 5}, {}}}}),
			};

			WHEN("calling getMaxPP")
			{
				THEN("the max pp matches")
				{
					CHECK((pokemon.getMaxPP(0) == 5));
				}
			}

			GIVEN("setMaxPP")
			{
				WHEN("calling with a max PP index greater than the move array size")
				{
					ub slotIndex{7};
					std::expected<void, PokemonError> result{pokemon.setMaxPP(slotIndex, 5)};

					THEN("it returns INVALID_MOVE_SLOT")
					{
						REQUIRE_FALSE(result.has_value());
						CHECK((result.error() == PokemonError::INVALID_MOVE_SLOT));
					}
				}

				WHEN("calling with a max PP amount on an empty slot")
				{
					std::expected<void, PokemonError> result{pokemon.setMaxPP(1, 5)};

					THEN("it returns EMPTY_MOVE_SLOT")
					{
						REQUIRE_FALSE(result.has_value());
						CHECK((result.error() == PokemonError::EMPTY_MOVE_SLOT));
					}
				}

				WHEN("calling with a max PP amount of 0")
				{
					std::expected<void, PokemonError> result{pokemon.setMaxPP(0, 0)};

					THEN("it returns INVALID_MAX_PP")
					{
						REQUIRE_FALSE(result.has_value());
						CHECK((result.error() == PokemonError::INVALID_MAX_PP));
					}
				}

				WHEN("calling with a lower max pp amount than previously")
				{
					std::expected<void, PokemonError> result{pokemon.setMaxPP(0, 1)};

					THEN("the pokemon's max pp is properly updated and the current pp is shrunk to the new max")
					{
						REQUIRE(result.has_value());
						CHECK((pokemon.getMaxPP(0) == 1));
						CHECK((pokemon.getCurrentPP(0) == 1));
					}
				}

				WHEN("calling with a higher max pp amount than previously")
				{
					std::expected<void, PokemonError> result{pokemon.setMaxPP(0, 10)};

					THEN("the pokemon's max pp is updated and the current pp stays the same")
					{
						REQUIRE(result.has_value());
						CHECK((pokemon.getMaxPP(0) == 10));
						CHECK((pokemon.getCurrentPP(0) == 5));
					}
				}
			}
		}

		GIVEN("current pp array index")
		{
			Pokemon pokemon{
				makePokemon({.mMoveMetas = {{{.mMoveID = toMoveID(BuiltinMoveID::Pound), .mPPMaxAmount = 5, .mPPDefaultAmount = 5}, {}}}}),
			};

			WHEN("calling getCurrentPP")
			{
				THEN("the current pp matches")
				{
					CHECK((pokemon.getCurrentPP(0) == 5));
				}
			}

			GIVEN("setCurrentPP")
			{
				WHEN("calling with a current PP amount on an empty slot")
				{
					pokemon.setCurrentPP(1, 5);

					THEN("the pokemon's current pp is unchanged")
					{
						CHECK((pokemon.getCurrentPP(1) == 0));
					}
				}

				WHEN("calling with a current PP amount lower than the max PP amount")
				{
					pokemon.setCurrentPP(0, 1);

					THEN("the pokemon's current pp is properly updated")
					{
						CHECK((pokemon.getCurrentPP(0) == 1));
					}
				}

				WHEN("calling with a current PP amount greater than the max PP amount")
				{
					pokemon.setCurrentPP(0, 6);

					THEN("the pokemon's current pp is clamped to the maximum")
					{
						CHECK((pokemon.getCurrentPP(0) == 5));
					}
				}
			}
		}

		GIVEN("type array index")
		{
			Pokemon pokemon{makePokemon({.mMetadata = {.mTypeIDs = {toTypeID(BuiltinTypeID::Bug)}}})};

			WHEN("calling getTypeID")
			{
				THEN("the type matches")
				{
					CHECK((toTypeID(BuiltinTypeID::Bug) == pokemon.getTypeID(0)));
				}
			}

			WHEN("calling setTypeID")
			{
				pokemon.setTypeID(0, toTypeID(BuiltinTypeID::Fire));

				THEN("the pokemon's type is properly updated")
				{
					CHECK((toTypeID(BuiltinTypeID::Fire) == pokemon.getTypeID(0)));
				}
			}
		}

		GIVEN("ability array index")
		{
			Pokemon pokemon{makePokemon({.mAbilityEntries = {{{.mAbilityID = toAbilityID(BuiltinAbilityID::AirLock)}}}})};

			WHEN("calling getAbilityID")
			{
				THEN("the ability matches")
				{
					PokemonAbilityEntry expected{.mAbilityID = toAbilityID(BuiltinAbilityID::AirLock)};
					CHECK((pokemon.getAbilityEntry(0) == expected));
				}
			}

			WHEN("calling setAbilityID")
			{
				pokemon.setAbilityEntry(0, {.mAbilityID = toAbilityID(BuiltinAbilityID::CloudNine)});

				THEN("the pokemon's ability is properly updated")
				{
					PokemonAbilityEntry expected{.mAbilityID = toAbilityID(BuiltinAbilityID::CloudNine)};
					CHECK((pokemon.getAbilityEntry(0) == expected));
				}
			}
		}

		GIVEN("item array index")
		{
			Pokemon pokemon{makePokemon({.mItemIDs = {toItemID(BuiltinItemID::CheriBerry)}})};

			WHEN("calling getItemID")
			{
				THEN("the item matches")
				{
					CHECK((toItemID(BuiltinItemID::CheriBerry) == pokemon.getItemID(0)));
				}
			}

			WHEN("calling setItemID")
			{
				pokemon.setItemID(0, toItemID(BuiltinItemID::ChestoBerry));

				THEN("the pokemon's item is properly updated")
				{
					CHECK((toItemID(BuiltinItemID::ChestoBerry) == pokemon.getItemID(0)));
				}
			}
		}

		GIVEN("nature array index")
		{
			Pokemon pokemon{
				makePokemon({
					.mMetadata = {
					    .mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
					},
					.mPokemonIVs = {0, 15, 30, 20, 2, 5},
					.mPokemonEVs = {30, 52, 85, 47, 241, 50},
					.mNatureIDs = {toNatureID(BuiltinNatureID::Hasty)},
					.mHealth = 100,
					.mLevel = 20,
				}),
			};

			WHEN("calling getNatureID")
			{
				THEN("the nature matches")
				{
					CHECK((toNatureID(BuiltinNatureID::Hasty) == pokemon.getNatureID(0)));

					CHECK(checkStats(pokemon, 71, 71, 50, 49, 51, 57, 52));
				}
			}

			WHEN("calling setNatureID")
			{
				GIVEN("valid metadata")
				{
					pokemon.setNatureID(0, toNatureID(BuiltinNatureID::Lonely), natureRegistry);

					THEN("the pokemon's nature is properly updated")
					{
						CHECK((toNatureID(BuiltinNatureID::Lonely) == pokemon.getNatureID(0)));

						CHECK(checkStats(pokemon, 71, 71, 55, 49, 51, 57, 48));
					}
				}

				GIVEN("invalid metadata")
				{
					pokemon.setNatureID(0, NatureID{500}, natureRegistry);

					THEN("the pokemon's nature is not updated")
					{
						CHECK((pokemon.getNatureID(0) == toNatureID(BuiltinNatureID::Hasty)));

						CHECK(checkStats(pokemon, 71, 71, 50, 49, 51, 57, 52));
					}
				}

				GIVEN("a nature that would have no rounding up with stats")
				{
					pokemon.setPokemonIV(4, 0);
					pokemon.setPokemonEV(4, 100);
					pokemon.setNatureID(0, toNatureID(BuiltinNatureID::Gentle), natureRegistry);

					THEN("the pokemon's nature properly updated and the stats reflect the new nature")
					{
						CHECK((pokemon.getNatureID(0) == toNatureID(BuiltinNatureID::Gentle)));

						CHECK(checkStats(pokemon, 71, 71, 50, 49, 51, 55, 48));
					}
				}

				GIVEN("a nature that would have no rounding down with stats")
				{
					pokemon.setSpDefense(200);
					pokemon.setPokemonIV(4, 19);
					pokemon.setNatureID(0, toNatureID(BuiltinNatureID::Lax), natureRegistry);

					THEN("the pokemon's nature properly updated and the stats reflect the new nature")
					{
						CHECK((pokemon.getNatureID(0) == toNatureID(BuiltinNatureID::Lax)));

						CHECK(checkStats(pokemon, 71, 71, 50, 60, 51, 90, 48));
					}
				}
			}
		}

		GIVEN("IV index")
		{
			Pokemon pokemon{
				makePokemon({
					.mMetadata = {
					    .mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
					},
					.mPokemonIVs = {0, 15, 30, 20, 2, 5},
					.mHealth = 100,
					.mLevel = 10,
				}),
			};

			WHEN("calling getPokemonIV")
			{
				THEN("the IV matches")
				{
					CHECK((pokemon.getPokemonIV(0) == 0));
					CHECK((pokemon.getPokemonIV(1) == 15));
					CHECK((pokemon.getPokemonIV(2) == 30));
					CHECK((pokemon.getPokemonIV(3) == 20));
					CHECK((pokemon.getPokemonIV(4) == 2));
					CHECK((pokemon.getPokemonIV(5) == 5));

					CHECK(checkStats(pokemon, 40, 40, 26, 28, 27, 25, 25));
				}
			}

			WHEN("calling setPokemonIV")
			{
				GIVEN("an IV of 13")
				{
					pokemon.setPokemonIV(0, 13);

					THEN("the IV is properly set")
					{
						CHECK((pokemon.getPokemonIV(0) == 13));

						CHECK((pokemon.getMaximumHealth() == 41));
						CHECK((pokemon.getHealth() == 41));
						CHECK((pokemon.getAttack() == 26));
						CHECK((pokemon.getDefense() == 28));
						CHECK((pokemon.getSpAttack() == 27));
						CHECK((pokemon.getSpDefense() == 25));
						CHECK((pokemon.getSpeed() == 25));
					}
				}

				GIVEN("an IV of 31")
				{
					pokemon.setPokemonIV(0, 31);

					THEN("the IV is properly set")
					{
						CHECK((pokemon.getPokemonIV(0) == 31));

						CHECK((pokemon.getMaximumHealth() == 43));
						CHECK((pokemon.getHealth() == 43));
						CHECK((pokemon.getAttack() == 26));
						CHECK((pokemon.getDefense() == 28));
						CHECK((pokemon.getSpAttack() == 27));
						CHECK((pokemon.getSpDefense() == 25));
						CHECK((pokemon.getSpeed() == 25));
					}
				}

				GIVEN("an IV of 32")
				{
					pokemon.setPokemonIV(0, 32);

					THEN("the IV is unchanged")
					{
						CHECK((pokemon.getPokemonIV(0) == 0));

						CHECK((pokemon.getMaximumHealth() == 40));
						CHECK((pokemon.getHealth() == 40));
						CHECK((pokemon.getAttack() == 26));
						CHECK((pokemon.getDefense() == 28));
						CHECK((pokemon.getSpAttack() == 27));
						CHECK((pokemon.getSpDefense() == 25));
						CHECK((pokemon.getSpeed() == 25));
					}
				}
			}
		}

		GIVEN("EV index")
		{
			Pokemon pokemon{
				makePokemon({
					.mMetadata = {
					    .mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
					},
					.mPokemonEVs = {30, 52, 85, 47, 241, 50},
					.mHealth = 100,
					.mLevel = 10,
				}),
			};

			WHEN("calling getPokemonEV")
			{
				THEN("the EV matches")
				{
					CHECK((pokemon.getPokemonEV(0) == 30));
					CHECK((pokemon.getPokemonEV(1) == 52));
					CHECK((pokemon.getPokemonEV(2) == 85));
					CHECK((pokemon.getPokemonEV(3) == 47));
					CHECK((pokemon.getPokemonEV(4) == 241));
					CHECK((pokemon.getPokemonEV(5) == 50));

					CHECK((pokemon.getMaximumHealth() == 40));
					CHECK((pokemon.getHealth() == 40));
					CHECK((pokemon.getAttack() == 26));
					CHECK((pokemon.getDefense() == 27));
					CHECK((pokemon.getSpAttack() == 26));
					CHECK((pokemon.getSpDefense() == 31));
					CHECK((pokemon.getSpeed() == 26));
				}
			}

			WHEN("calling setPokemonEV")
			{
				GIVEN("an EV of 13")
				{
					pokemon.setPokemonEV(0, 13);

					THEN("the EV is properly set")
					{
						CHECK((pokemon.getPokemonEV(0) == 13));

						CHECK((pokemon.getMaximumHealth() == 40));
						CHECK((pokemon.getHealth() == 40));
						CHECK((pokemon.getAttack() == 26));
						CHECK((pokemon.getDefense() == 27));
						CHECK((pokemon.getSpAttack() == 26));
						CHECK((pokemon.getSpDefense() == 31));
						CHECK((pokemon.getSpeed() == 26));
					}
				}

				GIVEN("an EV of 42")
				{
					pokemon.setPokemonEV(4, 0);
					pokemon.setPokemonEV(0, 42);

					THEN("the EV is properly set")
					{
						CHECK((pokemon.getPokemonEV(0) == 42));

						CHECK(checkStats(pokemon, 41, 41, 26, 27, 26, 25, 26));
					}
				}

				GIVEN("an EV of 253 which is more than the stat total allowed")
				{
					pokemon.setPokemonEV(4, 0);
					pokemon.setPokemonEV(0, 253);

					THEN("the EV is unchanged")
					{
						CHECK((pokemon.getPokemonEV(0) == 30));

						CHECK(checkStats(pokemon, 40, 40, 26, 27, 26, 25, 26));
					}
				}

				GIVEN("an EV of 50 which is more than the sum total allowed")
				{
					pokemon.setPokemonEV(0, 50);

					THEN("the EV is unchanged")
					{
						CHECK((pokemon.getPokemonEV(0) == 30));

						CHECK(checkStats(pokemon, 40, 40, 26, 27, 26, 31, 26));
					}
				}

				GIVEN("EV bounds by the divisor (4)")
				{
					WHEN("an EV one lower than the divisor (3)")
					{
						pokemon.setPokemonIV(0, 19);
						pokemon.setPokemonEV(0, 3);

						THEN("the EV is properly set")
						{
							CHECK((pokemon.getPokemonEV(0) == 3));

							CHECK((pokemon.getMaximumHealth() == 41));
							CHECK((pokemon.getHealth() == 41));
							CHECK((pokemon.getAttack() == 26));
							CHECK((pokemon.getDefense() == 27));
							CHECK((pokemon.getSpAttack() == 26));
							CHECK((pokemon.getSpDefense() == 31));
							CHECK((pokemon.getSpeed() == 26));
						}
					}

					WHEN("an EV equal to the divisor (4)")
					{
						pokemon.setPokemonIV(0, 19);
						pokemon.setPokemonEV(0, 4);

						THEN("the EV is properly set")
						{
							CHECK((pokemon.getPokemonEV(0) == 4));

							CHECK((pokemon.getMaximumHealth() == 42));
							CHECK((pokemon.getHealth() == 42));
							CHECK((pokemon.getAttack() == 26));
							CHECK((pokemon.getDefense() == 27));
							CHECK((pokemon.getSpAttack() == 26));
							CHECK((pokemon.getSpDefense() == 31));
							CHECK((pokemon.getSpeed() == 26));
						}
					}

					WHEN("an EV one lower than the next divisor multiple (7)")
					{
						pokemon.setPokemonIV(0, 18);
						pokemon.setPokemonEV(0, 7);

						THEN("the EV is properly set")
						{
							CHECK((pokemon.getPokemonEV(0) == 7));

							CHECK((pokemon.getMaximumHealth() == 41));
							CHECK((pokemon.getHealth() == 41));
							CHECK((pokemon.getAttack() == 26));
							CHECK((pokemon.getDefense() == 27));
							CHECK((pokemon.getSpAttack() == 26));
							CHECK((pokemon.getSpDefense() == 31));
							CHECK((pokemon.getSpeed() == 26));
						}
					}

					WHEN("an EV equal to the next divisor multiple (8)")
					{
						pokemon.setPokemonIV(0, 18);
						pokemon.setPokemonEV(0, 8);

						THEN("the EV is properly set")
						{
							CHECK((pokemon.getPokemonEV(0) == 8));

							CHECK((pokemon.getMaximumHealth() == 42));
							CHECK((pokemon.getHealth() == 42));
							CHECK((pokemon.getAttack() == 26));
							CHECK((pokemon.getDefense() == 27));
							CHECK((pokemon.getSpAttack() == 26));
							CHECK((pokemon.getSpDefense() == 31));
							CHECK((pokemon.getSpeed() == 26));
						}
					}
				}
			}
		}
	}

	GIVEN("get/set base stats")
	{
		GIVEN("health")
		{
			Pokemon pokemon{makePokemon({.mMetadata = {.mBaseStats = {.mMaxHealth = 30}}, .mHealth = 15, .mLevel = 50})};

			WHEN("calling getHealth")
			{
				THEN("the health matches")
				{
					CHECK((15 == pokemon.getHealth()));
				}
			}

			WHEN("calling setHealth")
			{
				pokemon.setHealth(25);

				THEN("the pokemon's health is properly updated")
				{
					CHECK((25 == pokemon.getHealth()));
				}
			}

			WHEN("calling setHealth with more health than the maximum health")
			{
				pokemon.setHealth(100);

				THEN("the pokemon's health is clamped to the maximum calculated health")
				{
					CHECK((90 == pokemon.getHealth()));
				}
			}
		}

		GIVEN("maximumHealth")
		{
			Pokemon pokemon{makePokemon({.mMetadata = {.mBaseStats = {.mMaxHealth = 5}}, .mLevel = 100})};

			WHEN("calling getMaximumHealth")
			{
				THEN("the maximumHealth matches")
				{
					CHECK((pokemon.getMaximumHealth() == 120));
				}
			}

			GIVEN("calling setMaximumHealth")
			{
				WHEN("calling with 0")
				{
					pokemon.setMaximumHealth(0);

					THEN("the pokemon's maximum health is clamped to 1")
					{
						CHECK((pokemon.getMaximumHealth() == 112));
					}
				}

				WHEN("calling with a value within bounds")
				{
					pokemon.setMaximumHealth(100);

					THEN("the pokemon's maximum health is properly updated")
					{
						CHECK((pokemon.getMaximumHealth() == 310));
					}
				}

				WHEN("calling with 256")
				{
					pokemon.setMaximumHealth(256);

					THEN("the pokemon's maximum health is clamped to 255")
					{
						CHECK((pokemon.getMaximumHealth() == 620));
					}
				}
			}

			WHEN("lowering base HP so calculated maximum health falls below current health")
			{
				pokemon.setLevel(50);
				pokemon.setMaximumHealth(100);
				pokemon.setHealth(150);

				REQUIRE((pokemon.getMaximumHealth() == 160));
				REQUIRE((pokemon.getHealth() == 150));

				pokemon.setMaximumHealth(20);

				THEN("maximum health and current health both decrease by the same amount")
				{
					CHECK((pokemon.getMaximumHealth() == 80));
					CHECK((pokemon.getHealth() == 70));
				}
			}
		}

		GIVEN("attack")
		{
			Pokemon pokemon{makePokemon({.mMetadata = {.mBaseStats = {.mAttack = 7}}, .mLevel = 100})};

			WHEN("calling getAttack")
			{
				THEN("the attack matches")
				{
					CHECK((pokemon.getAttack() == 19));
				}
			}

			GIVEN("calling setAttack")
			{
				WHEN("calling with 0")
				{
					pokemon.setAttack(0);

					THEN("the pokemon's attack is clamped to 1")
					{
						CHECK((pokemon.getAttack() == 7));
					}
				}

				WHEN("calling with a value within bounds")
				{
					pokemon.setAttack(100);

					THEN("the pokemon's attack is properly updated")
					{
						CHECK((pokemon.getAttack() == 205));
					}
				}

				WHEN("calling with 256")
				{
					pokemon.setAttack(256);

					THEN("the pokemon's attack is clamped to 255")
					{
						CHECK((pokemon.getAttack() == 515));
					}
				}
			}
		}

		GIVEN("defense")
		{
			Pokemon pokemon{makePokemon({.mMetadata = {.mBaseStats = {.mDefense = 10}}, .mLevel = 100})};

			WHEN("calling getDefense")
			{
				THEN("the defense matches")
				{
					CHECK((pokemon.getDefense() == 25));
				}
			}

			GIVEN("calling setDefense")
			{
				WHEN("calling with 0")
				{
					pokemon.setDefense(0);

					THEN("the pokemon's defense is clamped to 1")
					{
						CHECK((pokemon.getDefense() == 7));
					}
				}

				WHEN("calling with a value within bounds")
				{
					pokemon.setDefense(100);

					THEN("the pokemon's defense is properly updated")
					{
						CHECK((pokemon.getDefense() == 205));
					}
				}

				WHEN("calling with 256")
				{
					pokemon.setDefense(256);

					THEN("the pokemon's defense is clamped to 255")
					{
						CHECK((pokemon.getDefense() == 515));
					}
				}
			}
		}

		GIVEN("special attack")
		{
			Pokemon pokemon{makePokemon({.mMetadata = {.mBaseStats = {.mSpAttack = 9}}, .mLevel = 100})};

			WHEN("calling getSpAttack")
			{
				THEN("the spAttack matches")
				{
					CHECK((pokemon.getSpAttack() == 23));
				}
			}

			GIVEN("calling setSpAttack")
			{
				WHEN("calling with 0")
				{
					pokemon.setSpAttack(0);

					THEN("the pokemon's spAttack is clamped to 1")
					{
						CHECK((pokemon.getSpAttack() == 7));
					}
				}

				WHEN("calling with a value within bounds")
				{
					pokemon.setSpAttack(100);

					THEN("the pokemon's spAttack is properly updated")
					{
						CHECK((pokemon.getSpAttack() == 205));
					}
				}

				WHEN("calling with 256")
				{
					pokemon.setSpAttack(256);

					THEN("the pokemon's spAttack is clamped to 255")
					{
						CHECK((pokemon.getSpAttack() == 515));
					}
				}
			}
		}

		GIVEN("special defense")
		{
			Pokemon pokemon{makePokemon({.mMetadata = {.mBaseStats = {.mSpDefense = 8}}, .mLevel = 100})};

			WHEN("calling getSpDefense")
			{
				THEN("the spDefense matches")
				{
					CHECK((pokemon.getSpDefense() == 21));
				}
			}

			GIVEN("calling setSpDefense")
			{
				WHEN("calling with 0")
				{
					pokemon.setSpDefense(0);

					THEN("the pokemon's spDefense is clamped to 1")
					{
						CHECK((pokemon.getSpDefense() == 7));
					}
				}

				WHEN("calling with a value within bounds")
				{
					pokemon.setSpDefense(100);

					THEN("the pokemon's spDefense is properly updated")
					{
						CHECK((pokemon.getSpDefense() == 205));
					}
				}

				WHEN("calling with 256")
				{
					pokemon.setSpDefense(256);

					THEN("the pokemon's spDefense is clamped to 255")
					{
						CHECK((pokemon.getSpDefense() == 515));
					}
				}
			}
		}

		GIVEN("speed")
		{
			Pokemon pokemon{makePokemon({.mMetadata = {.mBaseStats = {.mSpeed = 12}}, .mLevel = 100})};

			WHEN("calling getSpeed")
			{
				THEN("the speed matches")
				{
					CHECK((pokemon.getSpeed() == 29));
				}
			}

			GIVEN("calling setSpeed")
			{
				WHEN("calling with 0")
				{
					pokemon.setSpeed(0);

					THEN("the pokemon's speed is clamped to 1")
					{
						CHECK((pokemon.getSpeed() == 7));
					}
				}

				WHEN("calling with a value within bounds")
				{
					pokemon.setSpeed(100);

					THEN("the pokemon's speed is properly updated")
					{
						CHECK((pokemon.getSpeed() == 205));
					}
				}

				WHEN("calling with 256")
				{
					pokemon.setSpeed(256);

					THEN("the pokemon's speed is clamped to 255")
					{
						CHECK((pokemon.getSpeed() == 515));
					}
				}
			}
		}
	}

	GIVEN("get/set level and level damage factor")
	{
		Pokemon pokemon{
			makePokemon({
				.mMetadata = {
				    .mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
				},
				.mPokemonIVs = {0, 15, 30, 20, 2, 5},
				.mPokemonEVs = {30, 52, 85, 47, 241, 50},
				.mHealth = 100,
				.mLevel = 20,
			}),
		};

		WHEN("calling getLevel and getLevelDamageFactor")
		{
			THEN("the level and level damage factor matches")
			{
				CHECK((pokemon.getLevel() == 20));
				CHECK((pokemon.getLevelDamageFactor() == 10));

				CHECK(checkStats(pokemon, 71, 71, 50, 55, 51, 57, 48));
			}
		}

		GIVEN("setLevel")
		{
			WHEN("calling with a number that falls in the bounds")
			{
				pokemon.setLevel(30);

				THEN("the pokemon's level and level damage factor are properly updated")
				{
					CHECK((pokemon.getLevel() == 30));
					CHECK((pokemon.getLevelDamageFactor() == 14));

					CHECK(checkStats(pokemon, 102, 102, 73, 80, 74, 83, 70));
				}
			}

			WHEN("calling with 0")
			{
				pokemon.setLevel(0);

				THEN("the pokemon's level is clamped to 1 and level damage factor are properly updated")
				{
					CHECK((pokemon.getLevel() == 1));
					CHECK((pokemon.getLevelDamageFactor() == 2));

					CHECK(checkStats(pokemon, 13, 13, 7, 7, 7, 7, 7));
				}
			}

			WHEN("calling with 101")
			{
				pokemon.setLevel(101);

				THEN("the pokemon's level is clamped to 100 and level damage factor are properly updated")
				{
					CHECK((pokemon.getLevel() == 100));
					CHECK((pokemon.getLevelDamageFactor() == 42));

					CHECK(checkStats(pokemon, 317, 317, 233, 256, 236, 267, 222));
				}
			}

			WHEN("calling with a level whose unclamped damage factor differs from level 100")
			{
				pokemon.setLevel(255);

				THEN("the level damage factor is derived from the clamped level")
				{
					CHECK((pokemon.getLevel() == 100));
					CHECK((pokemon.getLevelDamageFactor() == 42));

					CHECK(checkStats(pokemon, 317, 317, 233, 256, 236, 267, 222));
				}
			}
		}
	}

	GIVEN("fixed calculated stats")
	{
		Pokemon pokemon{
			makePokemon({
				.mMetadata = {
					.mFixedStats = {1, 150, std::nullopt, 175},
					.mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
				},
				.mHealth = 1,
				.mLevel = 50,
			}),
		};

		WHEN("recomputing stats from a different level")
		{
			pokemon.setLevel(100);

			THEN("fixed values remain constant while unspecified stats use the normal formula")
			{
				CHECK(checkStats(pokemon, 1, 1, 150, 205, 175, 205, 205));
			}
		}

		WHEN("calling with a base stat of 0")
		{
			Pokemon statZero{
    			makePokemon({
    				.mMetadata = {
    					.mFixedStats = {1, 0, std::nullopt, 175},
    					.mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
    				},
    				.mHealth = 1,
    				.mLevel = 50,
    			}),
    		};

			THEN("the fixed stat is clamped to 1 and fixed values remain constant while unspecified stats use the normal formula")
			{
				CHECK(checkStats(statZero, 1, 1, 1, 105, 175, 105, 105));
			}
		}

		WHEN("calling with a base stat of 256")
		{
			Pokemon statOverMax{
    			makePokemon({
    				.mMetadata = {
    					.mFixedStats = {1, 150, std::nullopt, 256},
    					.mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
    				},
    				.mHealth = 1,
    				.mLevel = 50,
    			}),
    		};

			THEN("the fixed stat is clamped to 255 and fixed values remain constant while unspecified stats use the normal formula")
			{
				CHECK(checkStats(statOverMax, 1, 1, 150, 105, 255, 105, 105));
			}
		}
	}

	GIVEN("get/set Pokemon ID")
	{
		Pokemon pokemon{
			makePokemon({
				.mMetadata = {
					.mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
				    .mPokemonID = toPokemonID(BuiltinPokemonID::Charizard),
				},
				.mPokemonIVs = {0, 15, 30, 20, 2, 5},
				.mPokemonEVs = {30, 52, 85, 47, 241, 50},
				.mHealth = 100,
				.mLevel = 20,
			}),
		};

		WHEN("calling getPokemonID")
		{
			THEN("the expected ID is returned")
			{
				CHECK((pokemon.getPokemonID() == toPokemonID(BuiltinPokemonID::Charizard)));

				CHECK(checkStats(pokemon, 71, 71, 50, 55, 51, 57, 48));
			}
		}

		WHEN("calling setSpecies")
		{
			PokemonStats stats{.mMaxHealth = 200, .mAttack = 200, .mDefense = 200, .mSpAttack = 200, .mSpDefense = 200, .mSpeed = 200};
			PokemonMeta meta{
				.mBaseStats = stats,
				.mPokemonID = toPokemonID(BuiltinPokemonID::Bulbasaur),
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::BulbasaurLearnset),
			};

			pokemon.setSpecies(meta);

			THEN("the ID is properly updated")
			{
				CHECK((pokemon.getPokemonID() == toPokemonID(BuiltinPokemonID::Bulbasaur)));

				CHECK(checkStats(pokemon, 111, 111, 90, 95, 91, 97, 88));
			}
		}

		WHEN("calling setSpecies with fixed calculated stats")
		{
			PokemonMeta meta{
				.mFixedStats = {1, 150},
				.mBaseStats = {.mMaxHealth = 200, .mAttack = 200, .mDefense = 200, .mSpAttack = 200, .mSpDefense = 200, .mSpeed = 200},
				.mPokemonID = toPokemonID(BuiltinPokemonID::Bulbasaur),
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::BulbasaurLearnset),
			};

			pokemon.setSpecies(meta);

			THEN("the overrides replace the previous species values")
			{
				CHECK(checkStats(pokemon, 1, 1, 150, 95, 91, 97, 88));
			}
		}

		WHEN("calling setSpecies with base stats outside the allowed bounds")
		{
			PokemonMeta meta{
				.mBaseStats = {.mMaxHealth = 0, .mAttack = 256, .mDefense = 0, .mSpAttack = 256, .mSpDefense = 0, .mSpeed = 256},
				.mPokemonID = toPokemonID(BuiltinPokemonID::Bulbasaur),
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::BulbasaurLearnset),
			};

			pokemon.setLevel(100);
			pokemon.setSpecies(meta);

			THEN("the base stats are clamped to 1 and 255")
			{
				CHECK(checkStats(pokemon, 119, 119, 543, 58, 546, 69, 532));
			}
		}
	}

	GIVEN("get Learnset ID")
	{
		Pokemon pokemon{
			makePokemon({
				.mMetadata = {
					.mLearnsetID = toLearnsetID(BuiltinLearnsetID::BulbasaurLearnset),
				},
			}),
		};

		WHEN("calling getLearnsetID")
		{
			THEN("the expected ID is returned")
			{
				CHECK((pokemon.getLearnsetID() == toLearnsetID(BuiltinLearnsetID::BulbasaurLearnset)));
			}
		}
	}

	GIVEN("get Egg Group IDs")
	{
		Pokemon pokemon{
			makePokemon({
				.mMetadata = {
					.mEggGroupIDs = {toEggGroupID(BuiltinEggGroupID::Ditto)},
				},
			}),
		};

		WHEN("calling getEggGroupIDsArray")
		{
			THEN("the expected IDs are returned")
			{
				std::array<EggGroupID, MAX_EGG_GROUPS_PER_POKEMON> expected{toEggGroupID(BuiltinEggGroupID::Ditto)};

				REQUIRE((pokemon.getEggGroupIDsArray().size() == expected.size()));
				CHECK(std::ranges::equal(pokemon.getEggGroupIDsArray(), expected));
			}
		}
	}

	GIVEN("get/set gender")
	{
		Pokemon pokemon{makePokemon({.mGender = PokemonGender::Female})};

		WHEN("calling getGender")
		{
			THEN("the name matches")
			{
				CHECK((pokemon.getGender() == PokemonGender::Female));
			}
		}

		WHEN("calling setGender")
		{
			pokemon.setGender(PokemonGender::Genderless);

			THEN("the pokemon's gender is properly updated")
			{
				CHECK((pokemon.getGender() == PokemonGender::Genderless));
			}
		}
	}

	GIVEN("usePP")
	{
		Pokemon pokemon{makePokemon({.mMoveMetas = {
										 {
											 {
												 .mMoveID = toMoveID(BuiltinMoveID::Facade),
												 .mPPMaxAmount = 1,
												 .mPPDefaultAmount = 1,
											 },
											 {},
										 },
									 },}),};

		WHEN("calling with a move slot greater than the amount of total moves the Pokemon has")
		{
			ub invalidSlotIndex{7};
			std::expected<void, PokemonError> result{pokemon.usePP(invalidSlotIndex)};

			THEN("it returns INVALID_MOVE_SLOT and the move's PP is unchanged")
			{
				REQUIRE_FALSE(result.has_value());
				CHECK((result.error() == PokemonError::INVALID_MOVE_SLOT));
				CHECK((pokemon.getCurrentPP(0) == 1));
			}
		}

		WHEN("using a move on an empty slot")
		{
			std::expected<void, PokemonError> result{pokemon.usePP(1)};

			REQUIRE_FALSE(result.has_value());

			THEN("it returns NO_PP and the current PP is kept at 0")
			{
				CHECK((result.error() == PokemonError::NO_PP));
				CHECK((pokemon.getCurrentPP(1) == 0));
			}
		}

		WHEN("using a move on a non-empty slot")
		{
			std::expected<void, PokemonError> result{pokemon.usePP(0)};

			REQUIRE(result.has_value());

			THEN("the current PP is decreased by one")
			{
				CHECK((pokemon.getCurrentPP(0) == 0));
			}
		}

		WHEN("using a move after it already has no pp left")
		{
			std::expected<void, PokemonError> result{pokemon.usePP(0)};
			REQUIRE(result.has_value());

			std::expected<void, PokemonError> secondResult{pokemon.usePP(0)};
			REQUIRE_FALSE(secondResult.has_value());

			THEN("it returns NO_PP and the current PP is kept at 0")
			{
				CHECK((secondResult.error() == PokemonError::NO_PP));
				CHECK((pokemon.getCurrentPP(0) == 0));
			}
		}
	}

	GIVEN("isFainted")
	{
		Pokemon pokemon{makePokemon({.mMetadata = {.mBaseStats = {.mMaxHealth = 10}}, .mHealth = 5})};

		WHEN("the pokemon has health")
		{
			THEN("the pokemon is not fainted")
			{
				CHECK(!pokemon.isFainted());
			}
		}

		WHEN("the pokemon's health is 0")
		{
			pokemon.setHealth(0);

			THEN("the pokemon is fainted")
			{
				CHECK(pokemon.isFainted());
			}
		}
	}

	GIVEN("addNonVolatileStatus")
	{
		StatusRegistryConfiguration statusConfiguration{};
		const StatusRegistry &registry{statusConfiguration.getRuntimeRegistry()};

		Pokemon pokemon{
			makePokemon({
				.mMetadata = {
    				.mName = "MissingNo",
    				.mBaseStats = {
    					.mMaxHealth = 1,
    					.mAttack = 1,
    					.mDefense = 1,
    					.mSpAttack = 1,
    					.mSpDefense = 1,
    				},
				},
				.mAbilityEntries = {{{.mAbilityID = AbilityID{}}}},
				.mItemIDs = {ItemID{}},
				.mHealth = 1,
				.mLevel = 10,
			}),
		};

		std::array<StatusID, MAX_NON_VOLATILE_STATUSES_PER_POKEMON> statusIDs{};
		RulesetPolicy policy{.mMaxNonVolatileStatuses = 5, .mReplaceNonVolatileStatusWhenFull = false};

		WHEN("the active count is zero")
		{
			RulesetPolicy newPolicy{.mMaxNonVolatileStatuses = 0, .mReplaceNonVolatileStatusWhenFull = false};
			const std::expected<void, InteractionApplicationError> result{
				pokemon.addNonVolatileStatus(toStatusID(BuiltinStatusID::Burn), registry, newPolicy),
			};

			THEN("the incoming ID is not inserted")
			{
				REQUIRE_FALSE(result.has_value());
				CHECK((result.error() == InteractionApplicationError::CapReached));
				CHECK(std::ranges::equal(pokemon.getStatusIDsArray(), statusIDs));
			}
		}

		GIVEN("an incoming status classified as volatile")
		{
			StatusID volatileStatusID{toStatusID(BuiltinStatusID::Paralysis)};
			std::expected<void, RegistryError> updateResult{
				statusConfiguration.updateStatus(volatileStatusID,
												 {
													 .mName = "Confusion",
													 .mStatusID = volatileStatusID,
													 .mStatusClassification = StatusClassification::Volatile,
												 }),
			};

			REQUIRE(updateResult.has_value());

			statusIDs.at(0) = toStatusID(BuiltinStatusID::Burn);
			pokemon.setNonVolatileStatusIDsArray(statusIDs);

			WHEN("the volatile status is applied to non-volatile storage")
			{
				const std::expected<void, InteractionApplicationError> result{
					pokemon.addNonVolatileStatus(volatileStatusID, registry, policy),
				};

				THEN("the non-volatile status array is left unchanged")
				{
					REQUIRE_FALSE(result.has_value());
					CHECK((result.error() == InteractionApplicationError::WrongClassification));
					CHECK(std::ranges::equal(pokemon.getStatusIDsArray(), statusIDs));
				}
			}
		}

		GIVEN("the incoming ID is the same as the empty ID")
		{
			statusIDs.at(0) = toStatusID(BuiltinStatusID::Burn);
			pokemon.setNonVolatileStatusIDsArray(statusIDs);

			WHEN("the id is applied")
			{
				const std::expected<void, InteractionApplicationError> result{
					pokemon.addNonVolatileStatus(NO_STATUS_ID, registry, policy),
				};

				THEN("the non-volatile status array is left unchanged")
				{
					REQUIRE_FALSE(result.has_value());
					CHECK((result.error() == InteractionApplicationError::SameAsEmptyID));
					CHECK(std::ranges::equal(pokemon.getStatusIDsArray(), statusIDs));
				}
			}
		}

		GIVEN("the incoming ID is a duplicate ID")
		{
			statusIDs.at(0) = toStatusID(BuiltinStatusID::Burn);
			pokemon.setNonVolatileStatusIDsArray(statusIDs);

			WHEN("the id is applied")
			{
				const std::expected<void, InteractionApplicationError> result{
					pokemon.addNonVolatileStatus(toStatusID(BuiltinStatusID::Burn), registry, policy),
				};

				THEN("the non-volatile status array is left unchanged")
				{
					REQUIRE_FALSE(result.has_value());
					CHECK((result.error() == InteractionApplicationError::Duplicate));
					CHECK(std::ranges::equal(pokemon.getStatusIDsArray(), statusIDs));
				}
			}
		}

		GIVEN("an incoming status with no registered metadata")
		{
			const StatusID unregisteredStatusID{900};

			statusIDs.at(0) = toStatusID(BuiltinStatusID::Burn);
			pokemon.setNonVolatileStatusIDsArray(statusIDs);

			WHEN("the unregistered status is applied")
			{
				const std::expected<void, InteractionApplicationError> result{
					pokemon.addNonVolatileStatus(unregisteredStatusID, registry, policy),
				};

				THEN("the volatile classification guard is skipped and the non-volatile array is unchanged")
				{
					REQUIRE_FALSE(result.has_value());
					CHECK((result.error() == InteractionApplicationError::MissingMetadata));
					CHECK(std::ranges::equal(pokemon.getStatusIDsArray(), statusIDs));
				}
			}
		}

		GIVEN("a current status that blocks the incoming status")
		{
			statusIDs.at(0) = toStatusID(BuiltinStatusID::Freeze);
			statusIDs.at(1) = toStatusID(BuiltinStatusID::Poison);
			pokemon.setNonVolatileStatusIDsArray(statusIDs);

			WHEN("the blocked status would otherwise replace another current status")
			{
				const std::expected<void, InteractionApplicationError> result{
					pokemon.addNonVolatileStatus(toStatusID(BuiltinStatusID::Toxic), registry, policy),
				};

				THEN("the incoming status is rejected before any current status changes")
				{
					REQUIRE_FALSE(result.has_value());
					CHECK((result.error() == InteractionApplicationError::Blocked));
					CHECK(std::ranges::equal(pokemon.getStatusIDsArray(), statusIDs));
				}
			}
		}

		GIVEN("a current status that the incoming status replaces")
		{
			statusIDs.at(0) = toStatusID(BuiltinStatusID::Poison);
			pokemon.setNonVolatileStatusIDsArray(statusIDs);

			WHEN("the incoming status is applied")
			{
				const std::expected<void, InteractionApplicationError> result{
					pokemon.addNonVolatileStatus(toStatusID(BuiltinStatusID::Toxic), registry, policy),
				};

				THEN("the incoming status occupies the replaced status slot")
				{
					REQUIRE(result.has_value());
					CHECK((pokemon.getStatusID(0) == toStatusID(BuiltinStatusID::Toxic)));
					CHECK((pokemon.getStatusID(1) == NO_STATUS_ID));
				}
			}
		}

		GIVEN("several current statuses that the incoming status replaces")
		{
			StatusID incomingStatusID{toStatusID(BuiltinStatusID::Toxic)};
			std::expected<void, RegistryError> updateResult{statusConfiguration.updateStatus(incomingStatusID, {
				.mName = "Toxic",
			    .mStatusInteractions = {
					{.mExistingID = toStatusID(BuiltinStatusID::Burn), .mAction = InteractionAction::ReplaceCurrent},
					{.mExistingID = toStatusID(BuiltinStatusID::Poison), .mAction = InteractionAction::ReplaceCurrent},
				},
			}),};
			REQUIRE(updateResult.has_value());

			statusIDs.at(0) = toStatusID(BuiltinStatusID::Burn);
			statusIDs.at(1) = toStatusID(BuiltinStatusID::Sleep);
			statusIDs.at(2) = toStatusID(BuiltinStatusID::Poison);
			statusIDs.at(3) = toStatusID(BuiltinStatusID::Paralysis);

			pokemon.setNonVolatileStatusIDsArray(statusIDs);

			WHEN("the incoming status is applied")
			{
				const std::expected<void, InteractionApplicationError> result{
					pokemon.addNonVolatileStatus(incomingStatusID, registry, policy),
				};

				THEN("only the first replacement slot receives the incoming status")
				{
					REQUIRE(result.has_value());
					std::array<StatusID, MAX_NON_VOLATILE_STATUSES_PER_POKEMON> expectedStatusIDs{
						incomingStatusID,
						toStatusID(BuiltinStatusID::Sleep),
						toStatusID(BuiltinStatusID::Paralysis),
					};

					CHECK(std::ranges::equal(pokemon.getStatusIDsArray(), expectedStatusIDs));
				}
			}
		}

		GIVEN("several current statuses that the incoming status removes")
		{
			statusIDs.at(0) = toStatusID(BuiltinStatusID::Burn);
			statusIDs.at(1) = toStatusID(BuiltinStatusID::Sleep);
			statusIDs.at(2) = toStatusID(BuiltinStatusID::Paralysis);
			statusIDs.at(3) = toStatusID(BuiltinStatusID::Toxic);
			pokemon.setNonVolatileStatusIDsArray(statusIDs);

			WHEN("the incoming status is applied")
			{
				const std::expected<void, InteractionApplicationError> result{
					pokemon.addNonVolatileStatus(toStatusID(BuiltinStatusID::Freeze), registry, policy),
				};

				THEN("the remaining statuses shift down and the incoming status uses the first empty slot")
				{
					REQUIRE(result.has_value());
					CHECK((pokemon.getStatusID(0) == toStatusID(BuiltinStatusID::Toxic)));
					CHECK((pokemon.getStatusID(1) == toStatusID(BuiltinStatusID::Freeze)));
					CHECK((pokemon.getStatusID(2) == NO_STATUS_ID));
					CHECK((pokemon.getStatusID(3) == NO_STATUS_ID));
				}
			}
		}

		GIVEN("a full status array with no matching interaction")
		{
			statusIDs.at(0) = toStatusID(BuiltinStatusID::Burn);
			statusIDs.at(1) = toStatusID(BuiltinStatusID::Sleep);
			statusIDs.at(2) = toStatusID(BuiltinStatusID::Poison);
			statusIDs.at(3) = toStatusID(BuiltinStatusID::Toxic);
			statusIDs.at(4) = toStatusID(BuiltinStatusID::Burn);
			pokemon.setNonVolatileStatusIDsArray(statusIDs);

			WHEN("another coexisting status is applied")
			{
				const std::expected<void, InteractionApplicationError> result{
					pokemon.addNonVolatileStatus(toStatusID(BuiltinStatusID::Paralysis), registry, policy),
				};

				THEN("the full status array remains unchanged")
				{
					REQUIRE_FALSE(result.has_value());
					CHECK((result.error() == InteractionApplicationError::CapReached));
					CHECK(std::ranges::equal(pokemon.getStatusIDsArray(), statusIDs));
				}
			}
		}
	}

	GIVEN("operator<<")
	{
		Pokemon pokemon{
			makePokemon({
				.mMetadata = {
    				.mName = "TestMon",
    				.mBaseStats = {
    					.mMaxHealth = 150,
    					.mAttack = 101,
    					.mDefense = 102,
    					.mSpAttack = 103,
    					.mSpDefense = 104,
    					.mSpeed = 105,
    				},
                    .mTypeIDs = {TypeID{2}, TypeID{3}},
				},
				.mMoveMetas = {
        			{
                        {
                            .mMoveID = MoveID{10},
                            .mPPMaxAmount = 15,
                            .mPPDefaultAmount = 5,
                        },
                        {
                            .mMoveID = MoveID{11},
                            .mPPMaxAmount = 20,
                            .mPPDefaultAmount = 10,
            			},
                        {
                            .mMoveID = MoveID{12},
                            .mPPMaxAmount = 25,
                            .mPPDefaultAmount = 15,
            			},
                        {
                            .mMoveID = MoveID{13},
                            .mPPMaxAmount = 30,
                            .mPPDefaultAmount = 20,
            			},
                    },
				},
				.mNonVolatileStatusIDs = {StatusID{20}, StatusID{21}, StatusID{22}, StatusID{23}, StatusID{24}},
				.mAbilityEntries = {{{.mAbilityID = AbilityID{6}}}},
				.mItemIDs = {ItemID{7}},
				.mNatureIDs = {NatureID{1}},
				.mHealth = 150,
				.mLevel = 50,
			}),
		};

		WHEN("the Pokemon is written to a stream")
		{
			std::ostringstream output;
			output << pokemon;

			THEN("all public state is written with numeric identifiers and PP")
			{
				std::string_view expected{
					"Pokemon {\n"
					"  Name: TestMon\n"
					"  Level: 50\n"
					"  Level Damage Factor: 22\n"
					"  Health: 150/210\n"
					"    IV: 0\n"
					"    EV: 0\n"
					"  Attack: 106\n"
					"    IV: 0\n"
					"    EV: 0\n"
					"  Defense: 107\n"
					"    IV: 0\n"
					"    EV: 0\n"
					"  Special Attack: 108\n"
					"    IV: 0\n"
					"    EV: 0\n"
					"  Special Defense: 109\n"
					"    IV: 0\n"
					"    EV: 0\n"
					"  Speed: 110\n"
					"    IV: 0\n"
					"    EV: 0\n"
					"  Type IDs: [2, 3]\n"
					"  Nature IDs: [1]\n"
					"  Ability Entries: [6]\n"
					"  Item IDs: [7]\n"
					"  Non-Volatile Status IDs: [20, 21, 22, 23, 24]\n"
					"  Moves:\n"
					"    [0] ID: 10, PP: 5/5\n"
					"    [1] ID: 11, PP: 10/10\n"
					"    [2] ID: 12, PP: 15/15\n"
					"    [3] ID: 13, PP: 20/20\n"
					"}",
				};

				CHECK((output.str() == expected));
			}
		}
	}

	GIVEN("resolveNatureMetadata")
	{
		Pokemon pokemon{
    		makePokemon({
        		.mNatureRegistry = &natureRegistry,
    			.mMetadata = {
                    .mName = "MissingNo",
        			.mBaseStats = {
        				.mMaxHealth = 100,
        				.mAttack = 100,
        				.mDefense = 100,
        				.mSpAttack = 100,
        				.mSpDefense = 100,
                        .mSpeed = 100,
        			},
                },
    			.mAbilityEntries = {{{.mAbilityID = AbilityID{}}}},
    			.mItemIDs = {ItemID{}},
    			.mHealth = 1,
    			.mLevel = 20,
    		}),
    	};

		us expectedHealth{1};

		GIVEN("neutral natures")
		{
			us expectedMaxHealth{70};
			us expectedAttack{45};
			us expectedDefense{45};
			us expectedSpAttack{45};
			us expectedSpDefense{45};
			us expectedSpeed{45};

			WHEN("having a hardy nature")
			{
				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Hardy)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a docile nature")
			{
				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Docile)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a serious nature")
			{
				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Serious)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a bashful nature")
			{
				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Bashful)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a quirky nature")
			{
				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Quirky)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}
		}

		GIVEN("attack boosting natures")
		{
			us expectedMaxHealth{70};
			us expectedAttack{49};

			WHEN("having a lonely nature")
			{
				us expectedDefense{40};
				us expectedSpAttack{45};
				us expectedSpDefense{45};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Lonely)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a brave nature")
			{
				us expectedDefense{45};
				us expectedSpAttack{45};
				us expectedSpDefense{45};
				us expectedSpeed{40};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Brave)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a adamant nature")
			{
				us expectedDefense{45};
				us expectedSpAttack{40};
				us expectedSpDefense{45};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Adamant)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a naughty nature")
			{
				us expectedDefense{45};
				us expectedSpAttack{45};
				us expectedSpDefense{40};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Naughty)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}
		}

		GIVEN("defense boosting natures")
		{
			us expectedMaxHealth{70};
			us expectedDefense{49};

			WHEN("having a bold nature")
			{
				us expectedAttack{40};
				us expectedSpAttack{45};
				us expectedSpDefense{45};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Bold)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a relaxed nature")
			{
				us expectedAttack{45};
				us expectedSpAttack{45};
				us expectedSpDefense{45};
				us expectedSpeed{40};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Relaxed)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a impish nature")
			{
				us expectedAttack{45};
				us expectedSpAttack{40};
				us expectedSpDefense{45};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Impish)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a lax nature")
			{
				us expectedAttack{45};
				us expectedSpAttack{45};
				us expectedSpDefense{40};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Lax)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}
		}

		GIVEN("speed boosting natures")
		{
			us expectedMaxHealth{70};
			us expectedSpeed{49};

			WHEN("having a timid nature")
			{
				us expectedAttack{40};
				us expectedDefense{45};
				us expectedSpAttack{45};
				us expectedSpDefense{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Timid)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a hasty nature")
			{
				us expectedAttack{45};
				us expectedDefense{40};
				us expectedSpAttack{45};
				us expectedSpDefense{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Hasty)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a jolly nature")
			{
				us expectedAttack{45};
				us expectedDefense{45};
				us expectedSpAttack{40};
				us expectedSpDefense{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Jolly)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a naive nature")
			{
				us expectedAttack{45};
				us expectedDefense{45};
				us expectedSpAttack{45};
				us expectedSpDefense{40};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Naive)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}
		}

		GIVEN("special attack boosting natures")
		{
			us expectedMaxHealth{70};
			us expectedSpAttack{49};

			WHEN("having a modest nature")
			{
				us expectedAttack{40};
				us expectedDefense{45};
				us expectedSpDefense{45};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Modest)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a mild nature")
			{
				us expectedAttack{45};
				us expectedDefense{40};
				us expectedSpDefense{45};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Mild)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a quiet nature")
			{
				us expectedAttack{45};
				us expectedDefense{45};
				us expectedSpDefense{45};
				us expectedSpeed{40};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Quiet)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a rash nature")
			{
				us expectedAttack{45};
				us expectedDefense{45};
				us expectedSpDefense{40};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Rash)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}
		}

		GIVEN("special defense boosting natures")
		{
			us expectedMaxHealth{70};
			us expectedSpDefense{49};

			WHEN("having a calm nature")
			{
				us expectedAttack{40};
				us expectedDefense{45};
				us expectedSpAttack{45};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Calm)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a gentle nature")
			{
				us expectedAttack{45};
				us expectedDefense{40};
				us expectedSpAttack{45};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Gentle)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a sassy nature")
			{
				us expectedAttack{45};
				us expectedDefense{45};
				us expectedSpAttack{45};
				us expectedSpeed{40};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Sassy)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}

			WHEN("having a careful nature")
			{
				us expectedAttack{45};
				us expectedDefense{45};
				us expectedSpAttack{40};
				us expectedSpeed{45};

				pokemon.setNatureIDsArray({{toNatureID(BuiltinNatureID::Careful)}}, natureRegistry);

				THEN("the computed stats aren't modified")
				{
					CHECK((pokemon.getMaximumHealth() == expectedMaxHealth));
					CHECK((pokemon.getHealth() == expectedHealth));
					CHECK((pokemon.getAttack() == expectedAttack));
					CHECK((pokemon.getDefense() == expectedDefense));
					CHECK((pokemon.getSpAttack() == expectedSpAttack));
					CHECK((pokemon.getSpDefense() == expectedSpDefense));
					CHECK((pokemon.getSpeed() == expectedSpeed));
				}
			}
		}
	}

	GIVEN("recomputeStats")
	{
		Pokemon pokemon{
			makePokemon({
				.mMetadata = {
				    .mBaseStats = {.mMaxHealth = 100, .mAttack = 100, .mDefense = 100, .mSpAttack = 100, .mSpDefense = 100, .mSpeed = 100},
				},
				.mPokemonIVs = {0, 15, 30, 20, 2, 5},
				.mHealth = 100,
				.mLevel = 10,
			}),
		};

		GIVEN("a damaged Pokemon")
		{
			Pokemon damagedPokemon{
				makePokemon({
					.mMetadata = {.mBaseStats = {.mMaxHealth = 100}},
					.mHealth = 25,
					.mLevel = 10,
				}),
			};

			REQUIRE((damagedPokemon.getMaximumHealth() == 40));
			REQUIRE((damagedPokemon.getHealth() == 25));

			damagedPokemon.setPokemonIV(0, 13);

			THEN("increasing maximum health preserves the amount of missing health")
			{
				CHECK((damagedPokemon.getMaximumHealth() == 41));
				CHECK((damagedPokemon.getHealth() == 26));
			}
		}

		GIVEN("a fainted Pokemon")
		{
			pokemon.setHealth(0);
			pokemon.setPokemonIV(0, 31);

			THEN("increasing maximum health does not revive it")
			{
				CHECK((pokemon.getMaximumHealth() == 43));
				CHECK((pokemon.getHealth() == 0));
				CHECK(pokemon.isFainted());
			}
		}

		GIVEN("a Pokemon with more current health than a maximum health decrease")
		{
			Pokemon lowHealthPokemon{
				makePokemon({
					.mMetadata = {.mBaseStats = {.mMaxHealth = 100}},
					.mPokemonIVs = {31, 0, 0, 0, 0, 0},
					.mHealth = 5,
					.mLevel = 10,
				}),
			};

			lowHealthPokemon.setPokemonIV(0, 0);

			THEN("decreasing maximum health leaves current health at a minimum of 1")
			{
				CHECK((lowHealthPokemon.getMaximumHealth() == 40));
				CHECK((lowHealthPokemon.getHealth() == 2));
				CHECK_FALSE(lowHealthPokemon.isFainted());
			}
		}

		GIVEN("a Pokemon with less current health than a maximum health decrease")
		{
			Pokemon lowHealthPokemon{
				makePokemon({
					.mMetadata = {.mBaseStats = {.mMaxHealth = 100}},
					.mPokemonIVs = {31, 0, 0, 0, 0, 0},
					.mHealth = 2,
					.mLevel = 10,
				}),
			};

			lowHealthPokemon.setPokemonIV(0, 0);

			THEN("decreasing maximum health leaves current health at a minimum of 1")
			{
				CHECK((lowHealthPokemon.getMaximumHealth() == 40));
				CHECK((lowHealthPokemon.getHealth() == 1));
				CHECK_FALSE(lowHealthPokemon.isFainted());
			}
		}

		GIVEN("a Pokemon with the largest possible stat")
		{
			WHEN("handling the pokemon's health")
			{
				pokemon.setMaximumHealth(255);
				pokemon.setPokemonIV(0, 31);
				pokemon.setPokemonEV(0, 252);
				pokemon.setLevel(100);

				THEN("the stat is set properly")
				{
					CHECK((pokemon.getMaximumHealth() == 714));
					CHECK((pokemon.getHealth() == 714));
				}
			}

			GIVEN("handling the pokemon's other stats")
			{
				WHEN("calling with no stat boosting nature")
				{
					pokemon.setAttack(255);
					pokemon.setPokemonIV(1, 31);
					pokemon.setPokemonEV(1, 252);
					pokemon.setLevel(100);

					THEN("the stat is set properly")
					{
						CHECK((pokemon.getAttack() == 609));
					}
				}

				WHEN("calling with a stat boosting nature")
				{
					pokemon.setNatureID(0, toNatureID(BuiltinNatureID::Brave), natureRegistry);
					pokemon.setAttack(255);
					pokemon.setPokemonIV(1, 31);
					pokemon.setPokemonEV(1, 252);
					pokemon.setLevel(100);

					THEN("the stat is set properly")
					{
						CHECK((pokemon.getAttack() == 669));
					}
				}
			}
		}
	}

	WHEN("operator==")
	{
		Pokemon pokemon{makePokemon({})};

		GIVEN("two default constructed Pokemon")
		{
			Pokemon other{makePokemon({})};

			THEN("they are equal")
			{
				CHECK((pokemon == other));
			}
		}

		GIVEN("for mName modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mMetadata = {.mName = "Test"}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for base and calculated stats modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mMetadata = {.mBaseStats = {.mAttack = 200}}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for IVs modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mPokemonIVs = {25}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for EVs modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mPokemonEVs = {25}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for non volatile status IDs modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mNonVolatileStatusIDs = {toStatusID(BuiltinStatusID::Paralysis)}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for move IDs modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mMoveMetas = {{{.mMoveID = toMoveID(BuiltinMoveID::KarateChop)}}}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for egg group IDs modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mMetadata = {.mEggGroupIDs = {toEggGroupID(BuiltinEggGroupID::Field)}}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for max PP modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mMoveMetas = {{{.mMoveID = toMoveID(BuiltinMoveID::Pound), .mPPMaxAmount = 2}}}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for default PP modified in one Pokemon")
		{
			Pokemon other{
				makePokemon({.mMoveMetas = {{{.mMoveID = toMoveID(BuiltinMoveID::Pound), .mPPMaxAmount = 2, .mPPDefaultAmount = 2}}}}),
			};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for type IDs modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mMetadata = {.mTypeIDs = {toTypeID(BuiltinTypeID::Bug)}}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for ability entries modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mAbilityEntries = {{{.mAbilityID = toAbilityID(BuiltinAbilityID::CloudNine)}}}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for item IDs modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mItemIDs = {toItemID(BuiltinItemID::CheriBerry)}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for nature IDs modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mNatureIDs = {toNatureID(BuiltinNatureID::Hardy)}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for health modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mHealth = 25})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for level and levelDamageFactor modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mLevel = 25})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for pokemon ID modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mMetadata = {.mPokemonID = toPokemonID(BuiltinPokemonID::Charmander)}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for learnset ID modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mMetadata = {.mLearnsetID = toLearnsetID(BuiltinLearnsetID::CharmeleonLearnset)}})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("for gender modified in one Pokemon")
		{
			Pokemon other{makePokemon({.mGender = PokemonGender::Genderless})};

			THEN("they are not equal")
			{
				CHECK((pokemon != other));
			}
		}

		GIVEN("two Pokemon modified the same way")
		{
			Pokemon other{makePokemon({.mMetadata = {.mName = "Same Name"}})};
			pokemon.setName("Same Name");

			THEN("they are equal")
			{
				CHECK((pokemon == other));
			}
		}
	}
}

// NOLINTEND(misc-const-correctness,cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers,readability-function-cognitive-complexity)

/*! @file learnsetRegistry.test.cpp
	@brief C++ file for running tests for the LearnsetRegistry.
	@date 11/30/2026
	@since 0.12.50
	@version 0.12.58
	@author Matthew Moore
*/

#include "Registry/learnsetRegistry.h"

#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>

#include "Configuration/learnsetRegistryConfiguration.h"
#include "Core/typedefs.h"
#include "Learnset/builtInLearnsetID.h"
#include "Learnset/constants.h"
#include "Learnset/learnsetID.h"
#include "Learnset/learnsetMeta.h"
#include "Move/builtInMoveID.h"
#include "Validation/Registry/registryError.h"

#include <catch2/catch_test_macros.hpp>

using PocketCore::Configuration::LearnsetRegistryConfiguration;
using PocketCore::Core::ub;
using PocketCore::Learnset::AcquisitionMethod;
using PocketCore::Learnset::BuiltinLearnsetID;
using PocketCore::Learnset::EMPTY_LEARNSET_ID;
using PocketCore::Learnset::LEARNSET_NAME_NONE;
using PocketCore::Learnset::LearnsetID;
using PocketCore::Learnset::LearnsetMeta;
using PocketCore::Learnset::toLearnsetID;
using PocketCore::Move::BuiltinMoveID;
using PocketCore::Move::toMoveID;
using PocketCore::Registry::Learnset::LearnsetRegistry;
using PocketCore::Validation::Registry::RegistryError;

template <typename Registry>
concept PubliclyStructurallyMutable = requires(Registry &registry) { registry.setAmountRegistered(0); };

static_assert(!PubliclyStructurallyMutable<LearnsetRegistry>);

// NOLINTBEGIN(misc-const-correctness,cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers,readability-function-cognitive-complexity)

SCENARIO("LearnsetRegistry")
{
	std::unique_ptr<LearnsetRegistry> registryStorage{std::make_unique<LearnsetRegistry>()};
	LearnsetRegistry &registry{*registryStorage};
	ub finalLearnsetUnderlyingValue{std::to_underlying(BuiltinLearnsetID::FinalLearnset)};

	GIVEN("a default constructed learnset registry")
	{
		THEN("Bulbasaur Learnset has the appropriate properties")
		{
			LearnsetMeta expected{
				.mName = "Bulbasaur Learnset",
				.mEntries = {
                    {
  						.mMoveID = toMoveID(BuiltinMoveID::Growl),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
   					{
  						.mMoveID = toMoveID(BuiltinMoveID::Tackle),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
                        .mMoveID = toMoveID(BuiltinMoveID::VineWhip),
                        .mLevelRequirement = 3,
                        .mAcquisitionMethod = AcquisitionMethod::LevelUp,
                    },
				},
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::BulbasaurLearnset),
			};

			const LearnsetMeta *actual{registry.getLearnsetMetadata(toLearnsetID(BuiltinLearnsetID::BulbasaurLearnset))};

			CHECK((expected == *actual));
		}

		THEN("Ivysaur Learnset has the appropriate properties")
		{
			LearnsetMeta expected{
				.mName = "Ivysaur Learnset",
				.mEntries = {
                    {
  						.mMoveID = toMoveID(BuiltinMoveID::Growl),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
   					{
  						.mMoveID = toMoveID(BuiltinMoveID::Tackle),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
                        .mMoveID = toMoveID(BuiltinMoveID::VineWhip),
                        .mLevelRequirement = 3,
                        .mAcquisitionMethod = AcquisitionMethod::LevelUp,
                    },
				},
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::IvysaurLearnset),
			};

			const LearnsetMeta *actual{registry.getLearnsetMetadata(toLearnsetID(BuiltinLearnsetID::IvysaurLearnset))};

			CHECK((expected == *actual));
		}

		THEN("Venusaur Learnset has the appropriate properties")
		{
			LearnsetMeta expected{
				.mName = "Venusaur Learnset",
				.mEntries = {
                    {
  						.mMoveID = toMoveID(BuiltinMoveID::Growl),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
   					{
  						.mMoveID = toMoveID(BuiltinMoveID::Tackle),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
                        .mMoveID = toMoveID(BuiltinMoveID::VineWhip),
                        .mLevelRequirement = 3,
                        .mAcquisitionMethod = AcquisitionMethod::LevelUp,
                    },
				},
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::VenusaurLearnset),
			};

			const LearnsetMeta *actual{registry.getLearnsetMetadata(toLearnsetID(BuiltinLearnsetID::VenusaurLearnset))};

			CHECK((expected == *actual));
		}

		THEN("Charmander Learnset has the appropriate properties")
		{
			LearnsetMeta expected{
				.mName = "Charmander Learnset",
				.mEntries = {
                    {
  						.mMoveID = toMoveID(BuiltinMoveID::Growl),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
   					{
  						.mMoveID = toMoveID(BuiltinMoveID::Tackle),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
                        .mMoveID = toMoveID(BuiltinMoveID::Ember),
                        .mLevelRequirement = 4,
                        .mAcquisitionMethod = AcquisitionMethod::LevelUp,
                    },
				},
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::CharmanderLearnset),
			};

			const LearnsetMeta *actual{registry.getLearnsetMetadata(toLearnsetID(BuiltinLearnsetID::CharmanderLearnset))};

			CHECK((expected == *actual));
		}

		THEN("Charmeleon Learnset has the appropriate properties")
		{
			LearnsetMeta expected{
				.mName = "Charmeleon Learnset",
				.mEntries = {
                    {
  						.mMoveID = toMoveID(BuiltinMoveID::Growl),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
   					{
  						.mMoveID = toMoveID(BuiltinMoveID::Tackle),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
                        .mMoveID = toMoveID(BuiltinMoveID::Ember),
                        .mLevelRequirement = 4,
                        .mAcquisitionMethod = AcquisitionMethod::LevelUp,
                    },
				},
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::CharmeleonLearnset),
			};

			const LearnsetMeta *actual{registry.getLearnsetMetadata(toLearnsetID(BuiltinLearnsetID::CharmeleonLearnset))};

			CHECK((expected == *actual));
		}

		THEN("Charizard Learnset has the appropriate properties")
		{
			LearnsetMeta expected{
				.mName = "Charizard Learnset",
				.mEntries = {
				    {
  						.mMoveID = toMoveID(BuiltinMoveID::DragonClaw),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
  						.mMoveID = toMoveID(BuiltinMoveID::Growl),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
   					{
  						.mMoveID = toMoveID(BuiltinMoveID::Tackle),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
                        .mMoveID = toMoveID(BuiltinMoveID::Ember),
                        .mLevelRequirement = 4,
                        .mAcquisitionMethod = AcquisitionMethod::LevelUp,
                    },
				},
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::CharizardLearnset),
			};

			const LearnsetMeta *actual{registry.getLearnsetMetadata(toLearnsetID(BuiltinLearnsetID::CharizardLearnset))};

			CHECK((expected == *actual));
		}

		THEN("Squirtle Learnset has the appropriate properties")
		{
			LearnsetMeta expected{
				.mName = "Squirtle Learnset",
				.mEntries = {
   					{
  						.mMoveID = toMoveID(BuiltinMoveID::Tackle),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
  						.mMoveID = toMoveID(BuiltinMoveID::TailWhip),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
                        .mMoveID = toMoveID(BuiltinMoveID::WaterGun),
                        .mLevelRequirement = 3,
                        .mAcquisitionMethod = AcquisitionMethod::LevelUp,
                    },
				},
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::SquirtleLearnset),
			};

			const LearnsetMeta *actual{registry.getLearnsetMetadata(toLearnsetID(BuiltinLearnsetID::SquirtleLearnset))};

			CHECK((expected == *actual));
		}

		THEN("Wartortle Learnset has the appropriate properties")
		{
			LearnsetMeta expected{
				.mName = "Wartortle Learnset",
				.mEntries = {
   					{
  						.mMoveID = toMoveID(BuiltinMoveID::Tackle),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
  						.mMoveID = toMoveID(BuiltinMoveID::TailWhip),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
                        .mMoveID = toMoveID(BuiltinMoveID::WaterGun),
                        .mLevelRequirement = 3,
                        .mAcquisitionMethod = AcquisitionMethod::LevelUp,
                    },
				},
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::WartortleLearnset),
			};

			const LearnsetMeta *actual{registry.getLearnsetMetadata(toLearnsetID(BuiltinLearnsetID::WartortleLearnset))};

			CHECK((expected == *actual));
		}

		THEN("Blastoise Learnset has the appropriate properties")
		{
			LearnsetMeta expected{
				.mName = "Blastoise Learnset",
				.mEntries = {
   					{
  						.mMoveID = toMoveID(BuiltinMoveID::Tackle),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
  						.mMoveID = toMoveID(BuiltinMoveID::TailWhip),
  						.mLevelRequirement = 1,
  						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
   					},
                    {
                        .mMoveID = toMoveID(BuiltinMoveID::WaterGun),
                        .mLevelRequirement = 3,
                        .mAcquisitionMethod = AcquisitionMethod::LevelUp,
                    },
				},
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::BlastoiseLearnset),
			};

			const LearnsetMeta *actual{registry.getLearnsetMetadata(toLearnsetID(BuiltinLearnsetID::BlastoiseLearnset))};

			CHECK((expected == *actual));
		}

		THEN("Ditto Learnset has the appropriate properties")
		{
			LearnsetMeta expected{
				.mName = "Ditto Learnset",
				.mEntries = {
				    {
						.mMoveID = toMoveID(BuiltinMoveID::Transform),
						.mLevelRequirement = 1,
						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
					},
				},
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::DittoLearnset),
			};

			const LearnsetMeta *actual{registry.getLearnsetMetadata(toLearnsetID(BuiltinLearnsetID::DittoLearnset))};

			CHECK((expected == *actual));
		}

		THEN("Garchomp Learnset has the appropriate properties")
		{
			LearnsetMeta expected{
				.mName = "Garchomp Learnset",
				.mEntries = {
    				{
                		.mMoveID = toMoveID(BuiltinMoveID::SandTomb),
                		.mLevelRequirement = 1,
                		.mAcquisitionMethod = AcquisitionMethod::LevelUp,
                	},
				    {
						.mMoveID = toMoveID(BuiltinMoveID::Tackle),
						.mLevelRequirement = 1,
						.mAcquisitionMethod = AcquisitionMethod::LevelUp,
					},
				},
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::GarchompLearnset),
			};

			const LearnsetMeta *actual{registry.getLearnsetMetadata(toLearnsetID(BuiltinLearnsetID::GarchompLearnset))};

			CHECK((expected == *actual));
		}
	}

	GIVEN("getLearnsetMetadata")
	{
		THEN("unknown IDs are absent")
		{
			CHECK((registry.getLearnsetMetadata(LearnsetID{200}) == nullptr));
		}

		THEN("the metadata is retrieved when accessed by a valid Learnset ID")
		{
			LearnsetMeta expected{
				.mName = std::string(LEARNSET_NAME_NONE),
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::None),
			};

			CHECK((expected == *registry.getLearnsetMetadata(EMPTY_LEARNSET_ID)));
		}
	}

	GIVEN("getLearnsetID")
	{
		THEN("unknown IDs are absent")
		{
			CHECK_FALSE(registry.getLearnsetID("Unknown").has_value());
		}

		THEN("the Learnset ID is retrieved by valid Learnset name")
		{
			std::optional<LearnsetID> learnsetID{registry.getLearnsetID(LEARNSET_NAME_NONE)};

			REQUIRE(learnsetID.has_value());

			// NOLINTNEXTLINE(bugprone-unchecked-optional-access)
			CHECK((learnsetID == toLearnsetID(BuiltinLearnsetID::None)));
		}
	}

	GIVEN("getLearnsetName")
	{
		THEN("unknown IDs are absent")
		{
			CHECK_FALSE(registry.getLearnsetName(LearnsetID{200}).has_value());
		}

		THEN("a registered learnset name is returned by stable ID")
		{
			std::optional<std::string_view> learnsetName{registry.getLearnsetName(toLearnsetID(BuiltinLearnsetID::None))};

			REQUIRE(learnsetName.has_value());

			// NOLINTNEXTLINE(bugprone-unchecked-optional-access)
			CHECK((learnsetName == LEARNSET_NAME_NONE));
		}
	}

	GIVEN("getAmountRegistered")
	{
		THEN("the registered span contains the exact amount of built-in entries")
		{
			CHECK((registry.getAmountRegistered() == finalLearnsetUnderlyingValue));
		}
	}

	GIVEN("getEntry")
	{
		THEN("an invalid internal array index has no metadata")
		{
			CHECK((registry.getEntry(2'000) == nullptr));
		}

		THEN("a valid internal array index has metadata")
		{
			LearnsetMeta expected{
				.mName = std::string(LEARNSET_NAME_NONE),
				.mLearnsetID = toLearnsetID(BuiltinLearnsetID::None),
			};

			const LearnsetMeta *learnsetMeta{registry.getEntry(0)};

			REQUIRE((learnsetMeta != nullptr));
			CHECK((*learnsetMeta == expected));
		}
	}

	GIVEN("getRegisteredLearnsets")
	{
		THEN("the amount of learnsets returned matches the amount that are built-in")
		{
			CHECK((registry.getRegisteredLearnsets().size() == finalLearnsetUnderlyingValue));
		}
	}

	GIVEN("getNextLearnsetID")
	{
		THEN("the next available stable Learnset ID is after all built in learnset IDs")
		{
			CHECK((registry.getNextLearnsetID() == finalLearnsetUnderlyingValue));
		}
	}

	GIVEN("findIndexByLearnsetID")
	{
		THEN("an unknown stable ID has no internal index")
		{
			std::optional<ub> learnsetIndex{registry.findIndexByLearnsetID(LearnsetID{200})};
			CHECK_FALSE(learnsetIndex.has_value());
		}

		THEN("the internal array index is retrieved by valid Learnset ID")
		{
			std::optional<ub> learnsetIndex{registry.findIndexByLearnsetID(EMPTY_LEARNSET_ID)};

			REQUIRE(learnsetIndex.has_value());
			// NOLINTNEXTLINE(bugprone-unchecked-optional-access)
			CHECK((learnsetIndex == 0));
		}
	}

	GIVEN("hasLearnset")
	{
		WHEN("calling the string_view overload")
		{
			THEN("an unknown learnset name has no entry")
			{
				CHECK_FALSE(registry.hasLearnset("Unknown"));
			}

			THEN("a known learnset name has an entry")
			{
				CHECK(registry.hasLearnset(LEARNSET_NAME_NONE));
			}
		}

		WHEN("calling the LearnsetID overload")
		{
			THEN("an unknown learnset ID has no entry")
			{
				CHECK_FALSE(registry.hasLearnset(LearnsetID{200}));
			}

			THEN("a known learnset ID has an entry")
			{
				CHECK(registry.hasLearnset(EMPTY_LEARNSET_ID));
			}
		}
	}

	WHEN("operator==")
	{
		GIVEN("two default constructed registries")
		{
			std::unique_ptr<LearnsetRegistry> other{std::make_unique<LearnsetRegistry>()};

			THEN("they are equal")
			{
				CHECK((registry == *other));
			}
		}

		GIVEN("for an entry added in one registry")
		{
			std::unique_ptr<LearnsetRegistryConfiguration> other{std::make_unique<LearnsetRegistryConfiguration>()};
			std::expected<LearnsetID, RegistryError> result{other->addLearnset({.mName = "test"})};

			THEN("they are not equal")
			{
				REQUIRE(result.has_value());
				CHECK((registry != other->getRuntimeRegistry()));
			}
		}

		GIVEN("for an entry removed in one registry")
		{
			std::unique_ptr<LearnsetRegistryConfiguration> other{std::make_unique<LearnsetRegistryConfiguration>()};
			std::expected<LearnsetID, RegistryError> result{other->removeLearnset(toLearnsetID(BuiltinLearnsetID::None))};

			THEN("they are not equal")
			{
				REQUIRE(result.has_value());
				CHECK((registry != other->getRuntimeRegistry()));
			}
		}

		GIVEN("for an entry modified in one registry")
		{
			std::unique_ptr<LearnsetRegistryConfiguration> other{std::make_unique<LearnsetRegistryConfiguration>()};
			std::expected<void, RegistryError> result{
				other->updateLearnset(toLearnsetID(BuiltinLearnsetID::None), {.mName = "test"}),
			};

			THEN("they are not equal")
			{
				REQUIRE(result.has_value());
				CHECK((registry != other->getRuntimeRegistry()));
			}
		}
	}
}

// NOLINTEND(misc-const-correctness,cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers,readability-function-cognitive-complexity)

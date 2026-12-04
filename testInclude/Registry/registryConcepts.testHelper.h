/*! @file registryConcepts.testHelper.h
	@brief Contains the registry concepts test helper implementation
	@date 12/03/2026
	@since 0.12.61
	@version 0.12.61
	@author Matthew Moore
*/

#ifndef TEST_INCLUDE_REGISTRY_REGISTRY_CONCEPTS_TEST_HELPER_H
#define TEST_INCLUDE_REGISTRY_REGISTRY_CONCEPTS_TEST_HELPER_H

namespace PocketCore::Testing
{
	template <typename Registry>
	concept PubliclyStructurallyMutable = requires(Registry &registry) { registry.setAmountRegistered(0); };

	template <typename Registry, auto Effectiveness>
	concept PubliclyMutableTypeChart = requires(Registry &registry) { registry.setTypeChartCell(0, 0, Effectiveness); };
} // namespace PocketCore::Testing

#endif
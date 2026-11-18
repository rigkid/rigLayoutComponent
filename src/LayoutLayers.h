#pragma once

/**
 * @file
 * @brief Document-wide and page-item layer helpers for compose and editors.
 * @details Declarations only - bodies live in LayoutLayers.cpp so the many
 * UI and compose translation units that include this header stay cheap to
 * rebuild when layer logic changes.
 */

#include <entt/entt.hpp>

#include <string>
#include <vector>

namespace rigkit {

class MEcs;

namespace layout {

/** @brief True when @p e is a CDocumentLayer entity. */
bool isDocumentLayer(MEcs& ecs, entt::entity e);

/** @brief Next free document-layer order (max + 1). */
int nextDocumentLayerOrder(MEcs& ecs);

/** @brief Document layer with @p name, or entt::null. */
entt::entity findDocumentLayerByName(MEcs& ecs, const std::string& name);

/** @brief Find-or-create a document layer with @p name at @p order. */
entt::entity createDocumentLayer(MEcs& ecs, const std::string& name, int order, float r = 0.35f,
								 float g = 0.55f, float b = 0.85f);

/** @brief Document layers sorted by order; @p frontFirst reverses. */
std::vector<entt::entity> documentLayerStack(MEcs& ecs, bool frontFirst);

/**
 * @brief Guarantee the stock Masters / Text / Layer 1 stack exists and every
 * layered item carries a CLayerRef. Steady state touches nothing.
 * @return The default user layer ("Layer 1").
 */
entt::entity ensureDocumentLayers(MEcs& ecs);

/** @brief Layer new story text lands on ("Text"). */
entt::entity defaultTextLayer(MEcs& ecs);

/** @brief Layer master chrome lands on ("Masters"). */
entt::entity defaultMasterLayer(MEcs& ecs);

/** @brief Layer user items land on ("Layer 1"). */
entt::entity defaultUserLayer(MEcs& ecs);

/** @brief Document layer @p e is assigned to, or entt::null. */
entt::entity itemDocumentLayer(MEcs& ecs, entt::entity e);

/** @brief Visibility of the document layer @p e sits on (unassigned = visible). */
bool documentLayerVisible(MEcs& ecs, entt::entity e);

/** @brief Lock state of the document layer @p e sits on (unassigned = unlocked). */
bool documentLayerLocked(MEcs& ecs, entt::entity e);

/** @brief Order of the document layer @p e sits on (unassigned = 0). */
int documentLayerOrderOf(MEcs& ecs, entt::entity e);

/** @brief Point @p e at @p layer (falls back to the default user layer). */
void assignDocumentLayer(MEcs& ecs, entt::entity e, entt::entity layer);

/** @brief Add @p tag to @p e's CTags (creates the component when missing). */
void tagEntity(MEcs& ecs, entt::entity e, const std::string& tag);

/** @brief True when @p e carries @p tag on CTags. */
bool entityHasTag(MEcs& ecs, entt::entity e, const std::string& tag);

/**
 * @brief True when the document layer of @p item carries any of @p tags.
 * @details Unassigned items are not omitted.
 */
bool documentLayerHasAnyTag(MEcs& ecs, entt::entity item, const std::vector<std::string>& tags);

/** @brief True when @p e is parented to @p page. */
bool onPage(MEcs& ecs, entt::entity e, entt::entity page);

/** @brief True for item kinds that participate in page layer stacking. */
bool isPageLayerItem(MEcs& ecs, entt::entity e);

/** @brief Item visibility combining its document layer and own CLayer. */
bool layerVisible(MEcs& ecs, entt::entity e);

/** @brief Item lock state combining its document layer and own CLayer. */
bool layerLocked(MEcs& ecs, entt::entity e);

/** @brief Item's own CLayer order (missing = 0). */
int layerOrder(MEcs& ecs, entt::entity e);

/** @brief Next free CLayer order among items on @p page. */
int nextPageLayerOrder(MEcs& ecs, entt::entity page);

/** @brief Give @p e a CLayer (top of @p page) and a document layer ref. */
void attachItemToPageLayer(MEcs& ecs, entt::entity e, entt::entity page,
						   entt::entity documentLayer);

/** @brief Dress every layerable item on @p page that still lacks layer data. */
void ensurePageLayers(MEcs& ecs, entt::entity page, entt::entity documentLayer);

/** @brief Items on @p page sorted by document layer then CLayer order. */
std::vector<entt::entity> pageLayerStack(MEcs& ecs, entt::entity page, bool frontFirst,
										 entt::entity documentLayer = entt::null);

/** @brief Raise @p e above everything else on @p page. */
void bringPageItemToFront(MEcs& ecs, entt::entity e, entt::entity page,
						  entt::entity documentLayer = entt::null);

/** @brief Drop @p e below everything else on @p page. */
void sendPageItemToBack(MEcs& ecs, entt::entity e, entt::entity page,
						entt::entity documentLayer = entt::null);

} // namespace layout
} // namespace rigkit

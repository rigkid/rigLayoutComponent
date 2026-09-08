#pragma once

/**
 * @file
 * @brief Document-wide and page-item layer helpers for compose and editors.
 */

#include "ecs/MEcs.h"
#include "ecs/components/CGuide.h"
#include "CLayer.h"
#include "CLayout.h"
#include "CLine.h"
#include "CRectangle.h"
#include "CRelationship.h"
#include "CText.h"
#include "CTransform.h"

#include <algorithm>
#include <string>
#include <vector>

namespace rigkit {
namespace layout {

inline bool isDocumentLayer(MEcs& ecs, entt::entity e) {
	return e != entt::null && ecs.hasComponent<ecs::CDocumentLayer>(e);
}

inline int nextDocumentLayerOrder(MEcs& ecs) {
	int maxOrder = -1;
	for (auto e : ecs.view<ecs::CDocumentLayer>()) {
		maxOrder = std::max(maxOrder, ecs.getComponent<ecs::CDocumentLayer>(e).order);
	}
	return maxOrder + 1;
}

inline entt::entity findDocumentLayerByName(MEcs& ecs, const std::string& name) {
	for (auto e : ecs.view<ecs::CDocumentLayer>()) {
		if (ecs.getComponent<ecs::CDocumentLayer>(e).name == name) {
			return e;
		}
	}
	return entt::null;
}

inline entt::entity createDocumentLayer(MEcs& ecs, const std::string& name, int order,
										float r = 0.35f, float g = 0.55f, float b = 0.85f) {
	auto existing = findDocumentLayerByName(ecs, name);
	if (existing != entt::null) {
		return existing;
	}
	auto e = ecs.createEntity(name);
	ecs::CDocumentLayer layer;
	layer.name = name;
	layer.order = order;
	layer.colorR = r;
	layer.colorG = g;
	layer.colorB = b;
	ecs.addComponent(e, layer);
	return e;
}

inline std::vector<entt::entity> documentLayerStack(MEcs& ecs, bool frontFirst) {
	std::vector<entt::entity> layers;
	for (auto e : ecs.view<ecs::CDocumentLayer>()) {
		layers.push_back(e);
	}
	std::sort(layers.begin(), layers.end(), [&](entt::entity a, entt::entity b) {
		const int oa = ecs.getComponent<ecs::CDocumentLayer>(a).order;
		const int ob = ecs.getComponent<ecs::CDocumentLayer>(b).order;
		if (oa != ob) {
			return frontFirst ? (oa > ob) : (oa < ob);
		}
		return entt::to_integral(a) < entt::to_integral(b);
	});
	return layers;
}

inline entt::entity ensureDocumentLayers(MEcs& ecs) {
	auto masters = createDocumentLayer(ecs, "Masters", 0, 0.55f, 0.45f, 0.70f);
	auto text = createDocumentLayer(ecs, "Text", 1, 0.30f, 0.55f, 0.45f);
	auto layer1 = createDocumentLayer(ecs, "Layer 1", 2, 0.35f, 0.55f, 0.85f);
	(void)masters;
	(void)text;

	// Runs every frame from panels and page draws, so only sweep entities
	// still missing a ref: steady state touches nothing. Deleting a layer
	// reassigns its items explicitly (Layers panel), so refs stay valid.
	for (auto e : ecs.registry().view<ecs::CLayer>(entt::exclude<ecs::CLayerRef>)) {
		if (isDocumentLayer(ecs, e)) {
			continue;
		}
		ecs.addComponent(e, ecs::CLayerRef{layer1});
	}
	return layer1;
}

inline entt::entity defaultTextLayer(MEcs& ecs) {
	ensureDocumentLayers(ecs);
	auto e = findDocumentLayerByName(ecs, "Text");
	return e != entt::null ? e : findDocumentLayerByName(ecs, "Layer 1");
}

inline entt::entity defaultMasterLayer(MEcs& ecs) {
	ensureDocumentLayers(ecs);
	auto e = findDocumentLayerByName(ecs, "Masters");
	return e != entt::null ? e : findDocumentLayerByName(ecs, "Layer 1");
}

inline entt::entity defaultUserLayer(MEcs& ecs) {
	ensureDocumentLayers(ecs);
	auto e = findDocumentLayerByName(ecs, "Layer 1");
	return e != entt::null ? e : defaultTextLayer(ecs);
}

inline entt::entity itemDocumentLayer(MEcs& ecs, entt::entity e) {
	if (e == entt::null || !ecs.hasComponent<ecs::CLayerRef>(e)) {
		return entt::null;
	}
	const auto layer = ecs.getComponent<ecs::CLayerRef>(e).layer;
	if (layer == entt::null || !ecs.registry().valid(layer) || !isDocumentLayer(ecs, layer)) {
		return entt::null;
	}
	return layer;
}

inline bool documentLayerVisible(MEcs& ecs, entt::entity e) {
	const auto layer = itemDocumentLayer(ecs, e);
	if (layer == entt::null) {
		return true;
	}
	return ecs.getComponent<ecs::CDocumentLayer>(layer).visible;
}

inline bool documentLayerLocked(MEcs& ecs, entt::entity e) {
	const auto layer = itemDocumentLayer(ecs, e);
	if (layer == entt::null) {
		return false;
	}
	return ecs.getComponent<ecs::CDocumentLayer>(layer).locked;
}

inline int documentLayerOrderOf(MEcs& ecs, entt::entity e) {
	const auto layer = itemDocumentLayer(ecs, e);
	if (layer == entt::null) {
		return 0;
	}
	return ecs.getComponent<ecs::CDocumentLayer>(layer).order;
}

inline void assignDocumentLayer(MEcs& ecs, entt::entity e, entt::entity layer) {
	if (e == entt::null) {
		return;
	}
	if (layer == entt::null || !ecs.registry().valid(layer) || !isDocumentLayer(ecs, layer)) {
		layer = defaultUserLayer(ecs);
	}
	if (ecs.hasComponent<ecs::CLayerRef>(e)) {
		ecs.getComponent<ecs::CLayerRef>(e).layer = layer;
	} else {
		ecs.addComponent(e, ecs::CLayerRef{layer});
	}
}

inline bool onPage(MEcs& ecs, entt::entity e, entt::entity page) {
	return ecs.hasComponent<ecs::CRelationship>(e) &&
		   ecs.getComponent<ecs::CRelationship>(e).parent == page;
}

inline bool isPageLayerItem(MEcs& ecs, entt::entity e) {
	return ecs.hasComponent<ecs::CRectangle>(e) ||
		   (ecs.hasComponent<ecs::CText>(e) && ecs.hasComponent<ecs::CTransform>(e)) ||
		   ecs.hasComponent<ecs::CLine>(e) || ecs.hasComponent<ecs::CGuide>(e);
}

inline bool layerVisible(MEcs& ecs, entt::entity e) {
	if (!documentLayerVisible(ecs, e)) {
		return false;
	}
	if (!ecs.hasComponent<ecs::CLayer>(e)) {
		return true;
	}
	return ecs.getComponent<ecs::CLayer>(e).visible;
}

inline bool layerLocked(MEcs& ecs, entt::entity e) {
	if (documentLayerLocked(ecs, e)) {
		return true;
	}
	if (!ecs.hasComponent<ecs::CLayer>(e)) {
		return false;
	}
	return ecs.getComponent<ecs::CLayer>(e).locked;
}

inline int layerOrder(MEcs& ecs, entt::entity e) {
	if (!ecs.hasComponent<ecs::CLayer>(e)) {
		return 0;
	}
	return ecs.getComponent<ecs::CLayer>(e).order;
}

inline int nextPageLayerOrder(MEcs& ecs, entt::entity page) {
	int maxOrder = -1;
	for (auto e : ecs.view<ecs::CRelationship>()) {
		if (!onPage(ecs, e, page) || !ecs.hasComponent<ecs::CLayer>(e)) {
			continue;
		}
		maxOrder = std::max(maxOrder, ecs.getComponent<ecs::CLayer>(e).order);
	}
	return maxOrder + 1;
}

inline void attachItemToPageLayer(MEcs& ecs, entt::entity e, entt::entity page,
								  entt::entity documentLayer) {
	if (!ecs.hasComponent<ecs::CLayer>(e)) {
		ecs::CLayer layer;
		layer.order = nextPageLayerOrder(ecs, page);
		ecs.addComponent(e, layer);
	}
	assignDocumentLayer(ecs, e, documentLayer);
}

inline void ensurePageLayers(MEcs& ecs, entt::entity page, entt::entity documentLayer) {
	ensureDocumentLayers(ecs);
	if (documentLayer == entt::null) {
		documentLayer = defaultUserLayer(ecs);
	}
	auto consider = [&](entt::entity e) {
		if (ecs.hasComponent<ecs::CLayer>(e) && ecs.hasComponent<ecs::CLayerRef>(e)) {
			return; // already dressed - the per-frame path stays read-only
		}
		if (onPage(ecs, e, page) && isPageLayerItem(ecs, e)) {
			attachItemToPageLayer(ecs, e, page, documentLayer);
		}
	};
	for (auto e : ecs.view<ecs::CGuide>()) {
		consider(e);
	}
	for (auto e : ecs.view<ecs::CLine>()) {
		consider(e);
	}
	for (auto e : ecs.view<ecs::CRectangle>()) {
		consider(e);
	}
	for (auto e : ecs.view<ecs::CText, ecs::CTransform>()) {
		consider(e);
	}
}

inline std::vector<entt::entity> pageLayerStack(MEcs& ecs, entt::entity page, bool frontFirst,
												entt::entity documentLayer = entt::null) {
	ensurePageLayers(ecs, page, documentLayer);
	std::vector<entt::entity> items;
	for (auto e : ecs.view<ecs::CRelationship>()) {
		if (!onPage(ecs, e, page) || !isPageLayerItem(ecs, e)) {
			continue;
		}
		items.push_back(e);
	}
	std::sort(items.begin(), items.end(), [&](entt::entity a, entt::entity b) {
		const int la = documentLayerOrderOf(ecs, a);
		const int lb = documentLayerOrderOf(ecs, b);
		if (la != lb) {
			return frontFirst ? (la > lb) : (la < lb);
		}
		const int oa = layerOrder(ecs, a);
		const int ob = layerOrder(ecs, b);
		if (oa != ob) {
			return frontFirst ? (oa > ob) : (oa < ob);
		}
		return entt::to_integral(a) < entt::to_integral(b);
	});
	return items;
}

inline void bringPageItemToFront(MEcs& ecs, entt::entity e, entt::entity page,
								 entt::entity documentLayer = entt::null) {
	ensurePageLayers(ecs, page, documentLayer);
	attachItemToPageLayer(ecs, e, page, documentLayer);
	ecs.getComponent<ecs::CLayer>(e).order = nextPageLayerOrder(ecs, page);
}

inline void sendPageItemToBack(MEcs& ecs, entt::entity e, entt::entity page,
							   entt::entity documentLayer = entt::null) {
	ensurePageLayers(ecs, page, documentLayer);
	attachItemToPageLayer(ecs, e, page, documentLayer);
	int minOrder = layerOrder(ecs, e);
	for (auto item : pageLayerStack(ecs, page, false, documentLayer)) {
		minOrder = std::min(minOrder, layerOrder(ecs, item));
	}
	ecs.getComponent<ecs::CLayer>(e).order = minOrder - 1;
}

} // namespace layout
} // namespace rigkit

#pragma once

/**
 * @file
 * @brief Document-wide layer helpers shared by compose and Relayout.
 */

#include "CLayer.h"
#include "CLayout.h"
#include "CRelationship.h"
#include "ecs/MEcs.h"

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

	for (auto e : ecs.view<ecs::CLayer>()) {
		if (isDocumentLayer(ecs, e)) {
			continue;
		}
		if (ecs.hasComponent<ecs::CLayerRef>(e)) {
			const auto ref = ecs.getComponent<ecs::CLayerRef>(e).layer;
			if (ref != entt::null && ecs.registry().valid(ref) && isDocumentLayer(ecs, ref)) {
				continue;
			}
		}
		ecs::CLayerRef ref;
		ref.layer = layer1;
		if (ecs.hasComponent<ecs::CLayerRef>(e)) {
			ecs.getComponent<ecs::CLayerRef>(e) = ref;
		} else {
			ecs.addComponent(e, ref);
		}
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

} // namespace layout
} // namespace rigkit

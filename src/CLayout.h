#pragma once

#include <entt/entt.hpp>
#include <glm/glm.hpp>
#include <string>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Master page marker â€” data only. Speaks `rig.layout.master`.
 */
struct CLayoutMaster {
	int side = 2; ///< 0 = left, 1 = right, 2 = single

	std::vector<sProp> GetProperties() {
		static const char* const kSide[] = {"Left", "Right", "Single"};
		return {{0, "Side", EPT_ENUM, &side, kSide, 3}};
	}
};

/**
 * @brief Applied master on a document page â€” data only. Speaks `rig.layout.applied_master`.
 */
struct CLayoutAppliedMaster {
	entt::entity master{entt::null};

	std::vector<sProp> GetProperties() {
		return {};
	}
};

/**
 * @brief Facing-pages preference â€” data only. Speaks `rig.layout.facing`.
 */
struct CLayoutFacing {
	bool enabled = true;
	int binding = 0; ///< 0 = left, 1 = right

	std::vector<sProp> GetProperties() {
		static const char* const kBind[] = {"Left", "Right"};
		return {{0, "Enabled", EPT_BOOL, &enabled},
				{1, "Binding", EPT_ENUM, &binding, kBind, 2}};
	}
};

/**
 * @brief Visual map for a story paragraph style â€” data only. Speaks `rig.layout.paragraph_style`.
 */
struct CLayoutParagraphStyle {
	std::string name;
	entt::entity storyStyle{entt::null};
	entt::entity basedOn{entt::null};
	entt::entity font{entt::null};
	float fontSize = 10.f;
	float leading = 13.f;
	int alignment = 0; ///< 0 left, 1 center, 2 right, 3 justify
	float spaceBefore = 0.f;
	float spaceAfter = 6.f;
	float firstLineIndent = 0.f;
	entt::entity paint{entt::null};
	glm::vec4 rgba{0.f, 0.f, 0.f, 1.f}; ///< host convenience when paint absent

	std::vector<sProp> GetProperties() {
		static const char* const kAlign[] = {"Left", "Center", "Right", "Justify"};
		return {{0, "Name", EPT_STRING, &name},
				{1, "Font Size", EPT_FLOAT, &fontSize},
				{2, "Leading", EPT_FLOAT, &leading},
				{3, "Align", EPT_ENUM, &alignment, kAlign, 4},
				{4, "Space Before", EPT_FLOAT, &spaceBefore},
				{5, "Space After", EPT_FLOAT, &spaceAfter},
				{6, "First Indent", EPT_FLOAT, &firstLineIndent},
				{7, "Color", EPT_COLOR, &rgba.x}};
	}
};

/**
 * @brief Visual map for a story character style â€” data only. Speaks `rig.layout.character_style`.
 */
struct CLayoutCharacterStyle {
	std::string name;
	entt::entity storyStyle{entt::null};
	entt::entity basedOn{entt::null};
	entt::entity font{entt::null};
	float fontSize = 0.f; ///< 0 = inherit
	entt::entity paint{entt::null};
	glm::vec4 rgba{0.f, 0.f, 0.f, 1.f};
	bool italic = false;
	bool bold = false;

	std::vector<sProp> GetProperties() {
		return {{0, "Name", EPT_STRING, &name},
				{1, "Font Size", EPT_FLOAT, &fontSize},
				{2, "Italic", EPT_BOOL, &italic},
				{3, "Bold", EPT_BOOL, &bold},
				{4, "Color", EPT_COLOR, &rgba.x}};
	}
};

/**
 * @brief Frame chain for a story â€” data only. Speaks `rig.layout.frame_chain`.
 */
struct CLayoutFrameChain {
	entt::entity story{entt::null};
	std::vector<entt::entity> frames;
	entt::entity master{entt::null};

	std::vector<sProp> GetProperties() {
		return {};
	}
};

} // namespace ecs
} // namespace rigkit

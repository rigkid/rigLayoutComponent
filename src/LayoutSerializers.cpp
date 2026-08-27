#include "LayoutSerializers.h"

#include "AddSerializer.h"
#include "CLayout.h"
#include "EntityIdRemap.h"
#include "ProjectJson.h"

#include <vector>

namespace rigkit {
namespace layout {
namespace {

using project::addSerializer;
using project::entityIdFromString;
using project::entityIdString;
using project::EntityIdMap;
using project::ordered_json;

struct PendingRef {
	entt::entity owner{entt::null};
	std::string field;
	std::string id;
	size_t index = 0;
};

std::vector<PendingRef>& pending() {
	static std::vector<PendingRef> p;
	return p;
}

void clearPending() {
	pending().clear();
}

entt::entity parseEntityRef(entt::entity owner, const std::string& field, const std::string& id,
							size_t index = 0) {
	if (id.empty()) {
		return entt::null;
	}
	const auto e = entityIdFromString(id);
	if (e != entt::null || (id.size() >= 2 && id[0] == 'e')) {
		return e;
	}
	pending().push_back({owner, field, id, index});
	return entt::null;
}

void writeEntity(ordered_json& j, const char* key, entt::entity e) {
	if (e != entt::null) {
		j[key] = entityIdString(e);
	}
}

bool serializeMaster(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CLayoutMaster>(e)) {
		return false;
	}
	const int side = reg.get<ecs::CLayoutMaster>(e).side;
	if (side == 0) {
		j["side"] = "left";
	} else if (side == 1) {
		j["side"] = "right";
	} else {
		j["side"] = "single";
	}
	return true;
}

bool deserializeMaster(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CLayoutMaster m;
	const std::string side = j.value("side", std::string("single"));
	if (side == "left") {
		m.side = 0;
	} else if (side == "right") {
		m.side = 1;
	} else {
		m.side = 2;
	}
	reg.emplace_or_replace<ecs::CLayoutMaster>(e, m);
	return true;
}

bool serializeAppliedMaster(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CLayoutAppliedMaster>(e)) {
		return false;
	}
	writeEntity(j, "master", reg.get<ecs::CLayoutAppliedMaster>(e).master);
	return true;
}

bool deserializeAppliedMaster(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CLayoutAppliedMaster a;
	if (j.contains("master") && j["master"].is_string()) {
		a.master = parseEntityRef(e, "master", j["master"].get<std::string>());
	}
	reg.emplace_or_replace<ecs::CLayoutAppliedMaster>(e, a);
	return true;
}

bool serializeFacing(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CLayoutFacing>(e)) {
		return false;
	}
	const auto& f = reg.get<ecs::CLayoutFacing>(e);
	j["enabled"] = f.enabled;
	j["binding"] = (f.binding == 1) ? "right" : "left";
	return true;
}

bool deserializeFacing(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CLayoutFacing f;
	f.enabled = j.value("enabled", true);
	const std::string b = j.value("binding", std::string("left"));
	f.binding = (b == "right") ? 1 : 0;
	reg.emplace_or_replace<ecs::CLayoutFacing>(e, f);
	return true;
}

bool serializeParagraphStyle(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CLayoutParagraphStyle>(e)) {
		return false;
	}
	const auto& s = reg.get<ecs::CLayoutParagraphStyle>(e);
	writeEntity(j, "storyStyle", s.storyStyle);
	writeEntity(j, "basedOn", s.basedOn);
	writeEntity(j, "font", s.font);
	writeEntity(j, "paint", s.paint);
	j["fontSize"] = s.fontSize;
	j["leading"] = s.leading;
	static const char* const kAlign[] = {"left", "center", "right", "justify"};
	if (s.alignment >= 0 && s.alignment < 4) {
		j["alignment"] = kAlign[s.alignment];
	}
	j["spaceBefore"] = s.spaceBefore;
	j["spaceAfter"] = s.spaceAfter;
	j["firstLineIndent"] = s.firstLineIndent;
	return true;
}

bool deserializeParagraphStyle(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CLayoutParagraphStyle s;
	if (j.contains("storyStyle") && j["storyStyle"].is_string()) {
		s.storyStyle = parseEntityRef(e, "storyStyle", j["storyStyle"].get<std::string>());
	}
	if (j.contains("basedOn") && j["basedOn"].is_string()) {
		s.basedOn = parseEntityRef(e, "basedOn", j["basedOn"].get<std::string>());
	}
	if (j.contains("font") && j["font"].is_string()) {
		s.font = parseEntityRef(e, "font", j["font"].get<std::string>());
	}
	if (j.contains("paint") && j["paint"].is_string()) {
		s.paint = parseEntityRef(e, "paint", j["paint"].get<std::string>());
	}
	s.fontSize = j.value("fontSize", s.fontSize);
	s.leading = j.value("leading", s.leading);
	s.spaceBefore = j.value("spaceBefore", s.spaceBefore);
	s.spaceAfter = j.value("spaceAfter", s.spaceAfter);
	s.firstLineIndent = j.value("firstLineIndent", s.firstLineIndent);
	const std::string a = j.value("alignment", std::string("left"));
	if (a == "center") {
		s.alignment = 1;
	} else if (a == "right") {
		s.alignment = 2;
	} else if (a == "justify") {
		s.alignment = 3;
	} else {
		s.alignment = 0;
	}
	reg.emplace_or_replace<ecs::CLayoutParagraphStyle>(e, std::move(s));
	return true;
}

bool serializeCharacterStyle(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CLayoutCharacterStyle>(e)) {
		return false;
	}
	const auto& s = reg.get<ecs::CLayoutCharacterStyle>(e);
	writeEntity(j, "storyStyle", s.storyStyle);
	writeEntity(j, "basedOn", s.basedOn);
	writeEntity(j, "font", s.font);
	writeEntity(j, "paint", s.paint);
	if (s.fontSize > 0.f) {
		j["fontSize"] = s.fontSize;
	}
	if (s.italic) {
		j["italic"] = true;
	}
	if (s.bold) {
		j["bold"] = true;
	}
	return true;
}

bool deserializeCharacterStyle(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CLayoutCharacterStyle s;
	if (j.contains("storyStyle") && j["storyStyle"].is_string()) {
		s.storyStyle = parseEntityRef(e, "storyStyle", j["storyStyle"].get<std::string>());
	}
	if (j.contains("basedOn") && j["basedOn"].is_string()) {
		s.basedOn = parseEntityRef(e, "basedOn", j["basedOn"].get<std::string>());
	}
	if (j.contains("font") && j["font"].is_string()) {
		s.font = parseEntityRef(e, "font", j["font"].get<std::string>());
	}
	if (j.contains("paint") && j["paint"].is_string()) {
		s.paint = parseEntityRef(e, "paint", j["paint"].get<std::string>());
	}
	s.fontSize = j.value("fontSize", s.fontSize);
	s.italic = j.value("italic", false);
	s.bold = j.value("bold", false);
	reg.emplace_or_replace<ecs::CLayoutCharacterStyle>(e, std::move(s));
	return true;
}

bool serializeFrameChain(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CLayoutFrameChain>(e)) {
		return false;
	}
	const auto& c = reg.get<ecs::CLayoutFrameChain>(e);
	writeEntity(j, "story", c.story);
	writeEntity(j, "master", c.master);
	auto frames = ordered_json::array();
	for (auto f : c.frames) {
		frames.push_back(entityIdString(f));
	}
	if (!frames.empty()) {
		j["frames"] = std::move(frames);
	}
	return true;
}

bool deserializeFrameChain(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CLayoutFrameChain c;
	if (j.contains("story") && j["story"].is_string()) {
		c.story = parseEntityRef(e, "story", j["story"].get<std::string>());
	}
	if (j.contains("master") && j["master"].is_string()) {
		c.master = parseEntityRef(e, "master", j["master"].get<std::string>());
	}
	if (j.contains("frames") && j["frames"].is_array()) {
		size_t i = 0;
		for (const auto& f : j["frames"]) {
			if (f.is_string()) {
				c.frames.push_back(parseEntityRef(e, "frame", f.get<std::string>(), i));
			}
			++i;
		}
	}
	reg.emplace_or_replace<ecs::CLayoutFrameChain>(e, std::move(c));
	return true;
}

void remapViaEntityIdMap(entt::registry& reg, const EntityIdMap& idMap) {
	auto mapOne = [&](entt::entity& e) {
		if (e == entt::null) {
			return;
		}
		const auto it = idMap.find(static_cast<std::uint32_t>(e));
		e = (it != idMap.end()) ? it->second : entt::null;
	};
	for (auto entity : reg.view<ecs::CLayoutAppliedMaster>()) {
		mapOne(reg.get<ecs::CLayoutAppliedMaster>(entity).master);
	}
	for (auto entity : reg.view<ecs::CLayoutParagraphStyle>()) {
		auto& s = reg.get<ecs::CLayoutParagraphStyle>(entity);
		mapOne(s.storyStyle);
		mapOne(s.basedOn);
		mapOne(s.font);
		mapOne(s.paint);
	}
	for (auto entity : reg.view<ecs::CLayoutCharacterStyle>()) {
		auto& s = reg.get<ecs::CLayoutCharacterStyle>(entity);
		mapOne(s.storyStyle);
		mapOne(s.basedOn);
		mapOne(s.font);
		mapOne(s.paint);
	}
	for (auto entity : reg.view<ecs::CLayoutFrameChain>()) {
		auto& c = reg.get<ecs::CLayoutFrameChain>(entity);
		mapOne(c.story);
		mapOne(c.master);
		for (auto& f : c.frames) {
			mapOne(f);
		}
	}
}

} // namespace

void registerSerializers(project::ComponentSerializerRegistry& registry) {
	clearPending();
	addSerializer<ecs::CLayoutMaster>(registry, "LayoutMaster", "rig.layout.master", serializeMaster,
									  deserializeMaster);
	addSerializer<ecs::CLayoutAppliedMaster>(registry, "LayoutAppliedMaster",
											 "rig.layout.applied_master", serializeAppliedMaster,
											 deserializeAppliedMaster, remapViaEntityIdMap);
	addSerializer<ecs::CLayoutFacing>(registry, "LayoutFacing", "rig.layout.facing", serializeFacing,
									  deserializeFacing);
	addSerializer<ecs::CLayoutParagraphStyle>(registry, "LayoutParagraphStyle",
											  "rig.layout.paragraph_style", serializeParagraphStyle,
											  deserializeParagraphStyle);
	addSerializer<ecs::CLayoutCharacterStyle>(registry, "LayoutCharacterStyle",
											  "rig.layout.character_style", serializeCharacterStyle,
											  deserializeCharacterStyle);
	addSerializer<ecs::CLayoutFrameChain>(registry, "LayoutFrameChain", "rig.layout.frame_chain",
										  serializeFrameChain, deserializeFrameChain);
}

void resolveContractRefs(entt::registry& reg,
						 const std::unordered_map<std::string, entt::entity>& idMap) {
	auto lookup = [&](const std::string& id) -> entt::entity {
		auto it = idMap.find(id);
		return it == idMap.end() ? entt::null : it->second;
	};
	for (const auto& ref : pending()) {
		const auto target = lookup(ref.id);
		if (target == entt::null || !reg.valid(ref.owner)) {
			continue;
		}
		if (ref.field == "master" && reg.all_of<ecs::CLayoutAppliedMaster>(ref.owner)) {
			reg.get<ecs::CLayoutAppliedMaster>(ref.owner).master = target;
		} else if (ref.field == "storyStyle") {
			if (reg.all_of<ecs::CLayoutParagraphStyle>(ref.owner)) {
				reg.get<ecs::CLayoutParagraphStyle>(ref.owner).storyStyle = target;
			}
			if (reg.all_of<ecs::CLayoutCharacterStyle>(ref.owner)) {
				reg.get<ecs::CLayoutCharacterStyle>(ref.owner).storyStyle = target;
			}
		} else if (ref.field == "basedOn") {
			if (reg.all_of<ecs::CLayoutParagraphStyle>(ref.owner)) {
				reg.get<ecs::CLayoutParagraphStyle>(ref.owner).basedOn = target;
			}
			if (reg.all_of<ecs::CLayoutCharacterStyle>(ref.owner)) {
				reg.get<ecs::CLayoutCharacterStyle>(ref.owner).basedOn = target;
			}
		} else if (ref.field == "font") {
			if (reg.all_of<ecs::CLayoutParagraphStyle>(ref.owner)) {
				reg.get<ecs::CLayoutParagraphStyle>(ref.owner).font = target;
			}
			if (reg.all_of<ecs::CLayoutCharacterStyle>(ref.owner)) {
				reg.get<ecs::CLayoutCharacterStyle>(ref.owner).font = target;
			}
		} else if (ref.field == "paint") {
			if (reg.all_of<ecs::CLayoutParagraphStyle>(ref.owner)) {
				reg.get<ecs::CLayoutParagraphStyle>(ref.owner).paint = target;
			}
			if (reg.all_of<ecs::CLayoutCharacterStyle>(ref.owner)) {
				reg.get<ecs::CLayoutCharacterStyle>(ref.owner).paint = target;
			}
		} else if (ref.field == "story" && reg.all_of<ecs::CLayoutFrameChain>(ref.owner)) {
			reg.get<ecs::CLayoutFrameChain>(ref.owner).story = target;
		} else if (ref.field == "frame" && reg.all_of<ecs::CLayoutFrameChain>(ref.owner)) {
			auto& frames = reg.get<ecs::CLayoutFrameChain>(ref.owner).frames;
			if (ref.index < frames.size()) {
				frames[ref.index] = target;
			}
		}
	}
	clearPending();
}

} // namespace layout
} // namespace rigkit

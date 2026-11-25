#pragma once

/**
 * @file
 * @brief Measurements of a cover built by Cover Builder. Data only.
 * @details Lives on the project entity. Speaks `rig.book.cover`. Spine correction,
 * the slug, and the barcode read this instead of guessing from the pages.
 */

#include <string>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Cover Builder job that produced the open document.
 * @details Unit and modes match `rigkit::layout::CoverSpec` (mm/in/pt, and the
 * hinge, wrap, bind, fold, and build enums).
 */
struct CCoverDocument {
	int unit = 0;
	float width = 0.f;
	float height = 0.f;
	float spine = 0.f;
	float bleed = 0.f;
	float hinge = 0.f;
	float wrap = 0.f;
	float flapOrBind = 0.f;
	float flap = 0.f;
	float fold = 0.f;
	float safety = 0.f;
	int hingeMode = 0;
	int wrapMode = 0;
	int bindMode = 0;
	int foldMode = 0;
	int buildMode = 1;
	std::string finish;
	std::string profile;
	std::string isbn;

	std::vector<sProp> GetProperties() {
		static const char* const kUnit[] = {"mm", "in", "pt"};
		return {{0, "Unit", EPT_ENUM, &unit, kUnit, 3},
				{1, "Width", EPT_FLOAT, &width},
				{2, "Height", EPT_FLOAT, &height},
				{3, "Spine", EPT_FLOAT, &spine},
				{4, "Bleed", EPT_FLOAT, &bleed},
				{5, "Hinge", EPT_FLOAT, &hinge},
				{6, "Wrap", EPT_FLOAT, &wrap},
				{7, "Flap or Bind", EPT_FLOAT, &flapOrBind},
				{8, "Flap", EPT_FLOAT, &flap},
				{9, "Fold", EPT_FLOAT, &fold},
				{10, "Safety", EPT_FLOAT, &safety},
				{11, "Finish", EPT_STRING, &finish},
				{12, "Profile", EPT_STRING, &profile},
				{13, "ISBN", EPT_STRING, &isbn}};
	}
};

} // namespace ecs
} // namespace rigkit
